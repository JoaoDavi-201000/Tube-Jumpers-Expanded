import { assetURL } from './runtime-assets.js';
import { EventLog } from './event-log.js';
export class AudioManager {
  constructor(i18n) {
    this.i18n = i18n;
    this.muted = false; this.unlocked = false; this.context = null; this.buffers = new Map();
    this.volumes={master:100,effects:100,music:100};this.channels=null; this.buttonSource = null; this.musicSource = null; this.events = new EventLog();
  }
  async load() {
    const files = { music: 'Tube-Jumpers-Song.wav', button: 'Button1.wav', splash: 'WaterSplash.wav' };
    this.bytes = new Map();
    await Promise.all(Object.entries(files).map(async ([id, file]) => {
      const r = await fetch(assetURL('assets/audio/' + file)); if (!r.ok) throw Error(this.i18n ? this.i18n.t('missingAudio', { file }) : 'Missing audio: ' + file);
      this.bytes.set(id, await r.arrayBuffer());
    }));
    // Decoding is intentionally lazy; audio context has already been requested if allowed.
    void this.unlock().catch(() => {});
  }
  installAutoplayUnlock() {
    if (this.autoplayInstalled) return;
    this.autoplayInstalled = true;
    this.firstGesture = () => { void this.unlock().catch(() => {}); };
    for (const name of ['pointerdown', 'touchstart', 'keydown'])
      window.addEventListener(name, this.firstGesture, {capture: true, passive: true});
    // Allowed on sites with autoplay permission; blocked browsers wait for a real gesture.
    void this.unlock().catch(() => {});
  }
  clearGestureListeners() {
    if (!this.firstGesture) return;
    for (const name of ['pointerdown', 'touchstart', 'keydown'])
      window.removeEventListener(name, this.firstGesture, true);
    this.firstGesture = null;
  }
  async unlock() {
    if (!this.context) {
      const AudioCtor = window.AudioContext || window.webkitAudioContext;
      if (!AudioCtor) return;
      this.context = new AudioCtor();
      this.channels={master:this.context.createGain(),effects:this.context.createGain(),music:this.context.createGain()};
      this.channels.effects.connect(this.channels.master);this.channels.music.connect(this.channels.master);
      this.channels.master.connect(this.context.destination);this.setVolumes(this.volumes);
    }
    // IMPORTANT: call resume before the first await so browser user activation is still valid.
    if (!this.muted && this.context.state !== 'running') {
      try { this.resumeAttempt = this.context.resume(); } catch { this.resumeAttempt = Promise.resolve(); }
    }
    if (!this.unlockPromise && this.bytes) {
      this.unlockPromise = Promise.all([...this.bytes].map(async ([id, data]) =>
        this.buffers.set(id, await this.context.decodeAudioData(data.slice(0)))))
        .then(() => { if (!this.musicSource) this.musicSource=this.makeSource('music',1,true); });
    }
    if (this.unlockPromise) await this.unlockPromise;
    if (this.resumeAttempt) await this.resumeAttempt.catch(() => {});
    this.unlocked = this.context.state === 'running';
    if (this.unlocked) this.clearGestureListeners();
    return this.unlocked;
  }
  makeSource(id, volume = 1, loop = false) {
    if (!this.context || !this.buffers.has(id)) return null;
    const source = this.context.createBufferSource(), gain = this.context.createGain();
    source.buffer = this.buffers.get(id); source.loop = loop; gain.gain.value = volume;
    source.connect(gain).connect(this.channels[id==='music'?'music':'effects']); source.start(); return source;
  }
  setVolumes(values) { for(const k of ['master','effects','music'])this.volumes[k]=Math.max(0,Math.min(100,Number(values[k])||0));if(this.channels)for(const k of ['master','effects','music'])this.channels[k].gain.setValueAtTime(this.volumes[k]/100,this.context.currentTime); }
  button() {
    this.events.push('button');
    if (this.buttonSource) { try { this.buttonSource.stop(); } catch {} }
    this.buttonSource = this.makeSource('button');
  }
  splash() { this.events.push('splash'); this.makeSource('splash', 0.2); }
  async setMuted(muted) {
    this.muted = !!muted;
    if (this.context) {
      try { await (this.muted ? this.context.suspend() : this.context.resume()); } catch {}
      if (!this.muted) void this.unlock().catch(() => {});
    }
  }
  // AudioListener.pause is separate from gameplay timeScale; music continues on pause.
}

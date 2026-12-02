import { boatSpawn } from './spawn.js';
import { Settings } from '../core/settings.js';
import { Achievements } from './achievements.js';
import { EventLog } from '../core/event-log.js';
import { ORIGINAL as O } from '../config/original-values.js';
import { SCENES } from '../data/scenes.js';
import { PREFABS } from '../data/prefabs.js';
import { PhysicsWorld } from '../physics/world.js';
import { makeEntity, descendants } from '../physics/factory.js';
import { TubeController } from './tube.js';
import { PlayerController } from './player.js';
import { ReadyUp } from './ready-up.js';
import { WaveManager } from './wave-manager.js';
import { ObjectSpawner } from './object-spawn.js';
import { SplashManager } from './splash-manager.js';
import { Camera } from '../presentation/camera.js';
import { roundEven, f32 } from '../core/math.js';
import { I18n } from '../i18n/i18n.js';
import { makeSetup, toggleAI, AI_DIFFICULTIES } from './participants.js';
import { EntityLifecycle, BALL_KINDS } from './entity-lifecycle.js';
import { FastMode } from './fast-mode.js';
import { freeColor } from './participants.js';
import { validateName } from '../security/player-name.js';
import { Profiles } from './local-profiles.js';
import { HumanController } from './controllers/human-controller.js';
import { AIController } from './controllers/ai-controller.js';
import { levelFor, pressureFor } from './world-difficulty.js';
export const distanceFor = x => f32(Math.abs(f32(x - O.distanceOrigin)) * O.distanceScale);
export const difficultyFor = levelFor;
export class Game {
  constructor(input, audio, rng, i18n = new I18n()) {
    this.input = input; this.audio = audio; this.rng = rng; this.rotation = 0;
    this.i18n = i18n; this.profiles = new Profiles(i18n.storage); this.mode = 'classic'; this.setup = makeSetup();
    this.events = new EventLog(); this.events.subscribe(e=>{this.achievements?.event(e);}); this.ui = { render() {} }; this.scene = 'menu'; this.state = 'title'; this.loadMenu();this.settings=new Settings(this);this.achievements=new Achievements(this);
    this.i18n.subscribe(() => {
      for (let i = 0; i < this.setup.count; i++) {
        const slot = this.setup.slots[i];
        if (slot.type === 'human' && slot.defaultName && slot.name !== '') slot.name = this.defaultName(i);
      }
      this.ui.render();
    });
  }
  buildScene(menu) {
    this.scene = menu ? 'menu' : 'game'; this.physics = new PhysicsWorld();
    this.entities = []; this.tubes = []; this.players = []; this.living = []; this.time = 0;
    this.distance = 0; this.finalDistance = null; this.result = null; this.winner = null; this.gameOver = false; this.winnerTime = Infinity;
    this.roundId=globalThis.crypto.randomUUID();this.validDistance=0;this.lastAchievementMeter=null;this.settingsOpen=false;this.lifecycle = new EntityLifecycle(this); this.aiOnlySince = null;this.humanCutoff=null; this.challenge=null; this.fast = !menu && this.mode === 'fast' ? new FastMode(this) : null;
    this.camera = new Camera(menu); this.splashes = new SplashManager(this);
    if(this.mode==='fast'&&!menu)this.physics.world.on('pre-solve',c=>{const a=c.getFixtureA().getBody().getUserData()?.entity?.player,b=c.getFixtureB().getBody().getUserData()?.entity?.player;if(a&&b)c.setEnabled(false);});
    const nodes = SCENES[menu ? 'Main Menu' : 'Game'];
    for (const n of nodes) {
      if (!n.active || !n.components.some(c => c.type === 'Rigidbody2D')) continue;
      if (nodes.find(p => p.id === n.parent)?.components.some(c => c.type === 'Rigidbody2D')) continue;
      if (!menu && this.mode === 'oneBoat' && n.components.some(c=>c.type==='MonoBehaviour'&&c.data.script==='Tube'&&c.data.ajustSpeed)) continue;
      if (n.name === 'Waves' || n.name === 'Cloud' || (menu && ['Player', 'Drone', 'Arm'].includes(n.name))) continue;
      const entity = makeEntity(this.physics, descendants(nodes, n));
      if (!entity.body) continue; this.entities.push(entity);
      if (entity.script) this.tubes.push(new TubeController(entity));
      if(!menu&&BALL_KINDS.includes(entity.kind))this.lifecycle.register(entity);
    }
    this.distanceTube = this.tubes.find(t => t.adjust) || this.tubes[0];
    const leader = this.tubes.find(t => !t.adjust);
    for (const t of this.tubes) if (t.adjust) t.target = leader;
    this.waves = new WaveManager(this, leader, menu);
    if (!menu) this.spawner = new ObjectSpawner(this, this.distanceTube);
    const flatNode = nodes.find(n => n.name === 'WaveFlat'), effector = flatNode.components.find(c => c.type === 'BuoyancyEffector2D').data;
    const api = this.physics.api, body = this.physics.world.createBody({ position: flatNode.position });
    const fixture = body.createFixture(api.Box(flatNode.scale.x / 2, flatNode.scale.y / 2), { isSensor: true });
    fixture.setUserData({ layer: 4 });
    this.physics.addFluid(fixture, { mask: effector.m_ColliderMask.m_Bits, surface: flatNode.position.y + effector.m_SurfaceLevel * flatNode.scale.y, density: effector.m_Density, drag: effector.m_LinearDrag, angularDrag: effector.m_AngularDrag });
  }
  loadMenu() {
    for (const slot of this.setup.slots) slot.streak = 0;
    for (const player of this.players || []) player.streak = 0;
    this.buildScene(true); this.state = 'title'; this.input.clear(); this.ui.render();
  }
  chooseMode(mode) { if(!['classic','oneBoat','fast'].includes(mode))return false; this.mode=mode; this.state='count'; this.ui.render(); return true; }
  chooseCount(count) {
    if (![1, 2, 3, 4].includes(count)) throw new RangeError('Player count must be 1, 2, 3 or 4');
    this.setup = makeSetup(count); this.state = 'setup'; this.ui.render();
  }
  defaultName(id) { return this.i18n.t('playerName', { number: id + 1 }); }
  setName(id, name) {
    const slot = this.setup.slots[id]; if (!slot || slot.type !== 'human' || typeof name !== 'string') return false;
    slot.name = name.slice(0, 160); slot.defaultName = name === ''; return true;
  }
  nextColor(id) {
    const slot = this.setup.slots[id]; if (!slot || slot.type !== 'human') return false;
    slot.color = freeColor(this.setup, id, (slot.color + 1) % O.playerColors.length); this.ui.render(); return true;
  }
  toggleAI(id) { const changed = toggleAI(this.setup, id, this.rng); if (changed) this.ui.render(); return changed; }
  setAIDifficulty(id, difficulty) {
    const slot = this.setup.slots[id]; if (!slot || slot.type !== 'ai' || !AI_DIFFICULTIES.includes(difficulty)) return false;
    slot.aiDifficulty = difficulty; return true;
  }
  startGame() {
    if(!['classic','oneBoat','fast'].includes(this.mode))return false;
    this.setup.slots.forEach((s, i) => { if (s.type === 'human' && (s.name === '' || s.defaultName)) { s.name = this.defaultName(i); s.defaultName = true; } });
    for (const [i,slot] of this.setup.slots.entries()) { const valid=validateName(slot.name); if(!valid.ok){this.nameError=valid.error;this.ui.render();return false;}slot.name=valid.name;slot.color=freeColor(this.setup,i,slot.color);this.profiles.bind(slot,i); }
    this.nameError=null;this.buildScene(false); this.state = 'ready'; this.input.clear();
    const nodes = SCENES.Game, holder = nodes.find(n => n.name === 'SpawnPoints');
    const points = nodes.filter(n => n.parent === holder.id).sort((a, b) => a.order - b.order);
    for (let i = 0; i < this.setup.count; i++) {
      let position = points[(i + this.rotation) % 4].position;
      if(this.mode==='oneBoat')position=boatSpawn(this,i);
      const entity = makeEntity(this.physics, PREFABS.Player, { position, kind: 'Player' });
      const slot = this.setup.slots[i];
      const control = slot.type === 'ai' ? new AIController(slot.aiDifficulty, this.rng.initialSeed ^ Math.imul(i + 1, 2654435761) ^ this.rotation) : new HumanController(i);
      const player = new PlayerController(entity, i, slot.name, O.skinColors[this.rng.int(0, O.skinColors.length)], O.playerColors[slot.color], control);
      player.type = slot.type; player.streak = slot.streak; player.ready = slot.type === 'ai';
      player.protectedUntil=0;player.spawnId='local:'+i+':0'; player.profileId=slot.profileId; this.entities.push(entity); this.players.push(player);
    }
    this.living = this.players.slice().reverse(); this.rotation = this.rotation === 3 ? 0 : this.rotation + 1;
    this.ready = new ReadyUp(this.setup.slots); this.update(0); this.ui.render(); return true;
  }
  get difficulty() { return difficultyFor(this.distance); }
  get worldPressure() { return pressureFor(this.distance); }
  get scaled() { return this.scene === 'menu' || ['playing', 'ending'].includes(this.state); }
  update(dt) {
    if (this.input.escapeDown?.()) this.handleEscape();
    for (const t of this.tubes) t.update(dt);
    if (this.scene === 'game') {
      if (this.state === 'ready') this.ready.update(this);
      if (this.scaled) for (const p of this.players) p.update(this);
      const priorLevel=this.difficulty; this.distance = distanceFor(this.distanceTube.entity.body.getPosition().x);
      if(this.state==='playing'&&Math.floor(this.distance)!==this.lastAchievementMeter){this.lastAchievementMeter=Math.floor(this.distance);this.events.push({type:'distance_progress',distance:this.distance,time:this.time,id:this.roundId+':distance:'+this.lastAchievementMeter});}
      if(this.difficulty!==priorLevel)this.events.push({type:'difficulty_tier_changed',level:this.difficulty,time:this.time});
      this.validDistance=this.time*3.5+2>=this.distance?this.distance:0;this.spawner.update(dt);
      if (this.time >= this.winnerTime && this.state !== 'over') {
        this.state = 'over'; this.events.push({ type: 'game-over', time: this.time }); this.ui.render();
      }
    }
    if(this.scene==='game'&&this.state==='playing'){
      for(const p of this.players)if(p.type==='human'&&p.active&&Math.floor(this.time)!==p.lastHumanSecond){p.lastHumanSecond=Math.floor(this.time);this.events.push({type:'human_survival',player:p.id,seconds:Math.floor(this.time),time:this.time});}const humans=this.players.filter(p=>p.type==='human'&&p.active),bots=this.players.filter(p=>p.type==='ai'&&p.active);
      if(this.mode!=='fast'&&!humans.length&&bots.length>=2){this.aiOnlySince??=this.time;if(this.time-this.aiOnlySince>=10)for(const p of bots)p.controlSource.setDifficulty('easy');}else this.aiOnlySince=null;
      
    }
    this.waves.update(dt); this.splashes.update(dt); this.camera.update(this, dt);
    this.lifecycle.update(dt);
    for (const e of this.entities) if (e.expiry !== undefined && e.expiry <= this.time) e.destroy();
    this.entities = this.entities.filter(e => !e.destroyed);
  }
  fixed(dt) {
    this.time += dt;
    // Effector drag samples the previous velocity before Tube.FixedUpdate
    // overwrites vx. Original step2: -0.1584 +0.012 =-0.1464.
    this.physics.applyBuoyancy();
    for (const t of this.tubes) t.fixed(dt);
    this.physics.step(dt);
    for (const t of this.tubes) if (this.physics.entered.some(c => (c.getFixtureA().getBody() === t.entity.body || c.getFixtureB().getBody() === t.entity.body) && (this.physics.fluids.has(c.getFixtureA()) || this.physics.fluids.has(c.getFixtureB())))) t.splash(this);
    for(const c of this.physics.entered){const a=c.getFixtureA().getBody().getUserData()?.entity,b=c.getFixtureB().getBody().getUserData()?.entity;if(!a||!b||a===b||!c.isTouching())continue;
      if(this.mode!=='fast'&&a.player?.active&&b.player?.active){const pa=a.body.getPosition(),pb=b.body.getPosition(),va=a.body.getLinearVelocity(),vb=b.body.getLinearVelocity();if(Math.hypot(va.x-vb.x,va.y-vb.y)>.15){a.player.lastContact={player:b.player.id,time:this.time};b.player.lastContact={player:a.player.id,time:this.time};this.events.push({type:'player_contact',player:a.player.id,other:b.player.id,time:this.time});}}
      for(const [ball,player]of [[a,b],[b,a]])if(BALL_KINDS.includes(ball.kind)&&player.player?.active)this.events.push({type:'ball_player_contact',object:ball.lifecycle?.id,player:player.player.id,time:this.time});
    }
    this.physics.entered.length = 0;
    for(const e of this.entities)if(e.lifecycle&&!e.player&&!e.lifecycle.passed&&e.body.getPosition().x>Math.max(...this.tubes.map(t=>t.entity.body.getPosition().x))+3){e.lifecycle.passed=true;if(['Shark','Drone','Swimer'].includes(e.kind)){if(e.kind!=='Swimer')this.events.push({type:e.kind==='Shark'?'shark_passed':'drone_passed',object:e.lifecycle.id,time:this.time});this.events.push({type:'hazard_passed',object:e.lifecycle.id,time:this.time});}}
    for (const p of this.players) if (!p.entity.destroyed && this.physics.waterContacts(p.entity.body).length) p.water(this);

    if(this.state==='playing')this.fast?.update();
  }
  removePlayer(player) {
    if (this.gameOver) return;
    const index = this.living.indexOf(player); if (index !== -1) this.living.splice(index, 1);
    // Compiled code ignores List.Remove return, then checks count.
    if(!this.living.some(p=>p!==player&&p.type==='human'))this.humanCutoff={time:this.time,distance:this.distance,completed:this.challenge?.completed||0};
    if(this.fast)this.fast.eliminate(player);
    const solo = this.setup.count === 1;
    if (this.mode==='fast' ? this.living.length===0 : (solo && this.living.length === 0) || (!solo && this.living.length === 1)) {
      this.gameOver = true; this.winner = solo || this.mode==='fast' ? null : this.living[0]; this.state = 'ending';
      this.finalDistance = distanceFor(this.distanceTube.entity.body.getPosition().x);
      if (!solo) for (const slot of this.setup.slots) slot.streak = 0;
      if (this.winner) {
        const winnerSlot = this.setup.slots[this.winner.id]; winnerSlot.streak = this.winner.streak + 1;
        for (const p of this.players) p.streak = this.setup.slots[p.id].streak;
      }
      this.result = { mode:this.mode, kind:this.mode==='fast'?'cooperative':solo?'solo':'competitive', name:solo||this.mode==='fast'?player.name:this.winner.name, distance:this.finalDistance, durationMs:this.time*1000, challengesCompleted:this.challenge?.completed||0, challengesFailed:this.challenge?.failed||0 };
      this.events.push({ type: 'result', time: this.time, ...this.result });
      for (const t of this.tubes) t.speed = 0;
      this.winnerTime = this.time + (solo ? 0 : O.winnerDelay);
    }
  }
  handleEscape() {
    if(this.settingsOpen||this.state==='settings'){this.ui.closeSettings();return;}
    if (this.state === 'playing') this.pause();
    else if (this.state === 'paused') this.resume();
    else if (this.scene === 'menu' && ['achievements', 'language', 'modes', 'count', 'setup'].includes(this.state)) { this.state = 'title'; this.ui.render(); }
  }
  pause() { if (this.state === 'playing') { this.state = 'paused'; this.input.clear(); this.ui.render(); } }
  resume() { if (this.state === 'paused') { this.state = 'playing'; this.input.clear(); this.ui.render(); } }
  snapshot() {
    return { mode:this.mode, challenge:this.challenge?.snapshot(), scene: this.scene, state: this.state, time: this.time, distance: this.distance, difficulty: this.difficulty, worldPressure: this.worldPressure, finalDistance: this.finalDistance, result: this.result, locale: this.i18n.locale,
      rotation: this.rotation, ready: this.ready?.status, winner: this.winner?.name, camera: { x: this.camera.x, y: this.camera.y, size: this.camera.size },
      tubes: this.tubes.map(t => ({ x: t.entity.body.getPosition().x, y: t.entity.body.getPosition().y, speed: t.speed, currentSpeed: t.currentSpeed })),
      players: this.players.map(p => ({ respawnAt:p.respawnAt??null, respawns:p.respawns||0, id: p.id, name: p.name, type: p.type, streak: p.streak, active: p.active, action: p.controlSource.pressed, x: p.entity.body.getPosition().x, y: p.entity.body.getPosition().y, vx: p.entity.body.getLinearVelocity().x, vy: p.entity.body.getLinearVelocity().y })),
      entities: this.entities.length, waves: this.waves.waves.length, particles: this.splashes.particles.length, muted: this.audio.muted };
  }
}

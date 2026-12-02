import { achievementIcon } from './achievement-icons.js';
import { ACHIEVEMENTS,RARITIES } from '../gameplay/achievements.js';
import { DEFAULT_SETTINGS,validBindings } from '../core/settings.js';
import { UI_COLORS } from '../data/ui-colors.js';
import { roundEven } from '../core/math.js';
import { ORIGINAL as O } from '../config/original-values.js';
import { LANGUAGE_NAMES } from '../i18n/i18n.js';
import { validateName } from '../security/player-name.js';
import { AI_DIFFICULTIES, freeColor } from '../gameplay/participants.js';
const WHITE = { r: 1, g: 1, b: 1, a: 1 };
const DARK = { r:.10, g:.10, b:.14, a:1 };
const PURPLE = { r: 0.60, g: 0.25, b: 0.90, a: 1 };
const BLUE={r:.15,g:.5,b:.95,a:1},GREEN={r:.2,g:.7,b:.25,a:1},RED={r:.9,g:.2,b:.2,a:1},YELLOW={r:.95,g:.7,b:.1,a:1};
const MENU = UI_COLORS['Main Menu'];
export class UI {
  constructor(root, game, assets) {
    this.root = root; this.game = game; this.assets = assets; this.distanceNode = null;
    // Explicit Android/physical keyboard dismissal. Do not auto-refocus names.
    document.getElementById('stage').addEventListener('pointerdown', event => {
      const active=document.activeElement;
      if(this.game.state==='setup' && active instanceof HTMLInputElement &&
         active.closest('.setup-panel') && !event.target.closest('input,textarea,[contenteditable]')) {
        // A tap on Start while typing is a dismissal tap, not a start action.
        if(event.target.closest('.setup-start'))this.ignoreNextSetupStart=true;
        active.blur();
      }
    },true);
    root.addEventListener('keydown', event => {
      if(this.game.state==='setup' && event.key==='Enter' &&
         event.target instanceof HTMLInputElement && event.target.closest('.setup-panel')) {
        event.preventDefault();event.target.blur();return;
      }

      if(event.code==='Escape'&&(this.game.settingsOpen||this.game.state==='settings')&&this.bindingCapture==null){event.preventDefault();event.stopImmediatePropagation();this.closeSettings();return;}
      if (event.key !== 'Tab' || !this.dialog) return;
      const items = [...this.dialog.querySelectorAll('button:enabled, input:enabled, select:enabled')];
      const first = items[0], last = items.at(-1);
      if (event.shiftKey && document.activeElement === first) { event.preventDefault(); last?.focus(); }
      else if (!event.shiftKey && document.activeElement === last) { event.preventDefault(); first?.focus(); }
    });
  }
  t(key, values) { return this.game.i18n.t(key, values); }
  resize() {
    // Fit the minimum composition; expand the logical stage on other aspect ratios.
    const stage=document.getElementById('stage');
    const physicalWidth=stage?.clientWidth||innerWidth, physicalHeight=stage?.clientHeight||innerHeight;
    const scale = Math.min(1,physicalWidth / 800, physicalHeight / 600);
    const compact=window.matchMedia('(pointer:coarse)').matches || physicalHeight<=540;
    const density=compact?(physicalHeight<=440?.78:.84):1;
    this.root.style.setProperty('--tj-menu-density',density);
    this.root.style.setProperty('--ui-scale',scale);this.width = physicalWidth / scale; this.height = physicalHeight / scale;
    Object.assign(this.root.style, { width: this.width + 'px', height: this.height + 'px', transform: `scale(${scale})` });
    this.updateMobileViewport();
  }
  updateMobileViewport() {
    const scale=parseFloat(this.root.style.getPropertyValue('--ui-scale'))||1;
    const viewport=window.visualViewport;
    // Browser keyboard changes visual viewport, not always the layout viewport.
    const available=Math.min(document.getElementById('stage')?.clientHeight||innerHeight, viewport?.height||innerHeight);
    this.root.style.setProperty('--tj-visual-height',available/scale+'px');
    this.root.style.setProperty('--tj-visual-top',Math.max(0,viewport?.offsetTop||0)/scale+'px');
  }
  add(tag, cls, text = '') {
    const el = document.createElement(tag); el.className = cls; el.textContent = text;
    (this.dialog || this.root).append(el); return el;
  }
  place(el, x, y, w, h) {
    Object.assign(el.style, { left: x + 'px', top: y + 'px', width: w + 'px', height: h + 'px' }); return el;
  }
  button(text, x, y, w, h, tint, fn, label, font = 32, focusId = label || text) {
    const el = this.add('button', 'game-button outlined', text); el.type = 'button';
    el.style.backgroundImage = `url(${this.assets.buttonURL(tint, w, h)})`; el.style.fontSize = font + 'px';
    this.place(el, x, y, w, h); el.setAttribute('aria-label', label || text); el.dataset.focus = focusId;
    el.addEventListener('click', () => { this.game.audio.unlock().then(() => this.game.audio.button()).catch(console.error); fn(); }); return el;
  }
  image(id, x, y, w, h) {
    const el = this.add('img', 'ui-image'); el.src = this.assets.tinted(id).toDataURL(); el.alt = ''; return this.place(el, x, y, w, h);
  }
  text(text, x, y, w, h, font, cls = '') {
    const el = this.add('div', 'ui-text ' + cls, text); el.style.fontSize = font + 'px'; return this.place(el, x, y, w, h);
  }
  modal(label) {
    // Background controls are real menu art but cannot take clicks or keyboard focus.
    for (const el of this.root.children) { el.inert = true; el.setAttribute('aria-hidden', 'true'); }
    this.add('div', 'shade');
    this.dialog = document.createElement('div'); this.dialog.className = 'game-dialog';
    this.dialog.setAttribute('role', 'dialog'); this.dialog.setAttribute('aria-modal', 'true'); this.dialog.setAttribute('aria-label', label);
    this.root.append(this.dialog);
  }
  chrome() {
    const w = this.width;
    this.text('Tube Jumpers: Expanded', w / 2 - 330, 15, 660, 70, 42, 'outlined title-shadow');
    this.text('Tube Jumpers: Expanded', w / 2 - 330, 10, 660, 70, 42, 'outlined title-front');
    if (this.game.state !== 'title') return;
    this.button('',w-62,12,50,50,BLUE,()=>this.openSettings(),this.t('settings'),24,'settings');
    this.pixelIcon(this.root.querySelector('[data-focus="settings"]'),'gear');
    this.text('1.0.0',w-100,this.height-34,86,24,18,'version-label');

  }
  back() { this.button('x', 12, 12, 46, 46, MENU.Exit, () => { const g=this.game;g.state=({count:'modes',setup:'count'})[g.state]||'title';this.render(); }, this.t('back'), 28, 'back'); }
  menuScreen() {
    const g = this.game, w = this.width, h = this.height;
    if(g.state!=='settings')this.chrome();
    if (g.state==='title') {
    this.button(this.t('achievements'),w/2-100,h-218,200,52,YELLOW,()=>{g.state='achievements';this.render();},this.t('achievements'),26,'achievements');

    this.button('', w / 2 - 125, h - 145, 250, 125, WHITE, () => { g.state = 'modes'; this.render(); }, this.t('chooseCount'), 32, 'play');
    this.image('PlayButton', w / 2 - 45.78, h - 136.25, 105, 105);
    }
    if (g.state === 'title') return;
    this.modal(this.t(g.state === 'language' ? 'languageChoice' : g.state === 'setup' ? 'setupLabel' : 'chooseCount'));
    if(g.state!=='settings')this.back();
    if (g.state === 'settings') this.settingsScreen();
    else if(g.state==='achievements')this.achievementsScreen();
    else if(g.state==='modes'){
      ['classic','oneBoat','fast'].forEach((mode,i)=>this.button(this.t(mode),w/2-190,h/2-138+i*98,380,80,i===0?MENU['2 Players']:i===1?YELLOW:GREEN,()=>g.chooseMode(mode),this.t(mode),34,'mode-'+mode));
    }
    else if (g.state === 'count') {
      [1, 2, 3, 4].forEach((n, i) => {
        const x = w / 2 + (i % 2 ? 128 : -128), y = h / 2 - 150 + Math.floor(i / 2) * 155;
        const label = this.t('playerCount', { count: n });
        const b = this.button(label, x - 112, y, 224, 135, n === 1 ? PURPLE : MENU[n + ' Players'], () => g.chooseCount(n), label, 33, 'count-' + n);
        b.dataset.count = n;
      });

    } else if (g.state === 'setup') this.setupScreen();
  }
  playerPreview(slot){const canvas=document.createElement('canvas');canvas.className='player-preview';canvas.width=64;canvas.height=128;const c=canvas.getContext('2d');c.imageSmoothingEnabled=false;
    c.drawImage(this.assets.tinted('Player'),0,0,64,128);c.drawImage(this.assets.tinted('Pants',O.playerColors[slot.color]),20,72,28,44);c.drawImage(this.assets.tinted('Arm'),26,44,12,40);return canvas;}
  setupScreen(){const g=this.game,panel=this.flowPanel(this.t('setupLabel'));panel.classList.add('setup-panel');this.add('p','flow-message',this.t('colorHelp'));panel.dataset.count=String(g.setup.slots.length);const grid=this.add('div','setup-grid');const parent=this.dialog;
   g.setup.slots.forEach((slot,i)=>{const card=document.createElement('section');card.className='setup-card';grid.append(card);this.dialog=card;const ai=slot.type==='ai';this.add('h3','setup-player-title',this.t('playerName',{number:i+1}));
    if(i>0){const toggle=this.flowButton(this.t(ai?'ai':'human'),ai?PURPLE:GREEN,()=>g.toggleAI(i),'ai-'+i);toggle.dataset.ai=i;toggle.setAttribute('aria-pressed',String(ai));if(ai){const d=this.flowSelect(this.t('difficulty',{number:i+1}),AI_DIFFICULTIES.map(x=>[x,this.t(x)]),slot.aiDifficulty,v=>g.setAIDifficulty(i,v));d.dataset.difficulty=i;}}else this.add('p','flow-message',this.t('human'));
    card.append(this.playerPreview(slot));if(!ai){const field=this.flowInput(this.t('nameLabel',{number:i+1}),slot.name,v=>g.setName(i,v));field.dataset.player=i;field.dataset.focus='name-'+i;}const color=this.flowButton('■',O.playerColors[slot.color],()=>{if(ai){slot.color=freeColor(g.setup,i,(slot.color+1)%O.playerColors.length);this.render();}else g.nextColor(i);},'color-'+i);color.dataset.playerColor=i;color.setAttribute('aria-label',this.t('colorLabel',{number:i+1}));
   });this.dialog=parent;if(g.nameError)this.add('p','flow-message',this.t(g.nameError));const start=this.flowButton(this.t('start'),GREEN,()=>g.startGame(),'start');start.classList.add('setup-start');
    start.addEventListener('click',event=>{if(this.ignoreNextSetupStart){this.ignoreNextSetupStart=false;event.preventDefault();event.stopImmediatePropagation();}},true);
  }
  field(label,x,y,w,value='',type='text'){
    const input=this.add('input','player-name');this.place(input,x,y,w,44);input.type=type;input.value=value;input.placeholder=label;input.maxLength=type==='password'?64:24;input.setAttribute('aria-label',label);input.dataset.focus=label;input.autocomplete='off';return input;
  }
  flowPanel(title){
    const box=this.add('section','flow-panel');box.setAttribute('aria-label',title);this.dialog=box;
    const heading=this.add('h2','flow-heading',title);return box;
  }
  flowButton(text,tint,fn,id){const b=this.add('button','flow-button outlined',text);b.type='button';b.dataset.focus=id;b.style.setProperty('--fill',`rgb(${tint.r*255},${tint.g*255},${tint.b*255})`);b.addEventListener('click',()=>{this.game.audio.unlock().then(()=>this.game.audio.button()).catch(()=>{});fn();});return b;}
  flowSelect(label,options,value,fn){const l=this.add('label','flow-field');const span=document.createElement('span');span.textContent=label;l.append(span);const el=document.createElement('select');el.className='pixel-select';el.setAttribute('aria-label',label);el.dataset.focus=label;for(const [v,text]of options){const o=document.createElement('option');o.value=v;o.textContent=text;el.append(o);}el.value=value;el.addEventListener('change',()=>fn(el.value));l.append(el);return el;}
  flowInput(label,value,fn,type='text'){const l=this.add('label','flow-field');l.textContent=label;const el=document.createElement('input');el.type=type;el.className='player-name';el.maxLength=type==='password'?64:24;el.value=value;el.setAttribute('aria-label',label);el.dataset.focus=label;el.autocomplete='off';el.addEventListener('input',()=>fn(el.value));l.append(el);const isName=type==='text'&&[1,2,3,4].some(number=>label===this.t('nameLabel',{number}));if(isName){const error=document.createElement('span');error.className='field-error';error.setAttribute('aria-live','polite');el.addEventListener('blur',()=>{const result=el.value.trim()===''?{ok:true}:validateName(el.value);error.textContent=result.ok?'':this.t(result.error);el.setAttribute('aria-invalid',String(!result.ok));});l.append(error);}return el;}
  pixelIcon(button,kind){if(!button)return;const canvas=document.createElement('canvas');canvas.width=canvas.height=21;canvas.className='pixel-icon';canvas.setAttribute('aria-hidden','true');const c=canvas.getContext('2d');c.fillStyle='#fff';{for(const [x,y,w,h]of [[8,1,5,5],[8,15,5,5],[1,8,5,5],[15,8,5,5],[4,4,4,4],[13,4,4,4],[4,13,4,4],[13,13,4,4],[5,5,11,11]])c.fillRect(x,y,w,h);c.clearRect(8,8,5,5);}button.prepend(canvas);button.classList.add('icon-button');}
  openSettings(){this.confirmClear=false;this.settingsError=null;const g=this.game;this.settingsReturn=g.scene==='menu'?g.state:'pause';this.settingsDraft=g.settings.draft();this.bindingCapture=null;this.bindingsExpanded=false;this.unsavedPrompt=false;g.input.clear();if(g.scene==='menu')g.state='settings';else{g.settingsOpen=true;g.state='paused';}this.render();}
  settingsDirty(){return JSON.stringify(this.settingsDraft)!==JSON.stringify(this.game.settings.value);}
  closeSettings(){if(this.unsavedPrompt){this.unsavedPrompt=false;this.render();return;}if(this.settingsDirty()){this.unsavedPrompt=true;this.render();return;}this.finishSettings();}
  finishSettings(){const g=this.game;g.settingsOpen=false;this.bindingCapture=null;this.unsavedPrompt=false;g.input.clear();if(g.scene==='menu')g.state=this.settingsReturn||'title';this.render();}
  saveSettings(){if(!this.game.settings.save(this.settingsDraft)){this.settingsError='storageError';this.render();return;}this.finishSettings();}
  settingsScreen(){
    const g=this.game,d=this.settingsDraft||=(g.settings.draft());const panel=this.flowPanel(this.t('settings'));panel.classList.add('settings-panel');
    this.flowSelect(this.t('language'),Object.entries(LANGUAGE_NAMES),d.language,v=>d.language=v);
    for(const k of ['master','effects','music']){const label=this.add('label','flow-field');const text=document.createElement('span');text.textContent=this.t('volume_'+k)+' '+d[k]+'%';const range=document.createElement('input');range.type='range';range.min=0;range.max=100;range.value=d[k];range.setAttribute('aria-label',this.t('volume_'+k));range.dataset.focus='volume-'+k;range.addEventListener('input',()=>{d[k]=Number(range.value);text.textContent=this.t('volume_'+k)+' '+d[k]+'%';g.audio.setVolumes?.(d);});label.append(text,range);}
    this.flowButton(this.t('mapControls'),BLUE,()=>g.touchControls.openEditor(),'map-controls');
    if(this.settingsError)this.add('p','flow-message',this.t(this.settingsError));
    this.flowButton(this.t('saveSettings'),GREEN,()=>this.saveSettings(),'save-settings').classList.add('save-primary');
    const parent=this.dialog;this.dialog=null;
    this.button('x',12,12,46,46,RED,()=>this.closeSettings(),this.t('close'),28,'settings-close');
    this.dialog=parent;

    if(this.unsavedPrompt){panel.inert=true;this.dialog=null;const shade=this.add('div','shade confirm-shade');const box=this.add('section','save-confirm');box.setAttribute('role','dialog');box.setAttribute('aria-modal','true');box.setAttribute('aria-label',this.t('saveChanges'));this.dialog=box;this.add('h2','flow-heading',this.t('saveChanges'));this.add('p','flow-message',this.t('unsavedDescription'));this.flowButton(this.t('save'),GREEN,()=>this.saveSettings(),'confirm-save');this.flowButton(this.t('discard'),RED,()=>{g.audio.setVolumes?.(g.settings.value);this.settingsDraft=g.settings.draft();this.finishSettings();},'discard-settings');this.flowButton(this.t('cancel'),BLUE,()=>{this.unsavedPrompt=false;this.render();},'cancel-settings');}

  }
  achievementsScreen(){this.flowPanel(this.t('achievements'));for(const a of ACHIEVEMENTS){const unlocked=!!this.game.achievements.data.unlocked[a.id],row=this.add('article','achievement-row'+(unlocked?' is-unlocked':''));row.style.setProperty('--rarity',RARITIES[a.rarity]);row.append(achievementIcon(a.id));const content=document.createElement('div');const title=document.createElement('strong');title.textContent=this.t('achievement_'+a.id)+' · '+this.t('rarity_'+a.rarity);const description=document.createElement('p');description.textContent=this.t('achievement_desc_'+a.id);const progress=document.createElement('span');progress.textContent=this.t(unlocked?'unlocked':'locked')+' · '+Math.floor(this.game.achievements.progress(a))+' / '+a.target;content.append(title,description,progress);row.append(content);}}
  readyScreen() {
    // This mobile build relies on the real lower TouchControls buttons (or the
    // existing physical-keyboard bindings). Do not render a second set of
    // clickable ReadyUp buttons or an instruction banner over the game.
  }

  pauseScreen() {
    const w = this.width, h = this.height; this.modal(this.t('pauseLabel'));
    this.button(this.t('resume'),w/2-180,h/2-140,360,80,GREEN,()=>this.game.resume(),this.t('resume'),32,'resume');
    this.button(this.t('settings'),w/2-180,h/2-38,360,80,BLUE,()=>this.openSettings(),this.t('settings'),32,'pause-settings');
    this.button(this.t('menu'),w/2-180,h/2+64,360,80,RED,()=>this.game.loadMenu(),this.t('menu'),32,'menu');
  }

  resultScreen() {
    const g=this.game,p=g.winner;this.modal(this.t('gameOver'));this.flowPanel(g.mode==='fast'?this.t(g.players.length>1?'fastTeamLost':'fastSoloLost'):p?this.t('winner',{name:p.name}):this.t('gameOver')).classList.add('result-panel');
    if(p){const preview=this.playerPreview(g.setup.slots[p.id]);this.dialog.append(preview);}
    this.add('p','result-distance',this.t('finalDistance',{distance:roundEven(g.finalDistance||0)}));
    this.add('p','flow-message',this.t('runTime',{seconds:Math.floor((g.result?.durationMs||0)/1000)}));
    this.flowButton(this.t('menu'),RED,()=>g.loadMenu(),'menu');this.flowButton(this.t('again'),GREEN,()=>g.startGame(),'again');
  }

  render() {
    const scroll=this.root.querySelector('.flow-panel')?.scrollTop||0;
    const active=document.activeElement, isEditing=active instanceof HTMLInputElement && this.root.contains(active);
    const focus = this.root.contains(active) ? active?.dataset?.focus : null;
    const selection = isEditing && ['text','password'].includes(active.type) ? active.selectionStart : null;
    this.root.replaceChildren();this.respawnNodes=new Map();this.toastNode=null; this.dialog = null; this.resize(); this.distanceNode = null;this.challengeNode=null;
    const g = this.game, w = this.width;
    if (g.scene === 'menu') this.menuScreen();
    else {
      this.distanceNode = this.text('0 m', w - 185, 8, 172, 45, 36, 'outlined'); this.distanceNode.style.justifyContent = 'flex-end';
      if (g.state === 'ready') this.readyScreen();
      if(g.settingsOpen)this.settingsScreen();
      else if (g.state === 'paused') this.pauseScreen();
      if (g.state === 'over'&&!g.settingsOpen) this.resultScreen();
    }

    if(g.scene==='game'&&['playing','paused','ending'].includes(g.state)){const parent=this.dialog;this.dialog=null;this.respawnHUD=this.add('div','respawn-hud');this.toastNode=this.add('div','achievement-toast');this.toastNode.setAttribute('role','status');this.toastNode.setAttribute('aria-live','polite');this.dialog=parent;}else{this.respawnHUD=null;}
    this.update();
    this.game.touchControls?.sync();
    const panel=this.root.querySelector('.flow-panel');if(panel)panel.scrollTop=scroll;
    // Never open/reopen the virtual keyboard without a user's tap. In particular,
    // no fallback focus on the first control when entering the setup screen.
    const next=focus?[...this.root.querySelectorAll('[data-focus]')].find(el=>el.dataset.focus===focus&&!el.disabled&&!el.closest('[inert]')):null;
    if(next && (!isEditing || !window.matchMedia('(pointer:coarse)').matches)) {
      next.focus({preventScroll:true});
      if(next instanceof HTMLInputElement && selection!==null) next.setSelectionRange(selection,selection);
    }
  }
  updateGameplayHUD(){const g=this.game,visible=g.scene==='game'&&!g.settingsOpen&&['playing','paused'].includes(g.state);
    if(this.respawnHUD){this.respawnHUD.hidden=!visible;const waiting=g.mode==='fast'&&!g.gameOver?g.players.filter(p=>p.connected!==false&&!p.active&&Number.isFinite(p.respawnAt)):[];const ids=new Set(waiting.map(p=>p.id));for(const[id,node]of this.respawnNodes)if(!ids.has(id)){node.remove();this.respawnNodes.delete(id);}for(const p of waiting){let node=this.respawnNodes.get(p.id);if(!node){node=document.createElement('div');node.className='respawn-badge';node.style.setProperty('--player-color',`rgb(${p.pants.r*255},${p.pants.g*255},${p.pants.b*255})`);this.respawnHUD.append(node);this.respawnNodes.set(p.id,node);}const secs=Math.max(0,Math.ceil(p.respawnAt-g.time));node.textContent=this.t('respawnIn',{name:p.name,timer:String(Math.floor(secs/60)).padStart(2,'0')+':'+String(secs%60).padStart(2,'0')});node.title=p.name;}}
    if(this.toastNode){const now=performance.now();if(this.currentToast&&now>=this.toastUntil)this.currentToast=null;if(!this.currentToast&&g.achievements.queue.length){this.currentToast=g.achievements.queue.shift();this.toastUntil=now+4200;}this.toastNode.hidden=!visible||!this.currentToast;if(this.currentToast&&this.toastNode.dataset.id!==this.currentToast){this.toastNode.dataset.id=this.currentToast;const definition=ACHIEVEMENTS.find(a=>a.id===this.currentToast);this.toastNode.style.borderColor=RARITIES[definition.rarity];this.toastNode.replaceChildren(achievementIcon(this.currentToast));const text=document.createElement('span');text.textContent=this.t('unlocked')+' · '+this.t('achievement_'+this.currentToast)+' · '+this.t('rarity_'+definition.rarity);this.toastNode.append(text);}}
  }
  update() {
    const g=this.game;this.updateGameplayHUD();this.game.touchControls?.sync();
    if(this.distanceNode)this.distanceNode.textContent=roundEven(g.finalDistance??g.distance)+' m';

  }
}

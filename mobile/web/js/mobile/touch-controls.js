import {ORIGINAL as O} from '../config/original-values.js';
import {defaultLayout,readLayout,writeLayout,copyLayout,buttonSize,scaledButtonSize,viewRect,clampCenter,MIN_SCALE,MAX_SCALE} from './layout.js';
const rgb=c=>`rgb(${Math.round(c.r*255)},${Math.round(c.g*255)},${Math.round(c.b*255)})`;
const distance=(a,b)=>Math.hypot(a.clientX-b.clientX,a.clientY-b.clientY);
const midpoint=(a,b)=>({x:(a.clientX+b.clientX)/2,y:(a.clientY+b.clientY)/2});
export class TouchControls {
  constructor(game,stage=document.getElementById('stage')) {
    this.game=game;this.stage=stage;this.layout=readLayout();this.editor=null;
    this.held=new Map();this.buttons=new Map();
    this.layer=document.createElement('div');this.layer.id='mobile-touch-layer';stage.append(this.layer);
    this.pauseButton=document.createElement('button');this.pauseButton.type='button';this.pauseButton.className='mobile-pause outlined';
    this.pauseButton.textContent='Ⅱ';this.pauseButton.setAttribute('aria-label',this.t('pauseAction'));
    this.pauseButton.addEventListener('click',()=>{if(this.game.scene==='game'&&this.game.state==='playing'){this.releaseAll();this.game.pause();}});
    this.layer.append(this.pauseButton);
    this.safeProbe=document.createElement('div');this.safeProbe.style.cssText='position:absolute;visibility:hidden;pointer-events:none;width:0;height:0;padding:env(safe-area-inset-top,0px) env(safe-area-inset-right,0px) env(safe-area-inset-bottom,0px) env(safe-area-inset-left,0px)';stage.append(this.safeProbe);
    this.measureSafe();
    this.resize=()=>{this.cancelGestures();this.measureSafe();this.sync(true);};
    window.addEventListener('resize',this.resize,{passive:true});window.addEventListener('orientationchange',this.resize,{passive:true});
    window.visualViewport?.addEventListener('resize',this.resize,{passive:true});window.visualViewport?.addEventListener('scroll',this.resize,{passive:true});
    window.addEventListener('blur',()=>this.releaseAll());document.addEventListener('visibilitychange',()=>{if(document.hidden){this.releaseAll();this.cancelGestures();}this.resize();});
    window.addEventListener('pointerup',e=>this.release(e.pointerId),true);
    window.addEventListener('pointercancel',e=>this.release(e.pointerId),true);
    this.installImmersion();this.sync();
  }
  t(k,args) {return this.game.i18n.t(k,args);}
  installImmersion(){
    this.immersiveFailures=0;this.immersivePending=false;
    // The browser requires a fresh activation: request *inside* a legitimate menu click.
    this.onNaturalAction=e=>{
      if(!e.isTrusted||!e.target.closest?.('button[data-focus="play"],button[data-focus^="mode-"],button[data-focus^="count-"],button[data-focus="start"],button[data-focus="resume"]'))return;
      this.tryImmersion();
    };
    this.stage.addEventListener('click',this.onNaturalAction,true);
    this.onFullscreenChange=()=>{this.immersivePending=false;this.resize();};
    this.onFullscreenError=()=>{this.immersivePending=false;this.resize();};
    document.addEventListener('fullscreenchange',this.onFullscreenChange);
    document.addEventListener('webkitfullscreenchange',this.onFullscreenChange);
    document.addEventListener('fullscreenerror',this.onFullscreenError);
    this.immersionMonitor=()=>{const v=viewRect();const key=JSON.stringify([v,!!(document.fullscreenElement||document.webkitFullscreenElement)]);if(key!==this.lastImmersionRect){this.lastImmersionRect=key;this.resize();}}; // no request or unnecessary gesture cancellation
    this.immersionTimer=setInterval(this.immersionMonitor,10000);
    window.addEventListener('pagehide',()=>{clearInterval(this.immersionTimer);this.immersionTimer=null;});
    window.addEventListener('pageshow',()=>{if(!this.immersionTimer)this.immersionTimer=setInterval(this.immersionMonitor,10000);this.resize();});
  }
  tryImmersion(){
    if(!window.matchMedia?.('(pointer:coarse)').matches && window.innerHeight>540)return;
    if(document.fullscreenElement||document.webkitFullscreenElement||this.immersivePending||this.immersiveFailures>=2)return;
    if(navigator.userActivation&&navigator.userActivation.isActive===false)return;
    const request=this.stage.requestFullscreen||this.stage.webkitRequestFullscreen;
    if(typeof request!=='function'||document.fullscreenEnabled===false)return;
    this.immersivePending=true;
    try{
      const result=request.call(this.stage);
      Promise.resolve(result).then(()=>{
        this.immersivePending=false;this.immersiveFailures=0;
        if(screen.orientation&&typeof screen.orientation.lock==='function')Promise.resolve().then(()=>screen.orientation.lock('landscape')).catch(()=>{});
        this.resize();
      }).catch(()=>{this.immersivePending=false;this.immersiveFailures++;this.resize();});
    }catch{this.immersivePending=false;this.immersiveFailures++;this.resize();}
  }
  measureSafe(){const s=getComputedStyle(this.safeProbe);this.safe={safeTop:parseFloat(s.paddingTop)||0,safeRight:parseFloat(s.paddingRight)||0,
    safeBottom:parseFloat(s.paddingBottom)||0,safeLeft:parseFloat(s.paddingLeft)||0};}
  bounds(){return {...viewRect(),...this.safe};}
  size(){return buttonSize(this.bounds().width);}
  side(point,rect){return scaledButtonSize(this.size(),point.scale,rect);}
  saved(){const rect=this.bounds();return this.layout||defaultLayout(rect.width,rect.height,this.size());}
  localSlots(){const g=this.game;
    return g.setup.slots.map((slot,i)=>({slot,i,id:i})).filter(({slot,i})=>slot.type==='human'&&
      (!g.players.length||g.players.some(p=>p.id===i)));
  }
  visible(){const g=this.game;return !this.editor&&g.scene==='game'&&!g.settingsOpen&&
      ['ready','playing'].includes(g.state);}
  release(pointerId){const slot=this.held.get(pointerId);if(slot===undefined)return;
    this.held.delete(pointerId);this.game.input.releaseVirtual(pointerId);
    const b=this.buttons.get(slot);if(b&&!Array.from(this.held.values()).includes(slot))b.classList.remove('is-held');
  }
  releaseAll(){for(const id of Array.from(this.held.keys()))this.release(id);this.game.input.releaseAllVirtual();}
  createButton(id){const b=document.createElement('button');b.type='button';b.className='mobile-control outlined';b.dataset.control=String(id);b.textContent='';
    b.addEventListener('pointerdown',e=>{if(!this.visible()||this.held.has(e.pointerId))return;
      e.preventDefault();this.game.audio.unlock().catch(()=>{});this.held.set(e.pointerId,id);
      this.game.input.pressVirtual(id,e.pointerId);b.classList.add('is-held');try{b.setPointerCapture(e.pointerId);}catch{}
    });
    b.addEventListener('pointerup',e=>this.release(e.pointerId));b.addEventListener('pointercancel',e=>this.release(e.pointerId));
    b.addEventListener('lostpointercapture',e=>this.release(e.pointerId));
    b.addEventListener('contextmenu',e=>e.preventDefault());this.layer.append(b);this.buttons.set(id,b);return b;
  }
  sync(force=false){if(!this.layer)return;
    const locals=this.visible()?this.localSlots():[],ids=new Set(locals.map(x=>x.id));
    for(const [id,b] of this.buttons)if(!ids.has(id)){b.remove();this.buttons.delete(id);for(const [pointer,held] of this.held)if(held===id)this.release(pointer);}
    if(!locals.length&&this.held.size)this.releaseAll();
    const rect=this.bounds(),layout=this.saved();
    const signature=JSON.stringify({locals:locals.map(({slot,i,id})=>[i,id,slot.color,this.game.ready?.status[i]]),
      state:this.game.state,settings:this.game.settingsOpen,rect,layout});
    if(!force&&this.lastSignature===signature)return;
    this.lastSignature=signature;
    const pauseOn=!this.editor&&this.game.scene==='game'&&this.game.state==='playing'&&!this.game.settingsOpen;
    this.pauseButton.hidden=!pauseOn;this.pauseButton.setAttribute('aria-label',this.t('pauseAction'));
    for(const {slot,i,id} of locals){const b=this.buttons.get(id)||this.createButton(id),color=O.playerColors[slot.color]||O.playerColors[id];
      const size=this.side(layout[id],rect),pos=clampCenter(layout[id],rect,size);
      Object.assign(b.style,{left:(rect.x+pos.x-size/2)+'px',top:(rect.y+pos.y-size/2)+'px',width:size+'px',height:size+'px',backgroundColor:rgb(color)});
      b.setAttribute('aria-label',this.t('mobileControl',{number:id+1}));b.title=this.t('mobileControl',{number:id+1});
      b.disabled=this.game.state==='ready'&&!!this.game.ready?.status[i];
    }
    if(force&&this.editor)this.layoutEditor();
  }
  openEditor(){if(this.editor)return;this.releaseAll();
    const overlay=document.createElement('div');overlay.className='mobile-layout-editor';overlay.setAttribute('role','dialog');overlay.setAttribute('aria-modal','true');overlay.setAttribute('aria-label',this.t('mapControls'));
    const close=document.createElement('button');close.type='button';close.className='mobile-editor-action mobile-editor-cancel';close.textContent='×';close.title=close.ariaLabel=this.t('cancel');
    const save=document.createElement('button');save.type='button';save.className='mobile-editor-action mobile-editor-save';save.title=save.ariaLabel=this.t('save');
    // Filled orthogonal pixel geometry (no smooth-path SVG or external fonts).
    save.innerHTML='<svg aria-hidden="true" viewBox="0 0 24 24"><path fill="currentColor" fill-rule="evenodd" d="M2 1h17l3 3v19H2zm4 2v7h12V3h-3v5H9V3zm-1 10v8h14v-8zm3 2h8v5H8z"/></svg>';
    const reset=document.createElement('button');reset.type='button';reset.className='mobile-editor-reset';reset.textContent=this.t('resetControls');
    const message=document.createElement('div');message.className='mobile-editor-message';message.setAttribute('role','status');
    overlay.append(close,save,reset,message);this.stage.append(overlay);
    this.editor={overlay,close,save,reset,message,items:new Map(),pointers:new Map(),gestures:new Map(),draft:copyLayout(this.saved())};
    close.addEventListener('click',()=>this.closeEditor());save.addEventListener('click',()=>{
      if(!writeLayout(this.editor.draft)){message.textContent=this.t('storageError');return;}
      this.layout=copyLayout(this.editor.draft);this.closeEditor();this.sync(true);
    });
    reset.addEventListener('click',()=>{this.cancelGestures();const r=this.bounds();this.editor.draft=defaultLayout(r.width,r.height,this.size());this.layoutEditor();});
    for(let id=0;id<4;id++){const b=document.createElement('button');b.type='button';b.className='mobile-editor-control outlined';b.dataset.control=String(id);b.textContent=String(id+1);b.title=b.ariaLabel=this.t('mobileControl',{number:id+1});overlay.append(b);this.editor.items.set(id,b);
      b.addEventListener('pointerdown',e=>this.editorDown(e,id,b));
      b.addEventListener('pointermove',e=>this.editorMove(e));
      for(const event of ['pointerup','pointercancel','lostpointercapture'])b.addEventListener(event,e=>this.editorEnd(e));
      b.addEventListener('contextmenu',e=>e.preventDefault());
    }
    this.onEditorKey=e=>{if(e.key==='Escape'){e.preventDefault();e.stopImmediatePropagation();this.closeEditor();}};
    window.addEventListener('keydown',this.onEditorKey,true);this.sync();this.layoutEditor();close.focus();
  }
  editorPointers(id){return [...(this.editor?.pointers.values()||[])].filter(p=>p.id===id);}
  editorAnchor(id){
    const ed=this.editor;if(!ed)return;
    const pts=this.editorPointers(id),point=ed.draft[id];
    if(pts.length===1){ed.gestures.set(id,{mode:'drag',origin:{...point},at:{...pts[0]}});}
    else if(pts.length>=2){const [a,b]=pts;ed.gestures.set(id,{mode:'pinch',origin:{...point},at:midpoint(a,b),distance:Math.max(distance(a,b),1)});}
    else ed.gestures.delete(id);
  }
  editorDown(e,id,b){
    if(!this.editor||this.editor.pointers.has(e.pointerId))return;e.preventDefault();
    this.editor.pointers.set(e.pointerId,{id,clientX:e.clientX,clientY:e.clientY});this.editorAnchor(id);
    try{b.setPointerCapture(e.pointerId);}catch{}
  }
  editorMove(e){
    const ed=this.editor,p=ed?.pointers.get(e.pointerId);if(!p)return;e.preventDefault();
    p.clientX=e.clientX;p.clientY=e.clientY;
    const gesture=ed.gestures.get(p.id),pts=this.editorPointers(p.id),v=this.bounds();
    if(!gesture||!v.width||!v.height)return;
    let scale=gesture.origin.scale, dx=0,dy=0;
    if(gesture.mode==='pinch'&&pts.length>=2){
      const mid=midpoint(pts[0],pts[1]);scale=Math.max(MIN_SCALE,Math.min(MAX_SCALE,gesture.origin.scale*distance(pts[0],pts[1])/gesture.distance));
      dx=mid.x-gesture.at.x;dy=mid.y-gesture.at.y;
    }else if(gesture.mode==='drag'&&pts.length===1){dx=pts[0].clientX-gesture.at.clientX;dy=pts[0].clientY-gesture.at.clientY;}
    else return;
    const pos={x:gesture.origin.x+dx/v.width,y:gesture.origin.y+dy/v.height,scale};
    const side=this.side(pos,v),center=clampCenter(pos,v,side,true);
    ed.draft[p.id]={x:center.x/v.width,y:center.y/v.height,scale};this.layoutEditor();
  }
  editorEnd(e){const ed=this.editor,p=ed?.pointers.get(e.pointerId);if(!p)return;
    ed.pointers.delete(e.pointerId);this.editorAnchor(p.id);}
  cancelGestures(){if(!this.editor)return;this.editor.pointers.clear();this.editor.gestures.clear();}
  layoutEditor(){if(!this.editor)return;const v=this.bounds();
    for(const [id,b] of this.editor.items){const point=this.editor.draft[id],size=this.side(point,v),center=clampCenter(point,v,size,true);const slot=this.game.setup.slots.find(s=>s.type==='human'&&(s.localIndex??this.game.setup.slots.indexOf(s))===id);
      const color=O.playerColors[slot?.color??id]||O.playerColors[id];Object.assign(b.style,{left:(v.x+center.x-size/2)+'px',top:(v.y+center.y-size/2)+'px',width:size+'px',height:size+'px',backgroundColor:rgb(color)});
    }
  }
  closeEditor(){const ed=this.editor;if(!ed)return;this.cancelGestures();ed.overlay.remove();this.editor=null;window.removeEventListener('keydown',this.onEditorKey,true);this.sync(true);}
}

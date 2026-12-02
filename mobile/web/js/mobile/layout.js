// Position is normalized to the visible viewport; scale is independent per player.
// Preserve the original v1 localStorage key so {x,y} records migrate in place.
export const TOUCH_LAYOUT_KEY = 'tubejumpers.expanded.mobile.touch-layout.v1';
export const DEFAULT_X = Object.freeze([.125,.375,.625,.875]);
export const MIN_SCALE=.65;
export const MAX_SCALE=1.65;
export function defaultLayout(width=window.innerWidth,height=window.innerHeight,side=64) {
  return DEFAULT_X.map(x=>({x,y:Math.max(.1,1-(side/2+23)/Math.max(height,1)),scale:1}));
}
export function validLayout(data) {
  return Array.isArray(data)&&data.length===4&&data.every(p=>p&&typeof p==='object'&&
    Number.isFinite(p.x)&&Number.isFinite(p.y)&&p.x>=0&&p.x<=1&&p.y>=0&&p.y<=1&&
    (p.scale===undefined||(Number.isFinite(p.scale)&&p.scale>=MIN_SCALE&&p.scale<=MAX_SCALE)));
}
export function copyLayout(data) { return data.map(p=>({x:p.x,y:p.y,scale:p.scale??1})); }
export function readLayout() {
  try { const raw=localStorage.getItem(TOUCH_LAYOUT_KEY);if(raw){const data=JSON.parse(raw);if(validLayout(data))return copyLayout(data);} }
  catch {} return null;
}
export function writeLayout(data) {
  if(!validLayout(data))return false;
  try {localStorage.setItem(TOUCH_LAYOUT_KEY,JSON.stringify(copyLayout(data)));return true;}catch{return false;}
}
// Side length never grows beyond the four-slot default spacing on a small screen.
export function buttonSize(width) {return Math.max(44,Math.min(82,(width-32)/4-10));}
export function scaledButtonSize(base,scale,rect){
  const max=Math.max(44,Math.min(132,rect.width*.36,rect.height*.38));
  const min=Math.min(max,48);
  return Math.max(min,Math.min(max,base*Math.max(MIN_SCALE,Math.min(MAX_SCALE,scale??1))));
}
export function viewRect() {
  const v=window.visualViewport,stage=document.getElementById('stage');
  const width=stage?.clientWidth||document.documentElement.clientWidth||window.innerWidth;
  const height=stage?.clientHeight||document.documentElement.clientHeight||window.innerHeight;
  const vw=Math.min(width,v?.width||width),vh=Math.min(height,v?.height||height);
  return {x:Math.max(0,Math.min(width-vw,v?.offsetLeft||0)),
          y:Math.max(0,Math.min(height-vh,v?.offsetTop||0)),width:vw,height:vh};
}
export function clampCenter(position,rect,side,editor=false){
  const half=side/2,lower=Math.min(rect.width/2,half+5+(rect.safeLeft||0));
  const upper=Math.max(lower,rect.width-half-5-(rect.safeRight||0));
  const top=editor?Math.min(rect.height/4,76+half+(rect.safeTop||0)):half+5+(rect.safeTop||0);
  const bottom=Math.min(rect.height/2,half+9+(rect.safeBottom||0));
  const minY=Math.min(rect.height-bottom,top),maxY=Math.max(minY,rect.height-bottom);
  return {x:Math.max(lower,Math.min(upper,position.x*rect.width)),
    y:Math.max(minY,Math.min(maxY,position.y*rect.height))};
}

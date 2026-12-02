import { ACHIEVEMENTS,RARITIES } from '../gameplay/achievements.js';
// Original 32px compositions. Metric defines the subject; mode changes the scene geometry.
export function achievementIcon(id){const a=ACHIEVEMENTS.find(x=>x.id===id);const canvas=document.createElement('canvas');canvas.width=canvas.height=32;canvas.className='achievement-icon';canvas.setAttribute('aria-hidden','true');const c=canvas.getContext('2d');c.imageSmoothingEnabled=false;const r=(x,y,w,h,col)=>{c.fillStyle=col;c.fillRect(x,y,w,h);},gold='#ffd45a',blue='#55c8f6',white='#e7f6ff';
 const wave=(x,y)=>{r(x,y,13,3,blue);r(x+3,y-3,8,3,white);r(x+7,y-6,5,3,blue);};
 const boat=(x=3,y=23,w=25)=>{r(x,y,w,4,gold);r(x+3,y+4,w-6,2,'#a96e3d');r(x+2,y-2,w-4,2,'#fff0be');};
 const person=(x,y)=>{r(x+1,y,4,4,'#ffdfb0');r(x,y+4,6,6,white);r(x,y+10,6,3,'#64dc9d');r(x,y+13,2,3,white);r(x+4,y+13,2,3,white);};
 const star=(x,y)=>{r(x+2,y,3,8,gold);r(x,y+2,7,3,gold);};
 if(a?.mode==='classic'){boat(1,25,13);boat(18,25,13);}else if(a?.mode==='oneBoat')boat();else if(a?.mode==='fast'){boat();wave(0,29);r(23,18,7,2,white);r(25,14,5,2,white);}
 switch(a?.metric){case 'launch':person(13,4);r(4,7,5,2,white);break;
 case 'waves':wave(3,16);if(a.target>1){wave(15,21);wave(10,9);}break;
 case 'distance':if(a.mode==='any'){wave(0,27);wave(13,23);star(12,3);r(3,13,2,11,gold);r(27,9,2,12,gold);}else{r(17,4,2,16,white);r(19,4,10,6,a.target>100?'#be82f4':'#65de9e');if(a.target>100)star(4,5);else r(5,10,7,2,blue);}break;
 case 'sharks':r(3,13,24,6,'#95a9bb');r(14,8,3,6,'#95a9bb');r(26,10,3,11,'#95a9bb');r(7,14,2,2,'#172938');r(3,19,15,2,white);break;
 case 'drones':r(10,10,12,7,'#bdc9d8');r(4,7,24,2,white);r(7,5,2,12,blue);r(24,5,2,12,blue);r(15,17,2,4,white);break;
 case 'balls':r(9,4,14,17,'#fdf6cb');r(6,7,20,11,'#fdf6cb');r(13,4,5,17,'#ff8c6b');r(6,10,20,5,blue);break;
 case 'seconds':r(8,3,16,19,gold);r(5,6,22,13,gold);r(9,7,14,11,'#172938');r(15,7,2,8,white);r(15,13,6,2,white);break;
 case 'wins':star(12,3);r(11,11,10,7,gold);r(15,17,3,5,gold);r(11,21,11,2,gold);break;
 case 'respawns':person(14,3);r(4,5,7,3,'#6df6a5');r(3,5,3,15,'#6df6a5');r(3,18,7,3,'#6df6a5');r(8,15,3,9,'#6df6a5');break;
 }
 canvas.style.borderColor=RARITIES[a?.rarity]||white;return canvas;}

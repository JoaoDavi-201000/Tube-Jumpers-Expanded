import {fastPace} from './fast-mode.js';
import { ORIGINAL as O } from '../config/original-values.js';
import { PREFABS } from '../data/prefabs.js';
import { curves } from './world-difficulty.js';
import { choosePattern } from './wave-patterns.js';
export class WaveManager {
 constructor(game,tube,menu=false){this.game=game;this.tube=tube;this.menu=menu;this.nextHeight=2;this.nextWidth=1;this.lastPosition=0;this.wait=0;this.waves=[];this.pattern=null;this.cursor=0;this.pending=new Map();this.serial=0;}
 update(dt){const g=this.game,x=this.tube.entity.body.getPosition().x;
  for(const wave of this.waves){wave.fluid.surface=wave.body.getPosition().y+wave.height*.4;
   if(!wave.passed&&wave.body.getPosition().x-wave.width*.7>Math.max(...g.tubes.map(t=>t.entity.body.getPosition().x))+2){wave.passed=true;g.events.push({type:'wave_passed',height:wave.height,pattern:wave.pattern,time:g.time});const p=this.pending.get(wave.serial);if(p){p.passed++;if(p.closed&&p.passed===p.total)this.complete(wave.serial,p);}}
   if(g.time>=wave.expiry){g.physics.removeBody(wave.body);wave.removed=true;}}
  this.waves=this.waves.filter(w=>!w.removed);
  if(Math.abs(x-this.lastPosition)>this.wait&&this.waves.length<curves(this.menu?0:g.difficulty).maxWaves)this.create();
 }
 complete(serial,p){this.game.events.push({type:'wave_pattern_completed',pattern:p.id,time:this.game.time});this.pending.delete(serial);}
 cleanupWave(){if(this.waves.length>=curves(this.game.difficulty).maxWaves)return false;this.spawn(8,8,'cleanup',0);this.game.events.push({type:'large_wave_cleanup',time:this.game.time});return true;}
 spawn(height,width,pattern,serial){const g=this.game,api=g.physics.api,x=this.tube.entity.body.getPosition().x,y=(height-1)*.5-2.5,c=curves(this.menu?0:(g.difficultyLevelCached??g.difficulty));
  const body=g.physics.world.createBody({type:'kinematic',position:api.Vec2(x-20,y),linearVelocity:api.Vec2(c.waveSpeed*(g.mode==='fast'&&!this.menu?1.15:1),0)}),node=PREFABS.Wave[0];
  const polygon=node.components.find(c=>c.type==='PolygonCollider2D').data.m_Points.m_Paths[0];
  const fixture=body.createFixture(api.Polygon(polygon.map(p=>api.Vec2(p.x*width,p.y*height))),{isSensor:true});fixture.setUserData({layer:4,wave:true});
  const fluid={mask:4294967039,surface:y+.4*height,density:O.waveDensity*(1+.15*c.pressure),drag:O.waterDrag,angularDrag:O.waterAngularDrag};g.physics.addFluid(fixture,fluid);
  this.waves.push({body,height,width,expiry:g.time+O.waveLifetime,fluid,pattern,serial});g.events.push({type:'wave',time:g.time,x:x-20,y,width,height,nextWait:this.wait});g.events.push({type:'wave_spawned',height,width,pattern,time:g.time});
 }
 create(){const g=this.game,diff=this.menu?0:g.difficulty,c=curves(diff),x=this.tube.entity.body.getPosition().x;
  const initial=!this.pattern;
  if(initial||this.cursor>=this.pattern.sequence.length){if(this.pattern){const p=this.pending.get(this.serial);if(p){p.closed=true;if(p.passed===p.total)this.complete(this.serial,p);}}
   this.pattern=choosePattern(diff,g.rng,this.pattern?.id);this.cursor=0;this.serial++;this.pending.set(this.serial,{id:this.pattern.id,total:0,passed:0,closed:false});g.events.push({type:'wave_pattern_started',pattern:this.pattern.id,time:g.time});}
  const [hs,ws,gap]=this.pattern.sequence[this.cursor++];
  const height=initial?2:Math.min(11,Math.max(.5,g.rng.float(2,c.waveHeight)*hs)),width=initial?1:Math.min(15,Math.max(.6,height*ws*g.rng.float(.6,1)));
  this.nextHeight=height;this.nextWidth=width;this.wait=Math.max(1.5,(gap+width*.8)*c.gapScale/(g.mode==='fast'&&!this.menu?fastPace(diff):1));this.lastPosition=x;
  g.difficultyLevelCached=diff;this.spawn(height,width,this.pattern.id,this.serial);delete g.difficultyLevelCached;this.pending.get(this.serial).total++;
  if(this.cursor===this.pattern.sequence.length){const p=this.pending.get(this.serial);p.closed=true;}
  // Bound diagnostic pattern state even when a wave times out before passing.
  for(const [id]of this.pending)if(id<this.serial-24)this.pending.delete(id);
 }
}

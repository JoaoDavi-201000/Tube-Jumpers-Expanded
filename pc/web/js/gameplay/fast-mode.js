import { boatSpawn } from './spawn.js';
import { PREFABS } from '../data/prefabs.js';
import { makeEntity } from '../physics/factory.js';
export const FAST_RULES=Object.freeze({respawnSeconds:30,protectionSeconds:1.25,initialPace:1.8,maxPace:2.2,minObjectGap:.6});
export const fastPace=level=>FAST_RULES.initialPace+(FAST_RULES.maxPace-FAST_RULES.initialPace)*Math.max(0,Math.min(1000,level))/1000;
// The original two tubes remain. Stable player ID chooses its team tube on every return.
export class FastMode {
 constructor(game){this.game=game;}
 eliminate(player){player.respawnAt=this.game.time+FAST_RULES.respawnSeconds;player.aliveSince=null;}
 update(){const g=this.game;if(g.gameOver||!g.living.length)return;
  for(const p of g.players){
   if(!p.active&&p.respawnAt!==null&&Number.isFinite(p.respawnAt)&&g.time>=p.respawnAt){
    const tube=g.tubes[p.id%g.tubes.length],body=tube.entity.body,tp=body.getPosition(),pos=boatSpawn(g,p.id,g.players.length,true);
    const entity=makeEntity(g.physics,PREFABS.Player,{position:pos,kind:'Player'});p.entity=entity;entity.player=p;
    for(const b of entity.bodies.values())b.setLinearVelocity(body.getLinearVelocity());
    for(const s of entity.sprites)s.color=s.sprite==='Pants'?p.pants:p.skin;
    p.spawnId=g.roundId+':'+p.id+':'+((p.respawns||0)+1);g.entities.push(entity);p.active=true;p.enabled=true;p.lastContact=null;p.respawnAt=null;p.respawns=(p.respawns||0)+1;p.aliveSince=g.time;p.protectedUntil=g.time+FAST_RULES.protectionSeconds;
    if(!g.living.includes(p))g.living.push(p);g.events.push({type:'fast_respawn',player:p.id,total:p.respawns,time:g.time});
   }
   if(p.active){p.aliveSince??=0;const seconds=Math.floor(g.time-p.aliveSince);if(seconds!==(p.lastSurvivalSecond??-1)){p.lastSurvivalSecond=seconds;g.events.push({type:'fast_survival',player:p.id,seconds,time:g.time});}}
  }
 }
}

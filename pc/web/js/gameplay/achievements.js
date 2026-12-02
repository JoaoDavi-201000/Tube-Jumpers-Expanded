export const RARITIES=Object.freeze({common:'#53d578',rare:'#50aafa',epic:'#be82f4',mythic:'#ffd45a'});
const definitions=[];
for(const mode of ['classic','oneBoat','fast']){
 const prefix=mode==='oneBoat'?'boat':mode;
 const rows=[
  [prefix+'_launch','launch',1,'common'],[prefix+'_wave','waves',1,'common'],[prefix+'_waves_10','waves',10,'rare'],
  [prefix+'_distance_100','distance',100,'common'],[mode==='fast'?'fast_distance_250':prefix+'_distance_250','distance',250,'rare'],
  [prefix+'_shark','sharks',1,'epic'],[prefix+'_drone','drones',1,'epic'],[prefix+'_ball','balls',1,'rare'],
  [mode==='fast'?'fast_first_30_seconds':prefix+'_survival_30','seconds',30,'common'],
  [mode==='classic'?'classic_victory':mode==='oneBoat'?'one_boat_victory':'fast_first_respawn',mode==='fast'?'respawns':'wins',1,'epic']
 ];
 for(const [id,metric,target,rarity]of rows)definitions.push(Object.freeze({id,mode,metric,counter:mode+':'+metric,target,rarity}));
}
definitions.push(Object.freeze({id:'ocean_1000',mode:'any',metric:'distance',counter:'validDistance',target:1000,rarity:'mythic'}));
export const ACHIEVEMENTS=Object.freeze(definitions);
export const ACHIEVEMENTS_KEY='tubejumpers.expanded.achievements';
export function migrateAchievements(s={}){s=s&&typeof s==='object'&&!Array.isArray(s)?s:{};const data={version:3,counters:{},modes:[],unlocked:{},legacy:{...s.legacy},rounds:{}};
 if(s.version===3){for(const[k,v]of Object.entries(s.counters||{}))if(Number.isFinite(v)&&v>=0)data.counters[k]=v;data.rounds=Object.fromEntries(Object.entries(s.rounds||{}).filter(([k,v])=>v&&typeof v==='object').slice(-50));}
 const compatible=new Set(['classic_victory','one_boat_victory','fast_first_30_seconds','fast_first_respawn','fast_distance_250']);
 for(const[id,date]of Object.entries(s.unlocked||{}))if(typeof date==='string'){if(ACHIEVEMENTS.some(a=>a.id===id)&&(s.version===3||compatible.has(id)))data.unlocked[id]=date;else data.legacy[id]=date;}
 // Historical counters do not prove new objectives; retain old unlocks only with exact semantics.
 return data;
}
export class Achievements {
 constructor(game){this.game=game;this.data=migrateAchievements(game.i18n.storage.read(ACHIEVEMENTS_KEY,{}));this.queue=[];}
 event(e){const g=this.game,owned=p=>p?.type==='human';
 if(g.testMode||g.seededQA||!['classic','oneBoat','fast'].includes(g.mode)||!g.players.some(owned))return;
 const round=g.roundId;if(!round)return;const seen=this.data.rounds[round]||={events:[],played:false};
 const key=e.id||[e.type,e.time,e.player,e.object,e.total,e.seconds,e.distance].join(':');if(seen.events.includes(key))return;
 const eligible=p=>owned(p)&&p.active,active=g.players.some(eligible),player=g.players[e.player],c=this.data.counters,m=g.mode;let metric=null,value=null,add=false;
 if(e.type==='all-ready'){if(seen.played)return;seen.played=true;metric='launch';value=1;add=true;}
 else if(e.type==='wave_passed'&&active){metric='waves';value=1;add=true;}
 else if(e.type==='shark_passed'&&active){metric='sharks';value=1;add=true;}
 else if(e.type==='drone_passed'&&active){metric='drones';value=1;add=true;}
 else if(e.type==='ball_player_contact'&&eligible(player)){metric='balls';value=1;add=true;}
 else if(e.type==='distance_progress'&&active&&Number.isFinite(e.distance)&&e.distance>=0&&e.distance<=g.time*3.5+2){metric='distance';value=e.distance;c.validDistance=Math.max(c.validDistance||0,value);}
 else if(['human_survival','fast_survival'].includes(e.type)&&eligible(player)&&Number.isFinite(e.seconds)&&e.seconds>=0&&e.seconds<=g.time+1){metric='seconds';value=e.seconds;}
 else if(e.type==='fast_respawn'&&m==='fast'&&owned(player)&&Number.isSafeInteger(e.total)&&e.total>0){const k='respawn:'+player.profileId,prior=seen[k]||0;if(e.total<=prior)return;metric='respawns';value=e.total-prior;add=true;seen[k]=e.total;}
 else if(e.type==='result'&&owned(g.winner)){if(seen.result)return;seen.result=true;metric='wins';value=1;add=true;}
 if(metric===null)return;seen.events.push(key);seen.events=seen.events.slice(-1024);const counter=m+':'+metric;c[counter]=add?(c[counter]||0)+value:Math.max(c[counter]||0,value);
 for(const a of ACHIEVEMENTS)if((a.mode===m||a.mode==='any')&&!this.data.unlocked[a.id]&&(c[a.counter]||0)>=a.target){this.data.unlocked[a.id]=new Date().toISOString();this.queue.push(a.id);}
 this.data.rounds=Object.fromEntries(Object.entries(this.data.rounds).slice(-50));g.i18n.storage.write(ACHIEVEMENTS_KEY,this.data);
 }
 progress(a){return Math.min(a.target,this.data.counters[a.counter]||0);}
}

export const BALL_KINDS = ['Beach Ball', 'CicleTube'];
export class EntityLifecycle {
  constructor(game) { this.game = game; this.nextId = 0; this.cleanupUntil = 0; }
  register(entity, dead = false) {
    entity.lifecycle = { id: ++this.nextId, phase: dead ? 'sinking' : 'loose', born: this.game.time, waterSince: null, boatSince: null, tube: null, lastWave: 0, contacts: new Set(), distance: this.game.distance };
    delete entity.expiry;
    if (dead) this.sink(entity);
  }
  sink(e) {
    e.lifecycle.phase = 'sinking';
    for (const b of e.bodies.values()) { b.setGravityScale(.25); for(let f=b.getFixtureList(); f; f=f.getNext()) f.setSensor(true); }
  }
  update(dt) {
    const g = this.game;
    for (const e of g.entities) {
      const s = e.lifecycle; if (!s || e.destroyed) continue;
      const pos = e.body.getPosition(), vel = e.body.getLinearVelocity();
      if (s.phase === 'sinking') {
        for (const b of e.bodies.values()) { const v=b.getLinearVelocity(); b.setLinearVelocity({x:v.x,y:-1.4}); }
        if (pos.y < Math.min(-12, g.camera.y - g.camera.size - 3)) { e.destroy(); if(BALL_KINDS.includes(e.kind))g.events.push({type:'ball_sank',object:s.id,time:g.time}); }
        continue;
      }
      const tube = g.tubes.find(t => e.body.getContactList() && Math.abs(pos.x-t.entity.body.getPosition().x) < 1.65 && pos.y > -3.1 && pos.y < t.entity.body.getPosition().y+1.8 && [...e.bodies.values()].some(b => {
        for(let edge=b.getContactList();edge;edge=edge.next) if(edge.contact.isTouching() && edge.other === t.entity.body)return true; return false;
      }));
      const ball = BALL_KINDS.includes(e.kind);
      if (ball&&g.physics.waterContacts(e.body).some(c=>c.getFixtureA().getUserData()?.wave||c.getFixtureB().getUserData()?.wave))s.waveContact=g.time;
      if (tube) {
        if (s.boatSince === null) { s.boatSince=g.time; s.distance=g.distance; s.tube=tube; s.entrySide=Math.sign(pos.x-tube.entity.body.getPosition().x); if(ball)g.events.push({type:'ball_entered_boat',object:s.id,time:g.time}); }
        if(ball) {
          g.events.push({type:'ball_remained_boat',object:s.id,seconds:g.time-s.boatSince,distance:g.distance-s.distance,time:g.time});
          if(Math.sign(pos.x-tube.entity.body.getPosition().x)!==s.entrySide && Math.abs(pos.x-tube.entity.body.getPosition().x)>.5 && !s.crossed){s.crossed=true;g.events.push({type:'ball_crossed_boat',object:s.id,time:g.time});}
        }
        if (g.time-s.boatSince >= 15 && Math.hypot(vel.x-tube.entity.body.getLinearVelocity().x,vel.y)<1 && g.time>=this.cleanupUntil && !s.cleanupTriggered && g.waves.cleanupWave()) {
          s.cleanupTriggered=true; this.cleanupUntil=g.time+20; s.lastWave=g.time;
          g.events.push({type:'boat_cleanup_wave',object:s.id,time:g.time});
        }
      } else if(s.boatSince!==null) {
        if(ball)g.events.push({type:(s.waveContact!==undefined&&g.time-s.waveContact<2||s.cleanupTriggered&&g.time-s.lastWave<15)?'wave_ejected_ball':'ball_left_boat',object:s.id,time:g.time});
        s.boatSince=null; s.tube=null;
      }
      const water = !tube && pos.y < -2.9;
      if(water && s.waterSince===null) { s.waterSince=g.time; if(ball)g.events.push({type:'ball_entered_water',object:s.id,time:g.time}); }
      if(!water)s.waterSince=null;
      if(ball && Math.hypot(vel.x,vel.y)>.3) {s.movingSince??=g.time;g.events.push({type:'ball_moving',object:s.id,seconds:g.time-s.movingSince,time:g.time});}else s.movingSince=null;
      if (s.waterSince!==null && g.time-s.waterSince>=4) this.sink(e);
      if(!tube && (Math.abs(pos.x-g.camera.x)>90 || pos.y < -16))e.destroy();
    }
  }
}

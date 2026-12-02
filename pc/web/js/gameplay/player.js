import { ORIGINAL as O } from '../config/original-values.js';
import { HumanController } from './controllers/human-controller.js';
export class PlayerController {
  constructor(entity, id, name, skin, pants, controlSource = new HumanController(id)) {
    this.entity = entity; this.id = id; this.name = name; this.skin = skin; this.pants = pants;
    this.active = true; this.enabled = false; this.showName = true; this.ready = false;
    this.controlSource = controlSource; this.streak = 0;
    this.respawnAt=null;this.respawns=0;this.aliveSince=null;this.protectedUntil=0;
    entity.player = this;
    for (const s of entity.sprites) s.color = s.sprite === 'Pants' ? pants : skin;
  }
  update(game) {
    if (!this.enabled || !this.active) return;
    if (this.controlSource.active(game, this)) this.entity.body.applyForceToCenter({ x: -O.playerSpeed, y: 0 }, true);
    if (game.time>=(this.protectedUntil||0)&&this.entity.body.getPosition().y < O.deathY) this.die(game);
  }
  water(game) {
    if (!this.active || !this.enabled || game.time<(this.protectedUntil||0)) return;
    const x = this.entity.body.getPosition().x;
    if (game.tubes.some(t => { const gap = x - t.entity.body.getPosition().x; return gap < O.tubeProtection && gap > -O.tubeProtection; })) return;
    this.die(game);
  }
  die(game) {
    if (!this.active) return;
    game.removePlayer(this);
    const p = this.entity.body.getPosition(); game.splashes.create(p.x, p.y - 0.7);
    this.active = false; this.enabled = false; if(game.fast)this.entity.destroy();else game.lifecycle.register(this.entity, true);
    game.events.push({type:'player_entered_water',player:this.id,time:game.time});
    if(game.mode!=='fast' && this.lastContact && game.time-this.lastContact.time<2 && game.players[this.lastContact.player]?.active) game.events.push({type:'player_pushed_water',player:this.id,performer:this.lastContact.player,time:game.time});
    game.events.push({type:'player_died',player:this.id,time:game.time});
    game.events.push({ type: 'death', player: this.id, time: game.time });
  }
}

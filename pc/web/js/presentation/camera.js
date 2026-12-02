import { ORIGINAL as O } from '../config/original-values.js';
import { clamp, lerp } from '../core/math.js';
export class Camera {
  constructor(menu) { this.menu = menu; this.x = 0; this.y = menu ? O.menuHeight : O.cameraHeight; this.size = 5; this.backgroundX = 0; this.lastRepeat = 0; this.highPlayer = null; }
  update(game, dt) {
    const tubeX = game.distanceTube.entity.body.getPosition().x;
    if (!this.menu) {
      if (!this.highPlayer || this.highPlayer.entity.destroyed) this.highPlayer = game.living[0] || game.players[game.players.length - 1];
      let best = this.highPlayer.entity.body.getPosition().y;
      for (const p of game.living) { const height = p.entity.body.getPosition().y; if (height > best) { this.highPlayer = p; best = height; } }
      const height = clamp(best + (O.cameraHeight + 3), -3, 6);
      if (height > O.cameraHeight) { this.y = height * 0.5; this.size = this.y + 5; }
      else { this.y = O.cameraHeight; this.size = 5; }
    }
    const offset = this.menu || game.mode==='oneBoat' ? 0 : O.cameraXOffset;
    this.x = lerp(tubeX + offset, this.x, dt * 5);
    const backgroundTarget = this.lastRepeat + (tubeX - this.lastRepeat) / O.backgroundLerp;
    this.backgroundX = lerp(backgroundTarget + offset, this.backgroundX, dt * 5);
    if (this.backgroundX - this.x > O.backgroundRepeatThreshold) { this.backgroundX = this.x; this.lastRepeat = tubeX; }
  }
}

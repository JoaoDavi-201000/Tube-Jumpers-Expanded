import { RNG } from '../core/rng.js';
import { ORIGINAL as O } from '../config/original-values.js';
export class SplashManager {
  constructor(game) { this.game = game; this.particles = []; this.rng = new RNG(game.rng.initialSeed ^ 0x51a57); }
  create(x, y) {
    const g = this.game; g.audio.splash();
    // Original burst40..60, speed4..5,size.05...25,lifetime5,gravityModifier1.
    for (let i = this.rng.int(40, 61); i > 0; i--) {
      const angle = this.rng.float(Math.PI * 0.15, Math.PI * 0.85), speed = this.rng.float(4, 5);
      this.particles.push({ x, y, vx: Math.cos(angle) * speed, vy: Math.sin(angle) * speed, size: this.rng.float(0.05, 0.25), end: g.time + O.splashLifetime });
    }
  }
  update(dt) {
    for (const p of this.particles) { p.vy += O.gravity.y * dt; p.x += p.vx * dt; p.y += p.vy * dt; }
    this.particles = this.particles.filter(p => p.end > this.game.time);
  }
}

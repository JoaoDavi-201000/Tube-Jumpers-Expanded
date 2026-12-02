import { RNG } from '../../core/rng.js';
// Only a boolean press/release reaches PlayerController. Perception is current world state.
export const AI_POLICY = Object.freeze({
  easy: Object.freeze({ cadence: 0.32, lookahead: 0.12, noise: 0.48, tolerance: 0.35, mistake: 0.14 }),
  medium: Object.freeze({ cadence: 0.16, lookahead: 0.24, noise: 0.20, tolerance: 0.15, mistake: 0.045 }),
  hard: Object.freeze({ cadence: 0.065, lookahead: 0.30, noise: 0.065, tolerance: 0.06, mistake: 0.012 })
});
export class AIController {
  constructor(difficulty = 'medium', seed = 0) {
    this.difficulty=AI_POLICY[difficulty]?difficulty:'medium';this.policy = AI_POLICY[difficulty] || AI_POLICY.medium; this.rng = new RNG(seed);
    this.nextDecision = this.rng.next()*this.policy.cadence;this.bias=0;this.biasUntil=0;this.goal=null;this.pressed = false; this.decisions = 0; this.presses = 0;
  }
  setDifficulty(difficulty) { if (!AI_POLICY[difficulty]) return false; this.difficulty=difficulty;this.policy = AI_POLICY[difficulty]; this.nextDecision = 0; return true; }
  active(game, player) {
    this.goal=game.challenge?.active?.id||null;
    if (game.time < this.nextDecision) return this.pressed;
    const p = this.policy, pos = player.entity.body.getPosition(), velocity = player.entity.body.getLinearVelocity();
    const visible = game.tubes.filter(t => !t.entity.destroyed);
    const horizon = p.lookahead;
    // Find a tube reachable without a rightward action. Predict relative drift, not future RNG.
    const candidates = visible.map(t => {
      const body = t.entity.body, tp = body.getPosition(), tv = body.getLinearVelocity();
      return { body, x: tp.x + tv.x * horizon, y: tp.y, vx: tv.x, gap: pos.x - tp.x };
    });
    candidates.sort((a, b) => Math.abs(a.gap) + (a.gap < -1.1 ? 3 : 0) - Math.abs(b.gap) - (b.gap < -1.1 ? 3 : 0));
    const target = candidates[0]; if (!target) return false;
    if(game.time>=this.biasUntil){const zones=[-.78,-.48,0,.45,.72];this.bias=zones[this.rng.int(0,zones.length)]*(this.difficulty==='hard'?.7:1);this.biasUntil=game.time+1.2+this.rng.next()*3;}
    let aim = target.x+this.bias;
    // A nearby existing hazard can bias the landing point within the protective tube interval.
    for (const entity of game.entities) {
      if (!['Shark', 'Drone', 'Beach Ball', 'CicleTube', 'Swimer'].includes(entity.kind) || entity.destroyed) continue;
      const hp = entity.body.getPosition(), hv = entity.body.getLinearVelocity();
      const hx = hp.x + hv.x * horizon, hy = hp.y + hv.y * horizon;
      if (Math.abs(hx - aim) < 1.1 && Math.abs(hy - pos.y) < 1.6) aim += hx >= aim ? -0.25 : 0.25;
    }
    const noise = (this.rng.next() * 2 - 1) * p.noise;
    const predictedX = pos.x + velocity.x * horizon;
    this.pressed = predictedX > aim + p.tolerance + noise;
    const pressure = game.worldPressure || 0;
    if (this.rng.next() < Math.min(0.30, p.mistake + pressure * 0.05)) this.pressed = !this.pressed;
    this.nextDecision = game.time + p.cadence * (0.85 + this.rng.next() * 1.6);
    this.decisions++; if (this.pressed) this.presses++;
    return this.pressed;
  }
}

import { ORIGINAL as O } from '../config/original-values.js';
export class GameLoop {
  constructor(game, renderer, ui) { this.game = game; this.renderer = renderer; this.ui = ui; this.accumulator = 0; this.previous = null; this.frames = 0; }
  frame(now) {
    const g = this.game, realDt = this.previous === null ? 0 : Math.min(O.maxFrameStep, Math.max(0, (now - this.previous) / 1000)); this.previous = now;
    const dt = g.scaled ? realDt : 0;
    this.accumulator += dt;
    while (this.accumulator >= O.fixedStep) { g.fixed(O.fixedStep); this.accumulator -= O.fixedStep; }
    // Unity executes Update after the fixed steps; AddForce accumulates for the next step.
    g.update(dt); g.input.endFrame(); this.renderer.render(g); this.ui.update(); this.frames++;
    this.handle = requestAnimationFrame(t => this.frame(t));
  }
  start() {
    document.addEventListener('visibilitychange', () => { this.previous = null; this.accumulator = 0; });
    this.handle = requestAnimationFrame(t => this.frame(t));
  }
  stop() { cancelAnimationFrame(this.handle); }
}

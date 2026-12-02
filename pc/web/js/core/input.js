import { ORIGINAL as O } from '../config/original-values.js';
export class Input {
  constructor(target) {
    this.bindings=[...O.playerControls]; this.held = new Set(); this.pressed = new Set();
    target.addEventListener('keydown', e => {
      if (e.target instanceof HTMLInputElement || e.target instanceof HTMLTextAreaElement || e.target instanceof HTMLSelectElement || e.target?.isContentEditable) return;
      if (e.code !== 'Escape' && !this.bindings.includes(e.code)) return;
      if (e.repeat || e.ctrlKey || e.altKey || e.metaKey) return;
      e.preventDefault(); if (!this.held.has(e.code)) this.pressed.add(e.code);
      this.held.add(e.code);
    });
    target.addEventListener('keyup', e => this.held.delete(e.code));
    window.addEventListener('blur', () => this.clear());
    document.addEventListener('visibilitychange', () => { if (document.hidden) this.clear(); });
  }
  setBindings(keys) { this.bindings=[...keys];this.clear(); }
  down(id) { return this.pressed.has(this.bindings[id]); }
  escapeDown() { return this.pressed.has('Escape'); }
  active(id) {
    const pads = navigator.getGamepads?.() || [];
    // Unity "joystick N button 1": the second physical button is held.
    return this.held.has(this.bindings[id]) || !!pads[id]?.buttons[1]?.pressed;
  }
  endFrame() { this.pressed.clear(); }
  clear() { this.held.clear(); this.pressed.clear(); }
}

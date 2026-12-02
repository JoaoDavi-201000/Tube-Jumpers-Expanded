export class ReadyUp {
  constructor(slots) { this.status = typeof slots === 'number' ? Array(slots).fill(false) : slots.map(s => s.type === 'ai'); this.complete = false; }
  ready(id, game) {
    if (this.complete || id < 0 || id >= this.status.length || this.status[id]) return;
    this.status[id] = true; game.players[id].ready = true;
    game.events.push({ type: 'ready', player: id, time: game.time });
    if (this.status.every(Boolean)) {
      this.complete = true;
      for (const t of game.tubes) t.speed = 4;
      for (const p of game.players) { p.enabled = true; p.showName = false; }
      game.state = 'playing'; game.events.push({ type: 'all-ready', time: game.time });
    }
    game.ui.render();
  }
  update(game) {
    for (let id = 0; id < Math.min(4,game.players.length); id++) if (game.input.down(id)) this.ready(id, game);
  }
}

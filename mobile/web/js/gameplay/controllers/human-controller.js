export class HumanController {
  constructor(id) { this.id = id; }
  active(game) {
    return game.input.active(this.id);
  }
}

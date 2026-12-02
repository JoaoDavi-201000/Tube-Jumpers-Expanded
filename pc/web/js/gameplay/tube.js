import { Line } from '../presentation/line.js';
import { lerp } from '../core/math.js';
export class TubeController {
  constructor(entity, target = null) {
    this.entity = entity; this.target = target;
    const node = entity.nodes.find(n => n.components.some(c => c.type === 'MonoBehaviour' && c.data.script === 'Line'));
    const data = node.components.find(c => c.type === 'MonoBehaviour' && c.data.script === 'Line').data;
    const holder = entity.nodes.find(n => n.id === node.parent);
    this.line = new Line(data.lineLength, data.lineHieght, holder.position); this.speed = entity.script.Speed;
    this.adjust = !!entity.script.ajustSpeed; this.currentSpeed = 0; this.extraSpeed = 0; this.splashTime = 0;
  }
  update(dt) {
    if (this.adjust && this.target) {
      const gap = this.entity.body.getPosition().x - this.target.entity.body.getPosition().x;
      this.extraSpeed = gap > 6 ? 2 : gap < 4 ? -2 : 0;
    }
    this.splashTime += dt;
  }
  fixed(dt) {
    // Original comparison is currentSpeed != speed; keep this small quirk.
    if (this.currentSpeed !== this.speed) this.currentSpeed = lerp(this.currentSpeed, this.speed + this.extraSpeed, dt);
    const v = this.entity.body.getLinearVelocity();
    this.entity.body.setLinearVelocity({ x: -this.currentSpeed, y: v.y });
  }
  splash(game) {
    if (this.splashTime > 1) {
      const p = this.entity.body.getPosition(); game.splashes.create(p.x + 1, p.y - 0.7);
    }
    this.splashTime = 0;
  }
}

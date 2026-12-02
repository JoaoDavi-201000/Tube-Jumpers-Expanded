import { SPRITES } from '../data/sprites.js';
import { ORIGINAL as O } from '../config/original-values.js';
import { rotate } from '../core/math.js';
export class Renderer {
  constructor(canvas, assets) { this.canvas = canvas; this.assets = assets; this.context = canvas.getContext('2d', { alpha: false }); this.ropeAngles = new WeakMap(); }
  resize() {
    const ratio = Math.min(window.devicePixelRatio || 1, 2);
    const stage=this.canvas.parentElement;
    const width = stage?.clientWidth || window.innerWidth, height = stage?.clientHeight || window.innerHeight;
    if (this.canvas.width !== Math.round(width * ratio) || this.canvas.height !== Math.round(height * ratio)) {
      this.canvas.width = Math.round(width * ratio); this.canvas.height = Math.round(height * ratio);
    }
    this.ratio = ratio; this.width = width; this.height = height;
  }
  sprite(id, x, y, sx = 1, sy = 1, angle = 0, color, flipX = false, flipY = false) {
    const c = this.context, image = this.assets.tinted(id, color), ppu = SPRITES[id].ppu;
    c.save(); c.translate(x, y); c.rotate(-angle); c.scale(flipX ? -1 : 1, flipY ? -1 : 1);
    c.drawImage(image, -image.width / ppu * sx / 2, -image.height / ppu * sy / 2, image.width / ppu * sx, image.height / ppu * sy); c.restore();
  }
  render(game) {
    this.resize(); const c = this.context, camera = game.camera, scale = Math.min(this.height / (2 * camera.size), this.width / 9);
    c.setTransform(this.ratio, 0, 0, this.ratio, 0, 0); c.fillStyle = '#3ec8d1'; c.fillRect(0, 0, this.width, this.height);
    c.save(); c.translate(this.width / 2, this.height / 2); c.scale(scale, -scale); c.translate(-camera.x, -camera.y);
    // Images are drawn upright in a world whose y-axis points upward.
    const screenSprite = (...args) => {
      const [id, x, y, sx = 1, sy = 1, angle = 0, color, flipX = false, flipY = false] = args;
      const image = this.assets.tinted(id, color), ppu = SPRITES[id].ppu;
      c.save(); c.translate(x, y); c.rotate(angle); c.scale(flipX ? -1 : 1, flipY ? 1 : -1);
      c.drawImage(image, -image.width / ppu * sx / 2, -image.height / ppu * sy / 2, image.width / ppu * sx, image.height / ppu * sy); c.restore();
    };
    c.imageSmoothingEnabled = false;
    const halfWidth = this.width / scale / 2, first = Math.floor((camera.x - halfWidth - camera.backgroundX) / O.backgroundWidth) - 1, last = Math.ceil((camera.x + halfWidth - camera.backgroundX) / O.backgroundWidth) + 1;
    for (let k = first; k <= last; k++) screenSprite('BackgroundT New', camera.backgroundX + k * O.backgroundWidth, 0, 1, 1, 0, { r: 1, g: 1, b: 1, a: 0.828 });
    for (const t of game.tubes) {
      const { start, length, angle: a } = t.line.update(t.entity.body.getPosition(),t.entity.body.getAngle());
      const end=t.line.endpoint(camera,halfWidth);c.beginPath();c.moveTo(start.x,start.y);c.lineTo(end.x,end.y);c.strokeStyle='#343b36';c.lineWidth=.15;c.stroke();
    }
    const sprites = game.entities.flatMap(e => e.sprites).sort((a, b) => a.order - b.order);
    for (const s of sprites) {
      const local = s.body.getWorldPoint(s.local);
      screenSprite(s.sprite, local.x, local.y, s.scale.x, s.scale.y, s.body.getAngle() + s.angle, s.color, !!s.flipX, !!s.flipY);
    }
    for (const wave of game.waves.waves) { const p = wave.body.getPosition(); screenSprite('Wave', p.x, p.y, wave.width, wave.height); }
    for (const particle of game.splashes.particles) { c.fillStyle = '#1e50c3'; c.fillRect(particle.x, particle.y, particle.size, particle.size); }
    c.fillStyle = '#1e50c3'; const bottom = camera.y - this.height / (2 * scale), left = camera.x - halfWidth;
    // Flat sprite covers y<=-3; TopWater covers [-3,-2.9].
    c.fillRect(left - 1, bottom - 1, halfWidth * 2 + 2, Math.max(0, -2.9 - bottom + 1));
    c.restore();
    for (const p of game.players) {
      if ((!p.showName && !p.streak) || p.entity.destroyed || !p.active) continue;
      const pos = p.entity.body.getPosition(), x = this.width / 2 + (pos.x - camera.x) * scale, y = this.height / 2 - (pos.y + 0.8 - camera.y) * scale;
      c.save(); c.font = `${0.2 * scale}px Flappy`; c.textAlign = 'center'; c.textBaseline = 'middle';
      c.strokeStyle = '#000'; c.lineWidth = Math.max(1, 0.04 * scale); c.lineJoin = 'miter';
      if (p.showName) { c.strokeText(p.name, x, y); c.fillStyle = p.ready ? '#00ff00' : '#fff'; c.fillText(p.name, x, y); }
      if (p.streak > 0) { const sy = y - (p.showName ? 0.25 * scale : 0); c.font = `${0.22 * scale}px Flappy`; c.strokeText('×' + p.streak, x, sy); c.fillStyle = '#ffe13a'; c.fillText('×' + p.streak, x, sy); }
      c.restore();
    }
  }
}

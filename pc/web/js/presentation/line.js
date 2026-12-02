// Port of Line.Start/Update: store the parent angle and recompute it from
// the child's previous world position, even when gameplay time is paused.
export class Line {
  constructor(length = 20, height = 0, offset = { x: -1.491, y: 0.3 }) {
    this.length = length; this.height = height; this.offset = offset; this.angle = 0;
  }
  endpoint(camera,halfWidth) {const x=Math.min(this.start.x-1,camera.x-halfWidth-Math.max(50,halfWidth*3));return {x,y:this.height};}
  update(tubePosition, angle=0) {
    this.start = { x: tubePosition.x + this.offset.x*Math.cos(angle)-this.offset.y*Math.sin(angle), y: tubePosition.y + this.offset.x*Math.sin(angle)+this.offset.y*Math.cos(angle) };
    const childY = this.start.y - this.length * 0.5 * Math.sin(this.angle);
    this.angle = Math.atan2(this.height - childY, -this.length) - Math.PI;
    return this;
  }
}

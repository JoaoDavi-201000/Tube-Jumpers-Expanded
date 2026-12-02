import { vec } from '../core/math.js';
export function areaCentroid(points) {
  if (points.length < 3) return { area: 0, center: vec() };
  let twice = 0, x = 0, y = 0;
  for (let i = 0; i < points.length; i++) {
    const a = points[i], b = points[(i + 1) % points.length], cross = a.x * b.y - b.x * a.y;
    twice += cross; x += (a.x + b.x) * cross; y += (a.y + b.y) * cross;
  }
  return Math.abs(twice) < 1e-12 ? { area: 0, center: vec() } : { area: Math.abs(twice / 2), center: vec(x / (3 * twice), y / (3 * twice)) };
}
export function clipBelow(points, y) {
  const result = [];
  for (let i = 0; i < points.length; i++) {
    const a = points[i], b = points[(i + 1) % points.length], ia = a.y <= y, ib = b.y <= y;
    if (ia) result.push(a);
    if (ia !== ib) { const t = (y - a.y) / (b.y - a.y); result.push(vec(a.x + t * (b.x - a.x), y)); }
  }
  return result;
}
export function fixturePolygon(fixture) {
  const shape = fixture.getShape(), body = fixture.getBody();
  if (shape.getType() === 'polygon') return shape.m_vertices.map(v => body.getWorldPoint(v));
  if (shape.getType() === 'circle') {
    const center = body.getWorldPoint(shape.m_p), r = shape.m_radius;
    return Array.from({ length: 64 }, (_, i) => vec(center.x + r * Math.cos(i * Math.PI / 32), center.y + r * Math.sin(i * Math.PI / 32)));
  }
  return [];
}
// Convex sensor overlap at the current transforms. Cached Box2D contacts are
// refreshed before integration and would otherwise delay effector exits a step.
export function overlaps(a, b, margin = 0) {
  for (const poly of [a, b]) for (let i = 0; i < poly.length; i++) {
    const p = poly[i], q = poly[(i + 1) % poly.length], nx = -(q.y - p.y), ny = q.x - p.x;
    let amin = Infinity, amax = -Infinity, bmin = Infinity, bmax = -Infinity;
    for (const v of a) { const d = nx * v.x + ny * v.y; amin = Math.min(amin, d); amax = Math.max(amax, d); }
    for (const v of b) { const d = nx * v.x + ny * v.y; bmin = Math.min(bmin, d); bmax = Math.max(bmax, d); }
    const tolerance = margin * Math.hypot(nx, ny);
    if (amax + tolerance < bmin || bmax + tolerance < amin) return false;
  }
  return a.length >= 3 && b.length >= 3;
}

// Mathf-compatible helpers: round halves to the even integer, not Math.round.
export const f32 = Math.fround;
export const clamp = (v, a, b) => Math.max(a, Math.min(b, v));
export const lerp = (a, b, t) => f32(f32(a) + f32(f32(b - a) * clamp(t, 0, 1)));
export function roundEven(value) {
  const lo = Math.floor(value), part = value - lo;
  return part < 0.5 ? lo : part > 0.5 ? lo + 1 : lo % 2 === 0 ? lo : lo + 1;
}
export const vec = (x = 0, y = 0) => ({ x, y });
export function rotate(p, angle) {
  const c = Math.cos(angle), s = Math.sin(angle);
  return vec(c * p.x - s * p.y, s * p.x + c * p.y);
}

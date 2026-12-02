// One environmental scale, shared by every mode. AI policies remain separate.
export function levelFor(distance) {
  if (!Number.isFinite(distance)) return 0;
  return Math.max(0, Math.min(1000, Math.floor((distance + 1e-8) / 25) * 25));
}
export function curves(level) {
  const n = Math.max(0, Math.min(1000, level)) / 1000, pressure = n * n;
  return { level: Math.floor(n * 40) * 25, normalized: n, tier: Math.floor(n * 40), pressure,
    spawnMin: 2 - 1.3 * pressure, spawnMax: 10 - 8.4 * n,
    maxObjects: Math.round(14 + 18 * n), maxWaves: Math.round(12 + 12 * n),
    waveSpeed: 3 * (1 + .5 * pressure), gapScale: 1 - .7 * pressure,
    waveHeight: 8 + 3 * pressure, overlap: .1 + .5 * pressure };
}
export const pressureFor = distance => curves(levelFor(distance)).pressure;
export function spawnInterval(rng, level) {
  const c = curves(level); return rng.float(c.spawnMin, Math.max(c.spawnMin + .1, c.spawnMax));
}

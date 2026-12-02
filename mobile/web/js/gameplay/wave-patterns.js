// [height multiplier, width multiplier, world-distance gap] after the previous wave.
const registry = [
  ['swell',0,[[.45,2,5]]], ['steep',0,[[.8,.6,5]]], ['narrow',75,[[1.1,.5,5]]], ['wall',125,[[1.25,1.4,7]]],
  ['double',100,[[.7,1,4],[.8,1,4]]], ['ascending',150,[[.55,1,4],[1.1,1,4]]],
  ['descending',150,[[1.1,1,4],[.55,1,4]]], ['staircase-up',250,[[.5,1,4],[.8,1,4],[1.1,1,4]]],
  ['staircase-down',250,[[1.1,1,4],[.8,1,4],[.5,1,4]]], ['alternating',250,[[1,1,4],[.4,1,3],[1,1,4]]],
  ['saw',400,[[.4,1,3],[.9,1,3],[.4,1,3],[1.1,1,4]]], ['rapid',300,[[.4,.6,2],[.5,.7,2],[.4,.6,2],[.6,.7,2]]],
  ['lull-wall',150,[[.25,1,9],[1.3,1.5,6]]], ['aftershocks',350,[[1.2,1.3,4],[.4,.7,3],[.5,.7,3]]],
  ['twin-peaks',200,[[1.1,.8,3],[1.1,.8,4]]], ['uneven-pair',100,[[.5,.7,3],[.9,1.5,5]]],
  ['short-long-short',225,[[.6,.6,3],[.7,1.8,5],[.6,.6,3]]], ['long-short-long',275,[[.7,1.8,5],[.6,.6,3],[.8,1.8,5]]],
  ['rising',500,[[.4,1,3],[.6,1,3],[.8,1,3],[1.2,1,4]]], ['falling',500,[[1.2,1,4],[.8,1,3],[.6,1,3],[.4,1,3]]],
  ['mixed',550,[[.8,.8,3],[1.2,1.3,4],[.4,.6,2],[.9,1,3]]], ['high-low-high',350,[[1.1,1,4],[.35,.8,3],[1.1,1,4]]],
  ['deceptive',400,[[.25,1,8],[1.2,.8,3],[1,1,3]]], ['rolling',650,[[.7,1.5,4],[.8,1.5,4],[1,1.5,4],[.8,1.5,4],[1.1,1.5,4]]]
];
export const WAVE_PATTERNS = Object.freeze(registry.map(([id,minLevel,sequence]) => ({id,minLevel,sequence})));
export function choosePattern(level, rng, previous) {
  const options = WAVE_PATTERNS.filter(p => p.minLevel <= level && p.id !== previous);
  const weights = options.map(p => 1 + (level / 1000) * (p.sequence.length - 1) * 3);
  let value = rng.next() * weights.reduce((a,b) => a+b,0);
  return options.find((_,i) => (value -= weights[i]) < 0) || options.at(-1);
}

// A test seed is opt-in. Ordinary games start from cryptographic browser entropy.
export class RNG {
  constructor(seed) {
    this.state = seed === undefined ? crypto.getRandomValues(new Uint32Array(1))[0] : Number(seed) >>> 0;
    this.initialSeed = this.state;
  }
  next() {
    this.state = (Math.imul(this.state, 1664525) + 1013904223) >>> 0;
    return this.state / 4294967296;
  }
  float(a, b) { return Math.fround(a + (b - a) * this.next()); }
  int(a, b) { return a + Math.floor(this.next() * (b - a)); }
}

// Persistence is optional: denied access, quota failures and corrupt data never block play.
export class Storage {
  constructor(backend) {
    this.memory = new Map();
    try { this.backend = backend === undefined ? globalThis.localStorage : backend; } catch { this.backend = null; }
  }
  read(key, fallback) {
    try {
      const value = this.memory.has(key) ? this.memory.get(key) : this.backend?.getItem(key);
      return value == null ? fallback : JSON.parse(value);
    } catch { return fallback; }
  }
  write(key, value) {
    const json = JSON.stringify(value); this.memory.set(key, json);
    try { this.backend?.setItem(key, json); return true; } catch { return false; /* Keep the session value. */ }
  }
}

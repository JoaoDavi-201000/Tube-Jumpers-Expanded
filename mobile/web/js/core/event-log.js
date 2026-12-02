// Bounded diagnostics; never retain a full history across hours of play.
export class EventLog extends Array {
  subscribe(fn) { (this.listeners ||= new Set()).add(fn); return ()=>this.listeners.delete(fn); }
  push(...events) {
    for(const e of events){if(e&&typeof e==='object'){this.sequence=(this.sequence||0)+1;e.id??='event:'+this.sequence;}}
    for(const e of events)for(const fn of this.listeners||[])fn(e);
    const size = super.push(...events);
    if (size > 512) this.splice(0, size - 512);
    return this.length;
  }
}

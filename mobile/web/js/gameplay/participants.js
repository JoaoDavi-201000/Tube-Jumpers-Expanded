import { ORIGINAL as O } from '../config/original-values.js';
export const AI_NAMES = Object.freeze(['Nova', 'Pip', 'Bolt', 'Milo', 'Zig', 'Luna', 'Finn', 'Rex', 'Kiki', 'Ace', 'Nico', 'Rio', 'Dex', 'Sky', 'Toby']);
export const AI_DIFFICULTIES = Object.freeze(['easy', 'medium', 'hard']);
export function makeSetup(count = 2) {
  const setup = { count, slots: Array.from({ length: count }, (_, i) => ({ type: 'human', name: '', color: i, aiDifficulty: 'medium', defaultName: true, streak: 0 })) };
  // Old QA/editor API remains available; slots own every value.
  for (const [alias, key] of [['names', 'name'], ['colors', 'color']]) Object.defineProperty(setup, alias, {
    enumerable: false,
    get: () => new Proxy(setup.slots.map(s => s[key]), { set(array, index, value) {
      if (/^\d+$/.test(String(index)) && setup.slots[index]?.type === 'human') {
        setup.slots[index][key] = value; if (key === 'name') setup.slots[index].defaultName = value === '';
      }
      array[index] = value; return true;
    } }),
    set: values => setup.slots.forEach((s, i) => { if (s.type === 'human' && values[i] !== undefined) { s[key] = values[i]; if (key === 'name') s.defaultName = values[i] === ''; } })
  });
  return setup;
}
export function toggleAI(setup, id, rng) {
  if (!Number.isInteger(id) || id < 1 || id >= setup.count) return false;
  const slot = setup.slots[id];
  if (slot.type === 'ai') {
    Object.assign(slot, slot.humanBackup, { type: 'human' }); delete slot.humanBackup; slot.color = freeColor(setup, id, slot.color); return true;
  }
  slot.humanBackup = { name: slot.name, color: slot.color, defaultName: slot.defaultName };
  const usedNames = new Set(setup.slots.filter(s => s.type === 'ai').map(s => s.name));
  const names = AI_NAMES.filter(n => !usedNames.has(n));
  const colors = O.playerColors.map((_, i) => i).filter(c => !setup.slots.some((s, i) => i !== id && s.color === c));
  Object.assign(slot, { type: 'ai', name: names[rng.int(0, names.length)], color: colors[rng.int(0, colors.length)], defaultName: false });
  return true;
}

export function freeColor(setup, id, requested) {
 const used = new Set(setup.slots.filter((_,i)=>i!==id).map(s=>s.color));
 for(let i=0;i<10;i++){const c=((requested+i)%10+10)%10;if(!used.has(c))return c;}
 throw new RangeError("No free participant color");
}

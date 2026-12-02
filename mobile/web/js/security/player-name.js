export const MAX_NAME_LENGTH = 24;
// Code points keep rejected terms out of display/logs. Extend this shared seed deliberately.
export const BLOCKED_CODES = Object.freeze([
  [102,117,99,107], [115,104,105,116], [98,105,116,99,104], [97,115,115,104,111,108,101],
  [99,117,110,116], [100,105,99,107], [112,117,116,97], [112,117,116,111],
  [109,101,114,100,97], [99,97,114,97,108,104,111], [112,111,114,114,97], [102,111,100,97],
  [112,101,110,100,101,106,111], [99,97,98,114,111,110], [106,111,100,101,114],
  [99,111,106,111,110,101,115], [118,97,100,105,97], [98,117,99,101,116,97]
]);
const blocked = BLOCKED_CODES.map(c => String.fromCodePoint(...c));
export function nameKey(name) {
  return name.normalize('NFKD').replace(/\p{M}/gu, '').toLowerCase()
    .replace(/[01345789@$!]/g, c => ({ '0':'o','1':'i','3':'e','4':'a','5':'s','7':'t','8':'b','9':'g','@':'a','$':'s','!':'i' })[c])
    .replace(/[^a-z0-9]/g, '');
}
export function validateName(raw) {
  if (typeof raw !== 'string' || raw.length > 160 || /[\p{Cc}\p{Cf}\p{Cs}]/u.test(raw)) return { ok: false, error: 'invalidName' };
  const name = raw.normalize('NFKC').trim().replace(/\s+/gu, ' '), key = nameKey(name);
  if (!name || !key || [...name].length > MAX_NAME_LENGTH || !/^[\p{L}\p{N} ._\-@$!]+$/u.test(name)) return { ok: false, error: 'invalidName' };
  const words = name.normalize('NFKD').replace(/\p{M}/gu,'').split(/\s+/u).map(nameKey);
  if (blocked.some(term => key === term || words.includes(term) || key === term.repeat(2))) return { ok: false, error: 'invalidName' };
  return { ok: true, name, key };
}

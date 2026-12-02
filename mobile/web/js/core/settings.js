import { ORIGINAL as O } from '../config/original-values.js';
export const SETTINGS_KEY='tubejumpers.expanded.settings';
export const DEFAULT_SETTINGS=Object.freeze({version:1,language:'en',master:100,effects:100,music:100,bindings:O.playerControls});
export function validBindings(keys){return Array.isArray(keys)&&keys.length===4&&new Set(keys).size===4&&keys.every(k=>/^Key[A-Z]$|^Digit[0-9]$|^Arrow(Left|Right|Up|Down)$|^Space$/.test(k));}
export function normalizeSettings(value,language='en'){const d={...DEFAULT_SETTINGS,language,bindings:[...O.playerControls]};if(!value||typeof value!=='object')return d;for(const key of ['master','effects','music'])if(Number.isFinite(value[key]))d[key]=Math.round(Math.max(0,Math.min(100,value[key])));if(['en','pt-BR','es'].includes(value.language))d.language=value.language;if(validBindings(value.bindings))d.bindings=[...value.bindings];return d;}
export class Settings {
 constructor(game){this.game=game;this.value=normalizeSettings(game.i18n.storage.read(SETTINGS_KEY,null),game.i18n.locale);this.apply();}
 draft(){return structuredClone(this.value);}
 save(draft){if(!validBindings(draft.bindings))return false;const value=normalizeSettings(draft,this.value.language);if(this.game.i18n.storage.write(SETTINGS_KEY,value)===false)return false;this.value=value;this.apply();return true;}
 apply(){const g=this.game;g.input.setBindings?.(this.value.bindings);g.audio.setVolumes?.(this.value);g.i18n.setLocale(this.value.language);g.input.clear();}
}

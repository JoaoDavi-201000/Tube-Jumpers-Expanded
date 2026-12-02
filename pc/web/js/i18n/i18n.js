import en from './en.js';
import pt from './pt-BR.js';
import es from './es.js';
import { Storage } from '../core/storage.js';
export const LOCALES = { en, 'pt-BR': pt, es };
export const LANGUAGE_NAMES = { en: 'English', 'pt-BR': 'Português (Brasil)', es: 'Español' };
export class I18n {
  constructor(storage = new Storage()) {
    this.storage = storage; this.listeners = new Set();
    const saved = storage.read('tubejumpers.expanded.language', storage.read('tubejumpers.language', 'en'));
    this.locale = Object.hasOwn(LOCALES, saved) ? saved : 'en'; this.storage.write('tubejumpers.expanded.language',this.locale); this.applyDocument();
  }
  t(key, values = {}) {
    let text = LOCALES[this.locale][key] ?? en[key];
    if (text === undefined) throw new Error('Missing translation: ' + key);
    if (typeof text === 'object') text = text[values.count === 1 ? 'one' : 'other'];
    return text.replace(/\{(\w+)\}/g, (_, name) => String(values[name] ?? ''));
  }
  applyDocument() { if (globalThis.document) document.documentElement.lang = this.locale; }
  setLocale(locale) {
    if (!Object.hasOwn(LOCALES, locale)) return false;
    this.locale = locale; this.storage.write('tubejumpers.expanded.language', locale); this.applyDocument();
    for (const fn of this.listeners) fn(); return true;
  }
  subscribe(fn) { this.listeners.add(fn); return () => this.listeners.delete(fn); }
}

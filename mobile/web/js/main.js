import { Assets } from './core/assets.js';
import { AudioManager } from './core/audio.js';
import { Input } from './core/input.js';
import { TouchControls } from './mobile/touch-controls.js';
import { RNG } from './core/rng.js';
import { Game } from './gameplay/game-manager.js';
import { Renderer } from './presentation/renderer.js';
import { UI } from './presentation/ui.js';
import { GameLoop } from './core/game-loop.js';
import { I18n } from './i18n/i18n.js';
const i18n = new I18n();
document.getElementById('loading').textContent = i18n.t('loading');
document.getElementById('stage').setAttribute('aria-label', i18n.t('gameLabel'));
document.getElementById('game').setAttribute('aria-label', i18n.t('sceneLabel'));
i18n.subscribe(() => {
  document.getElementById('stage').setAttribute('aria-label', i18n.t('gameLabel'));
  document.getElementById('game').setAttribute('aria-label', i18n.t('sceneLabel'));
});
async function boot() {
  const assets = new Assets(i18n), audio = new AudioManager(i18n);
  audio.installAutoplayUnlock();
  await Promise.all([assets.load(), audio.load()]);
  const seed = new URLSearchParams(location.search).get('seed');
  const game = new Game(new Input(window), audio, new RNG(seed === null ? undefined : seed), i18n);
  game.testMode=new URLSearchParams(location.search).get('test')==='1';game.seededQA=seed!==null;
  const renderer = new Renderer(document.getElementById('game'), assets), ui = new UI(document.getElementById('ui'), game, assets);
  game.ui = ui; game.touchControls=new TouchControls(game); ui.render();
  window.addEventListener('resize', () => {
    if(game.scene==='menu' && game.state==='setup') ui.resize();
    else ui.render();
  });
  window.visualViewport?.addEventListener('resize',()=>ui.updateMobileViewport(),{passive:true});
  window.visualViewport?.addEventListener('scroll',()=>ui.updateMobileViewport(),{passive:true});
  const loop = new GameLoop(game, renderer, ui); loop.start(); document.getElementById('loading').remove();
  // Read-only inspection by default. Test-only mutations require ?test=1.
  window.tubeJumpers = { snapshot: () => game.snapshot(), events: () => game.events.slice(), seed: game.rng.initialSeed };
  if (new URLSearchParams(location.search).get('test') === '1') Object.assign(window.tubeJumpers, { game, loop, assets, audio });
}
boot().catch(error => {
  console.error(error); const el = document.getElementById('loading');
  el.textContent = i18n.t('loadError') + ' ' + error.message;
});

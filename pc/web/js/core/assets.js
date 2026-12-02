import { assetURL } from './runtime-assets.js';
import { SPRITES } from '../data/sprites.js';
export class Assets {
  constructor(i18n) { this.i18n = i18n; this.images = new Map(); this.tints = new Map(); this.buttons = new Map(); }
  async load() {
    await Promise.all(Object.entries(SPRITES).map(([id, s]) => new Promise((resolve, reject) => {
      const img = new Image(); img.onload = () => { this.images.set(id, img); resolve(); };
      img.onerror = () => reject(Error(this.i18n ? this.i18n.t('missingSprite', { file: s.file }) : 'Missing sprite: ' + s.file)); img.src = assetURL(s.file);
    })));
    await document.fonts.load('40px Flappy');
  }
  tinted(id, color = { r: 1, g: 1, b: 1, a: 1 }) {
    const key = id + ':' + [color.r, color.g, color.b, color.a].join(',');
    if (this.tints.has(key)) return this.tints.get(key);
    const img = this.images.get(id); if (!img) throw Error(this.i18n ? this.i18n.t('unknownSprite', { id }) : 'Unknown sprite: ' + id);
    const canvas = document.createElement('canvas'); canvas.width = img.width; canvas.height = img.height;
    const c = canvas.getContext('2d'); c.drawImage(img, 0, 0);
    const pixels = c.getImageData(0, 0, img.width, img.height);
    for (let i = 0; i < pixels.data.length; i += 4) {
      pixels.data[i] *= color.r; pixels.data[i + 1] *= color.g;
      pixels.data[i + 2] *= color.b; pixels.data[i + 3] *= color.a;
    }
    c.putImageData(pixels, 0, 0); this.tints.set(key, canvas); return canvas;
  }
  buttonURL(color, width = 100, height = 100) {
    const key = [width, height, color.r, color.g, color.b, color.a].join(',');
    if (this.buttons.has(key)) return this.buttons.get(key);
    const image = this.tinted('ImageButton', color), canvas = document.createElement('canvas');
    canvas.width = width; canvas.height = height;
    const c = canvas.getContext('2d'); c.imageSmoothingEnabled = false;
    // Original spriteBorder: left8,bottom15,right8,top13; UI Image.Type=Sliced.
    const xs = [0,8,92,100], ys = [0,13,85,100], dx = [0,8,width-8,width], dy = [0,13,height-15,height];
    for (let y=0;y<3;y++) for(let x=0;x<3;x++) c.drawImage(image,xs[x],ys[y],xs[x+1]-xs[x],ys[y+1]-ys[y],dx[x],dy[y],dx[x+1]-dx[x],dy[y+1]-dy[y]);
    const url = canvas.toDataURL(); this.buttons.set(key,url); return url;
  }
}

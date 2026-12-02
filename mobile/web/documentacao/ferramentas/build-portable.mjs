import {build} from 'esbuild';
import {readFile,writeFile,mkdir,readdir} from 'node:fs/promises';
import {fileURLToPath} from 'node:url';
import path from 'node:path';
import {createHash} from 'node:crypto';
const root=fileURLToPath(new URL('../../',import.meta.url));
const read=p=>readFile(path.join(root,p),'utf8');
const mime={'.png':'image/png','.ico':'image/x-icon','.ttf':'font/ttf','.wav':'audio/wav'};
const assets={};
for(const folder of ['sprites','audio','fonts','branding'])for(const name of (await readdir(path.join(root,'assets',folder))).sort()){
 const key='assets/'+folder+'/'+name,bytes=await readFile(path.join(root,key));
 assets[key]='data:'+(mime[path.extname(name)]||'application/octet-stream')+';base64,'+bytes.toString('base64');
}
const js=await build({entryPoints:[path.join(root,'js/main.js')],absWorkingDir:root,bundle:true,write:false,format:'iife',platform:'browser',target:'es2022',legalComments:'inline',logOverride:{'duplicate-object-key':'silent'},minify:false,charset:'utf8'});
let css=(await read('css/base.css'))+'\n'+await read('css/ui.css')+'\n'+await read('css/mobile.css');
css=css.replace(/url\(['"]?([^)'"\s]+)['"]?\)/g,(all,p)=>{
 const key=path.posix.normalize(path.posix.join('css',p));
 if(!assets[key])throw new Error('Unknown CSS asset: '+p);
 return 'url("'+assets[key]+'")';
});
let html=await read('documentacao/fonte/index.source.html');
html=html.replace(/  <link rel="stylesheet"[^>]+>\n/g,'').replace(/  <script[^>]+>[\s\S]*?<\/script>\n/g,'');
html=html.replace(/href="(assets\/[^\"]+)"/g,(all,key)=>'href="'+assets[key]+'"');
const scriptSafe=s=>s.replace(/<\/script/gi,'<\\/script');
html=html.replace('</head>','<style>\n'+css+'\n</style>\n</head>');
// All runtime resources are embedded; file:// needs no service or configuration.
html=html.replace('</body>',`<script>\n${scriptSafe(await read('vendor/planck.js'))}\n</script>\n<script>\nglobalThis.__TJ_ASSETS=${JSON.stringify(assets)};\n${scriptSafe(js.outputFiles[0].text)}\n</script>\n</body>`);
await mkdir(path.join(root,'documentacao','publicacao_web'),{recursive:true});
await writeFile(path.join(root,'index.html'),html);
await writeFile(path.join(root,'documentacao/publicacao_web/index.html'),html);
await writeFile(path.join(root,'documentacao/publicacao_web/LICENSES.md'),await read('documentacao/licencas/LICENSES.md'));
console.log(JSON.stringify({build:'portable/web',bytes:Buffer.byteLength(html),sha256:createHash('sha256').update(html).digest('hex'),assets:Object.keys(assets).length}));

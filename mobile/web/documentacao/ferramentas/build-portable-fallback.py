#!/usr/bin/env python3
"""Dependency-free, deterministic source bundler for the project's restricted ESM dialect.
Used only if npm/esbuild is unavailable. Raises on unsupported syntax or cycles.
"""
from pathlib import Path
import re,base64,hashlib,json,mimetypes,sys
root=Path(__file__).resolve().parents[2]
entry='js/main.js'
modules={};visiting=set();order=[]
pattern=re.compile(r'^import\s+(.*?)\s+from\s+\'([^\']+)\';?\s*$',re.M)


def visit(name):
 if name in modules:return
 if name in visiting:raise ValueError('Circular ESM module: '+name)
 visiting.add(name)
 data=(root/name).read_text()
 deps=[]
 for spec,rel in pattern.findall(data):
  if not rel.startswith('.'):raise ValueError('Unexpected external import '+rel)
  resolved=(Path(name).parent/rel)
  import posixpath
  target=posixpath.normpath(str(resolved))
  if not target.startswith('js/') :raise ValueError('Bad path: '+target)
  visit(target);deps.append((spec,target))
 modules[name]=(data,deps);visiting.remove(name);order.append(name)
visit(entry)
print('Source modules',len(order))


def emit(name):
 src,deps=modules[name];src=pattern.sub('',src)
 if re.search(r'\bimport\s*\(',src):raise ValueError('unsupported dynamic import: '+name)
 imports=[]
 for spec,target in deps:
  if spec.startswith('{'):
   bindings=spec[1:-1].strip().replace(' as ',': ')
   imports.append('const {'+bindings+'} = __m['+json.dumps(target)+'];')
  elif re.match(r'^[a-zA-Z_$][\w$]*$',spec):
   imports.append('const '+spec+' = __m['+json.dumps(target)+'].default;')
  else:raise ValueError('Unsupported import '+spec)
 names=[]
 for m in re.finditer(r'^export\s+(?:(?:async\s+)?function|class|const|let|var)\s+([A-Za-z_$][\w$]*)',src,re.M):names.append(m[1])
 if re.search(r'^export default',src,re.M):
  names.append('default');src=re.sub(r'^export default',r'const __default =',src,flags=re.M)
 src=re.sub(r'^export\s+(?=(?:async\s+)?function|class|const|let|var)', '',src,flags=re.M)
 if re.search(r'^export\s+',src,re.M):raise ValueError('Unknown export: '+name)
 values=','.join(json.dumps(n)+':'+('__default' if n=='default' else n) for n in names)
 return '/* '+name+' */\n(()=>{\n'+'\n'.join(imports)+'\n'+src+'\n__m['+json.dumps(name)+']={'+values+'};\n})();\n'

main='(()=>{ "use strict";const __m=Object.create(null);\n'+''.join(map(emit,order))+'})();'
assets={}
for folder in ['sprites','audio','fonts','branding']:
 for p in sorted((root/'assets'/folder).iterdir()):
  data=p.read_bytes();mime={'.png':'image/png','.ico':'image/x-icon','.ttf':'font/ttf','.wav':'audio/wav'}.get(p.suffix,'application/octet-stream')
  assets[p.relative_to(root).as_posix()]='data:'+mime+';base64,'+base64.b64encode(data).decode()
css=(root/'css/base.css').read_text()+'\n'+(root/'css/ui.css').read_text()+'\n'+(root/'css/mobile.css').read_text()
def css_url(match):
 import posixpath
 key=posixpath.normpath('css/'+match[1]);assert key in assets,key
 return 'url("'+assets[key]+'")'
css=re.sub(r'url\([\'\"]?([^\)\'\"\s]+)[\'\"]?\)',css_url,css)
html=(root/'documentacao/fonte/index.source.html').read_text()
html=re.sub(r'  <link rel="stylesheet"[^>]+>\n','',html)
html=re.sub(r'  <script[^>]+>[\s\S]*?</script>\n','',html)
html=re.sub(r'href="(assets/[^\"]+)"',lambda m:'href="'+assets[m[1]]+'"',html)
html=html.replace('</head>','<style>\n'+css+'\n</style>\n</head>')
def safe(s):return re.sub(r'</script',r'<\\/script',s,flags=re.I)
html=html.replace('</body>',(''+'<script>\n'+safe((root/'vendor/planck.js').read_text())+'\n</script>\n'
                          +'<script>\nglobalThis.__TJ_ASSETS='+json.dumps(assets,ensure_ascii=False,separators=(',',':'))+';\n'
                          +safe(main)+'\n</script>\n</body>'))
(root/'index.html').write_text(html)
(root/'documentacao/publicacao_web').mkdir(exist_ok=True)
(root/'documentacao/publicacao_web/index.html').write_text(html)
(root/'documentacao/publicacao_web/LICENSES.md').write_text((root/'documentacao/licencas/LICENSES.md').read_text())
print('HTML bytes',len(html.encode()),'sha256',hashlib.sha256(html.encode()).hexdigest(),'assets',len(assets))

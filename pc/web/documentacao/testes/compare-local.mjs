import fs from 'node:fs';import path from 'node:path';import{fileURLToPath}from'node:url';import{spawnSync}from'node:child_process';import assert from'node:assert/strict';
const root=fileURLToPath(new URL('../../',import.meta.url)),original=process.env.TJ_ORIGINAL;
if(!original)throw Error('Defina TJ_ORIGINAL para a pasta TubeJumpers_Expanded original, somente leitura.');
const oracle=path.join(root,'documentacao/testes/gameplay-oracle.mjs');
const normalize=data=>JSON.parse(JSON.stringify(data,(key,value)=>key==='connectionType'?undefined:typeof value==='string'?value.replace(/[\da-f]{8}-[\da-f]{4}-[\da-f]{4}-[\da-f]{4}-[\da-f]{12}/gi,'<local-round-or-profile>'):value));
const run=(directory,request)=>{const r=spawnSync(process.execPath,[oracle],{env:{...process.env,TJ_REFERENCE:directory},input:JSON.stringify(request),encoding:'utf8',maxBuffer:192*1024*1024});if(r.status!==0)throw Error(r.stderr);return normalize(JSON.parse(r.stdout));};
const results=[];for(const c of JSON.parse(fs.readFileSync(path.join(root,'documentacao/testes/physics-cases.json')))){const a=run(original,c),b=run(root,c);assert.deepEqual(b,a,c.id);results.push({case:c.id,status:'EXACT',frames:a.traces.length});console.log(c.id,'EXACT');}
console.log(JSON.stringify({status:'PASS',cases:results,method:'exact numerical comparison; removed diagnostic connectionType ignored; random UUIDs normalized'}));

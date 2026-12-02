#!/usr/bin/env python3
import json,subprocess,sys,pathlib,datetime,gzip,math
root=pathlib.Path(__file__).resolve().parents[2];build=pathlib.Path(sys.argv[1] if len(sys.argv)>1 else root/'build').resolve();directory=root/'tests/fixtures/traces';directory.mkdir(exist_ok=True)
cases=[]
for mode in ['classic','oneBoat','fast']:
 for seed in [1,12345,4294967295]:cases.append({'id':f'{mode}-{seed}-four','mode':mode,'seed':seed,'count':4,'ai':[1,2,3],'frames':1000,'sampleEvery':1})
 for count in [1,2,3]:cases.append({'id':f'{mode}-count-{count}','mode':mode,'seed':42,'count':count,'frames':700,'dt':1/60})
 cases.append({'id':f'{mode}-pause-hazards','mode':mode,'seed':2026,'count':4,'ai':[1,2,3],'frames':1200,'operations':[{'frame':50,'type':'pause'},{'frame':75,'type':'resume'},*[{'frame':100+j*20,'type':'spawnObject','index':j}for j in range(5)]]})
cases.extend([{'id':'fast-respawn','protectOthers':True,'mode':'fast','seed':243,'count':4,'ai':[1,2,3],'aiDifficulty':'hard','frames':2200,'operations':[{'frame':50,'type':'die','player':0}]},{'id':'high-speed','mode':'classic','seed':9,'count':2,'frames':400,'operations':[{'frame':25,'type':'velocity','player':1,'value':{'x':120,'y':20}}]},{'id':'multiple-fixed-steps','mode':'oneBoat','seed':10,'count':4,'frames':500,'dt':.1}])
(root/'tests/fixtures/physics_cases.json').write_text(json.dumps(cases,indent=2));reports=[]
for req in cases:
 text=json.dumps(req);outputs=[];failures=[]
 for command in [['node',str(root/'tests/reference/oracle.mjs')],[str(build/'tj_probe'),str(root)]]:
  p=subprocess.run(command,input=text,text=True,capture_output=True)
  if p.returncode:
   failures.append({'command':command[0],'exit':p.returncode,'stderr':p.stderr});break
  outputs.append(json.loads(p.stdout))
 if failures:
  reports.append({'id':req['id'],'status':'RUNTIME_FAILURE','failures':failures});print(req['id'],'RUNTIME_FAILURE',flush=True);continue
 for kind,data in zip(['original','native'],outputs):
  with gzip.open(directory/(req['id']+'-'+kind+'.json.gz'),'wt',encoding='utf8')as f:json.dump(data,f,separators=(',',':'))
 original,native=outputs;maxima={k:0. for k in ['position','velocity','angle','angularVelocity','normalImpulse','tangentImpulse','distance','camera']};first=None;structure=[];state=[];contact=[]
 for frame,(a,b)in enumerate(zip(original['traces'],native['traces'])):
  for key in ['state','rng','rotation','entities','waves']:
   if a[key]!=b[key]:
    if len(state)<8:state.append({'frame':frame,'field':key,'original':a[key],'native':b[key]})
  maxima['distance']=max(maxima['distance'],abs(a['distance']-b['distance']))
  maxima['camera']=max(maxima['camera'],*(abs(a['camera'][k]-b['camera'][k])for k in ['x','y','size']))
  if len(a['bodies'])!=len(b['bodies']):
   if len(structure)<8:structure.append({'frame':frame,'original':len(a['bodies']),'native':len(b['bodies'])})
  identity=lambda x:(x['kind'],x['node'],x['player'],x['object'])
  nativeBodies={identity(x):x for x in b['bodies']}
  for x in a['bodies']:
   y=nativeBodies.get(identity(x))
   if y is None:continue
   for key,fields in [('position',['x','y']),('velocity',['vx','vy']),('angle',['angle']),('angularVelocity',['av'])]:
    error=max(abs(x[k]-y[k])for k in fields);maxima[key]=max(maxima[key],error)
    if error>1e-9 and first is None:first={'frame':frame,'node':x['node'],'kind':x['kind'],'metric':key,'error':error}
   if x['contacts']!=y['contacts']and len(contact)<8:contact.append({'frame':frame,'node':x['node'],'original':x['contacts'],'native':y['contacts']})
  # Aggregate impulses per step; solver contact ordering can differ.
  for key,field in [('normalImpulse','normal'),('tangentImpulse','tangent')]:maxima[key]=max(maxima[key],abs(sum(v[field]for v in a['impulses'])-sum(v[field]for v in b['impulses'])))
 finalA,finalB=original['traces'][-1],native['traces'][-1]
 sameOutcome=finalA['state']==finalB['state'] and finalA.get('result')==finalB.get('result')
 # Release parity is intentionally exact here: numeric deviations are reported rather than hidden by a generous threshold.
 exact=not any(maxima.values())and not structure and not state and not contact
 respawnA=sum(e['type']=='fast_respawn'for e in original['events']);respawnB=sum(e['type']=='fast_respawn'for e in native['events'])
 report={'id':req['id'],'frames':req['frames'],'max_errors':maxima,'first_numeric_divergence_above_1e-9':first,'state_or_rng_differences':state,'body_count_differences':structure,'contact_differences':contact,'same_final_result':sameOutcome,'original_respawns_in_bounded_log':respawnA,'native_respawns_in_bounded_log':respawnB,'max_original_respawns':max((p['respawns']for a in original['traces']for p in a['players']),default=0),'max_native_respawns':max((p['respawns']for a in native['traces']for p in a['players']),default=0),'status':'EXACT'if exact else'DEVIATES'};reports.append(report);print(req['id'],report['status'],'maxPos',maxima['position'],'finalSame',sameOutcome,flush=True)
result={'timestamp':datetime.datetime.now(datetime.timezone.utc).isoformat(),'cases':reports,'numeric_tolerance':'Exact classification only. First divergence diagnostic cutoff 1e-9 is not a release tolerance. Original repeated-run variability characterized separately.','commands':['node tests/reference/oracle.mjs','build/tj_probe <request.json>']};(root/'docs').mkdir(exist_ok=True);(root/'docs/PHYSICS_RESULTS.json').write_text(json.dumps(result,indent=2));print('Recorded',len(reports),'cases')

sys.exit(0 if all(r['status']=='EXACT' for r in reports) else 2)

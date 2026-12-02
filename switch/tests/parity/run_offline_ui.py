#!/usr/bin/env python3
import pathlib,tempfile,subprocess,json,os,sys
from PIL import Image
root=pathlib.Path(__file__).resolve().parents[2];build=pathlib.Path(sys.argv[1]);out=root/'reports/evidence';out.mkdir(parents=True,exist_ok=True);checks={};cmds=[]
def e(f,t,**kw):return dict(frame=f,type=t,**kw)
def click(f,id):return e(f,'clickId',id=id)
def btn(f,b,device=0,down=True):return e(f,'controllerButton',button=b,device=device,down=down)
with tempfile.TemporaryDirectory(prefix='tj-offline-ui-')as tmp:
 tmp=pathlib.Path(tmp)
 def run(name,screen,events,frames,saves,width=1280,height=720):
  p=tmp/(name+'.json');p.write_text(json.dumps(events));r=out/(name+'-report.json');bmp=tmp/(name+'.bmp')
  command=[str(build/'tubejumpers'),'--data',str(root),'--saves',str(saves),'--seed','1','--screen',screen,'--frames',str(frames),'--events',str(p),'--report',str(r),'--screenshot',str(bmp),'--width',str(width),'--height',str(height)];cmds.append(command)
  result=subprocess.run(command,check=True,env={**os.environ,'SDL_VIDEODRIVER':'dummy','SDL_AUDIODRIVER':'dummy'},capture_output=True,text=True);j=json.loads(r.read_text());Image.open(bmp).save(out/(name+'.png'));checks[name+'_no_error']=not j['error'];return {f['frame']:f for f in j['observations']},j
 saves=tmp/'prefs'
 events=[e(0,'controllerAdd'),click(1,'settings-language'),click(1,'settings-language')]+[click(2,'volume-minus-master')for _ in range(27)]+[click(3,'volume-minus-effects')for _ in range(59)]+[click(4,'volume-minus-music')for _ in range(74)]+[click(5,'save-settings')]
 f,j=run('prefs-save','settings',events,8,saves);checks['preferences_apply']=all(f[5]['settings'][k]==v for k,v in {'language':'es','master':73,'effects':41,'music':26}.items())
 f,j=run('prefs-reopen','settings',[],3,saves);checks['preferences_survive_new_process']=all(f[0]['settings'][k]==v for k,v in {'language':'es','master':73,'effects':41,'music':26}.items())
 events=[e(0,'controllerAdd'),e(0,'controllerAdd',device=1),click(1,'controllers'),click(2,'pad-action-0'),btn(3,'x'),btn(4,'x',down=False),click(5,'pad-close'),click(6,'save-settings')]
 f,j=run('remap-save','settings',events,9,saves);checks['remap_saved']=f[6]['padConfig']['actions'][0]=='x'
 f,j=run('remap-reopen','setup',[e(0,'controllerAdd'),e(0,'controllerAdd',device=1),click(1,'start'),btn(2,'a'),btn(3,'a',down=False),btn(4,'x'),btn(5,'x',down=False),btn(6,'a',1),btn(7,'a',1,False),btn(8,'x'),btn(9,'start'),btn(10,'start',down=False),btn(11,'start')],14,saves)
 checks['remap_reopen_isolation']=not f[2]['ready'][0]and f[4]['ready']==[True,False]and f[6]['state']=='playing'and f[8]['held']==[True,False,False,False]
 checks['plus_pause_resume']=f[9]['state']=='paused'and f[11]['state']=='playing'
 for mode in ['classic','oneBoat','fast']:
  script=[e(0,'controllerAdd',device=i)for i in range(4)]+[click(1,'play'),click(2,'mode-'+mode),click(3,'count-4'),click(4,'start')]
  for i in range(4):script.extend([btn(5+i*2,'a',i),btn(6+i*2,'a',i,False)])
  script.extend([btn(14,'a',0),btn(14,'a',1),btn(15,'a',0,False),btn(16,'a',1,False),btn(17,'start'),btn(18,'start',down=False),btn(19,'start')])
  f,j=run('mode-'+mode,'title',script,30,tmp/mode);checks[mode+'_four_ready']=f[11]['state']=='playing';checks[mode+'_independent_hold']=f[14]['held']==[True,True,False,False]and f[15]['held']==[False,True,False,False];checks[mode+'_pause']=f[17]['state']=='paused'and f[19]['state']=='playing'
  ids=f[1]['buttonIds'];checks[mode+'_only_local_modes']='online'not in ids and all('mode-'+m in ids for m in ['classic','oneBoat','fast'])
 f,j=run('a-confirm-b-back','title',[e(0,'controllerAdd'),btn(1,'b'),btn(2,'b',down=False),btn(3,'a'),btn(4,'a',down=False),btn(5,'b')],8,tmp/'ab');checks['a_confirms_b_cancels']=f[1]['state']=='title'and f[3]['state']=='modes'and f[5]['state']=='title'
 f,j=run('focus-row','settings',[e(0,'controllerAdd'),click(1,'controllers')]+[btn(2+2*i,'dpdown',down=True)if i%2==0 else btn(2+2*i,'dpdown',down=False)for i in []],4,tmp/'focus')
 # Reach restore defaults by keyboard Tab using current order (device/action x4).
 events=[e(0,'controllerAdd'),click(1,'controllers')]
 for i in range(8):events.extend([e(2+i*2,'keyDown',key='Tab'),e(3+i*2,'keyUp',key='Tab')])
 events.extend([btn(19,'dpright'),btn(20,'dpright',down=False)])
 f,j=run('focus-horizontal','settings',events,23,tmp/'focus2');checks['defaults_right_goes_back']=f[17]['focus']=='pad-defaults'and f[19]['focus']=='pad-close'
 for locale in ['pt-BR','en','es']:
  for width,height in [(1280,720),(1920,1080)]:
   save=tmp/('locale-'+locale+str(width));save.mkdir();(save/'tubejumpers.expanded.language.json').write_text(json.dumps(locale))
   for screen in ['modes','settings','achievements','fontCoverage']:
    f,j=run(f'{screen}-{locale}-{width}',screen,[e(0,'controllerAdd')],3,save,width,height)
    checks[f'{screen}-{locale}-{width}_offline_ids']=all(not any(t in id for t in ['online','room','lobby','connection','pad-swap'])for id in f[0]['buttonIds'])
 # Infinite wheel protection unchanged.
 f,j=run('achievements-bounds','achievements',[e(1,'wheel',y=-100000),e(2,'wheel',y=-100000),e(3,'wheel',y=100000)],5,tmp/'ach');checks['scroll_bounds']=f[1]['scroll']==f[1]['scrollLimit']and f[2]['scroll']==f[1]['scroll']and f[3]['scroll']==0
r={'platform':'Linux host offline Nintendo presentation / SDL virtual events; NOT Switch hardware','checks':checks,'status':'PASS'if all(checks.values())else'FAIL','commands':cmds};(root/'reports/UI_RESULTS.json').write_text(json.dumps(r,indent=2));print(json.dumps({'status':r['status'],'checks':len(checks),'failed':[k for k,v in checks.items()if not v]},indent=2));sys.exit(not all(checks.values()))

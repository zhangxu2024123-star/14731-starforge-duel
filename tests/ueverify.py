"""Compile both projects and verify actual UE game runs. Usage: python tests/ueverify.py all"""
from pathlib import Path
import subprocess as sp,os,sys,re,json,hashlib,shutil,time,argparse
from PIL import Image, ImageStat
here=Path(__file__).resolve().parent
root=here.parent
ue=Path(os.environ.get('UE_ROOT',r'G:\Epic Games\UE_5.9'))/'Engine'
build=ue/'Build/BatchFiles/Build.bat'
editor=ue/'Binaries/Win64/UnrealEditor.exe'
def sha(path):
 return hashlib.sha256(path.read_bytes()).hexdigest()
def safe(s):
 s=s.replace('\r\n','\n').replace('\r','')
 for v in [str(root),root.as_posix()]:
  s=re.sub(re.escape(v),'.',s,flags=re.I)
 s=re.sub(r'(?i)[a-z]:[\\/]+Users[\\/]+[^\\/\s"]+','%USERPROFILE%',s)
 for v in ('USERNAME','COMPUTERNAME'):
  name=os.environ.get(v)
  if name:s=re.sub(r'(?i)\b'+re.escape(name)+r'\b','%'+v+'%',s)
 s=re.sub(r'(?im)^.*(?:token[=:]|authorization[=:]|password[=:]|loginid|accountid|EpicAccount|cookie:|sessionid|machineid|@.+\.com|UserName:|Computer(Name)?:|Hostname:|IPv4:|[a-zA-Z0-9_-]+\.local:|UserId|DeviceId|AdapterLuid|Login ID|MacAddress|EpicId|Net Driver|CrashGUID|instanceid|SessionGuid|Desktop-|\b[\w.-]+@[\w.-]+\.[a-z]{2,}\b).*$','[redacted]',s)
 s=re.sub(r'\b[0-9a-fA-F]{8}-(?:[0-9a-fA-F]{4}-){3}[0-9a-fA-F]{12}\b','[guid]',s)
 return s
def proj(k):
 return next((root/k).glob('*.uproject'))
def utf8(x):
 try:x.decode('utf8');return True
 except UnicodeDecodeError:return False
def run(args,label,timeout=1200):
 command=sp.list2cmdline(list(map(str,args)))
 print('RUN',safe(command),flush=True)
 start=time.monotonic()
 cp=sp.run(args,cwd=root,timeout=timeout,stdout=sp.PIPE,stderr=sp.STDOUT)
 try: data=cp.stdout.decode('utf8')
 except UnicodeDecodeError:data=''.join(x.decode('utf8') if utf8(x) else x.decode('gb18030','replace') for x in cp.stdout.splitlines(True))
 (here/(label+'.log')).write_text(safe(command+'\n'+data+f'\nexit_code={cp.returncode}\n'),encoding='utf8')
 print(label,'exit',cp.returncode,'time',round(time.monotonic()-start,2),flush=True)
 if cp.returncode:raise RuntimeError(safe(data[-2500:]))
 return data
def compile_game(k):
 p=proj(k)
 target=next(p.parent.glob('Source/*Editor.Target.cs')).name.split('.')[0]
 run([str(build),target,'Win64','Development','-Project='+str(p),'-WaitMutex','-NoHotReloadFromIDE','-NoUBTMakefiles'],'build-'+k)
 mod=json.loads(p.read_text(encoding='utf-8-sig'))['Modules'][0]['Name']
 dll=p.parent/'Binaries/Win64'/('UnrealEditor-'+mod+'.dll')
 assert dll.is_file(),dll
 print('built',dll.name,sha(dll),flush=True)
 return dll
def launch(k,route=''):
 p=proj(k)
 args=[str(editor),str(p),'-game','-windowed','-ResX=1280','-ResY=720','-ForceRes','-NoSplash','-NoLiveCoding','-NoSound','-NoSteam','-dx11','-ModelContextProtocolPort='+str(14731+(1 if k=='starter' else 0))]
 if not route:
  return sp.run(args,cwd=root).returncode
 args+=['-AutoRoute='+route,'-unattended','-NoPause','-noscreenmessages','-stdout','-FullStdOutLogOutput','-NoCrashDialog']
 data=run(args,route)
 records=[l[l.index('PROOF '):] for l in data.splitlines() if 'PROOF ' in l]
 if not records:
  paths=list((p.parent/'Saved/Logs').glob('*.log'))
  data=max(paths,key=lambda f:f.stat().st_mtime).read_text(encoding='utf-8-sig',errors='replace')
  records=[l[l.index('PROOF '):] for l in data.splitlines() if 'PROOF ' in l]
 for line in records: print(safe(line),flush=True)
 (here/(route+'-proof.log')).write_text(safe('\n'.join(records)+'\n'),encoding='utf8')
 assert any('PROOF COMPLETE '+route in l for l in records)
 assert not any('PROOF FAIL' in l for l in records)
 return [l for l in records if 'PROOF PASS' in l]
def smoke():
 folder=root/'reference/Saved/Proof'
 if folder.exists():folder.rename(folder.with_name('Proof-backup-'+str(time.time_ns())))
 folder.mkdir(parents=True,exist_ok=True)
 tests={}
 shots={}
 dest=root/'renders'
 dest.mkdir(exist_ok=True)
 for path in ['win','lose']:
  before={f:sha(f) for f in folder.glob('*.png')}
  tests[path]=launch('reference',path)
  for f in sorted(folder.glob('*.png')):
   digest=sha(f)
   if before.get(f)==digest:continue
   with Image.open(f) as im:
    im.load()
    assert im.width>=1280 and im.height>=720 and max(ImageStat.Stat(im.convert('RGB')).stddev)>9, f
    info=dict(width=im.width,height=im.height,bytes=f.stat().st_size,sha256=digest,route=path)
   out=dest/f.name
   if digest in [i['sha256'] for i in shots.values()]:continue
   shutil.copyfile(f,out);shots[out.name]=info
  assert tests[path] and any(i['route']==path for i in shots.values())
 n=sum(map(len,tests.values()))
 assert n>=8 and len(shots)>=7
 sky=proj('reference').stem=='SkyCairns'
 expected=['title','spires','patrol','chart','current','echo','dash','chain','won','fall','lost'] if sky else ['title','select','approach','deflect','chain','nova','forge','round2','overdrive','victory','punished','retaliate','enemy_nova','defeat']
 for tag in expected:assert any(f.endswith('_'+tag+'.png') for f in shots),tag
 for route in tests:
  assert any(('restart' if sky else 'rematch') in line for line in tests[route])
  assert len(tests[route])>=8
  assert not re.search(r'(?i): (Error|Fatal):|Assertion failed:|Ensure condition failed:',(here/(route+'.log')).read_text(encoding='utf8'))
 result=dict(automated=True,checks=tests,frames=shots,passed=n,total=n)
 (here/'smoke.json').write_text(json.dumps(result,indent=2,ensure_ascii=False),encoding='utf8')
 print(json.dumps(dict(passed=n,total=n,images=len(shots))))
if __name__=='__main__':
 parser=argparse.ArgumentParser(description=__doc__)
 parser.add_argument('action',choices=['starter','reference','play','lab','smoke','all'])
 action=parser.parse_args().action
 if action in ('all','starter'):compile_game('starter')
 if action in ('all','reference'):compile_game('reference')
 if action in ('play','lab'):sys.exit(launch('reference' if action=='play' else 'starter'))
 if action in ('smoke','all'):smoke()

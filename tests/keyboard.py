"""Extra Windows keyboard test for the UE game process spawned by this script."""
import ctypes as c
from ctypes import wintypes as w
from pathlib import Path
import subprocess as sp,time,sys,os,shutil,json
from PIL import Image,ImageStat
from ueverify import root,here,proj,editor,safe,sha
u=c.windll.user32
callback=c.WINFUNCTYPE(w.BOOL,w.HWND,w.LPARAM)
def windows(pid):
 result=[]
 @callback
 def collect(hwnd,param):
  n=w.DWORD()
  u.GetWindowThreadProcessId(hwnd,c.byref(n))
  if n.value==pid and u.IsWindowVisible(hwnd):
   box=w.RECT()
   u.GetClientRect(hwnd,c.byref(box))
   if box.right==1280 and box.bottom==720:result.append(hwnd)
  return True
 u.EnumWindows(collect,0)
 return result
def test(kind):
 project=proj(kind)
 sky=project.stem in ['SkyCairns','CairnLab']
 out=here/'keyboard'
 out.mkdir(exist_ok=True)
 folder=project.parent/'Saved/Screenshots'
 args=[str(editor),str(project),'-game','-windowed','-ResX=1280','-ResY=720','-ForceRes','-NoSplash','-NoLiveCoding','-NoSound','-NoSteam','-dx11','-ModelContextProtocolPort='+str(14731+(1 if kind=='starter' else 0)),'-noscreenmessages','-NoCrashDialog','-NoPause','-unattended','-stdout','-FullStdOutLogOutput']
 events=[]
 def log(s):
  print(s,flush=True)
  events.append(s)
 log(safe(sp.list2cmdline(args)))
 with __import__('tempfile').TemporaryFile() as handle:
  process=sp.Popen(args,cwd=root,stdout=handle,stderr=sp.STDOUT)
  try:
   for _ in range(600):
    assert process.poll()==None
    matches=windows(process.pid)
    if matches and (project.parent/'Saved/Logs'/(project.stem+'.log')).exists():
     data=(project.parent/'Saved/Logs'/(project.stem+'.log')).read_text(encoding='utf-8-sig',errors='ignore')
     if 'Engine is initialized.' in data:break
    time.sleep(.5)
   else:raise RuntimeError('no game window')
   hwnd=matches[0]
   def send(key,down):
    assert hwnd in windows(process.pid)
    vk={'F9':120,'ENTER':13,'SPACE':32}.get(key,ord(key[0]))
    code=(u.MapVirtualKeyW(vk,0)<<16)+1
    assert u.PostMessageW(hwnd,256 if down else 257,vk,code if down else code|0xC0000000)
    log(key+(' down' if down else ' up'))
   def tap(key,delay=.1):
    send(key,True);time.sleep(delay);send(key,False);time.sleep(.16)
   def snap(label):
    before={f:f.stat().st_mtime_ns for f in folder.rglob('*.png')}
    tap('F9')
    for _ in range(60):
     for f in folder.rglob('*.png'):
      if before.get(f)==f.stat().st_mtime_ns:continue
      try:
       with Image.open(f) as pic:
        pic.load()
        assert pic.size==(1280,720) and max(ImageStat.Stat(pic.convert('RGB')).stddev)>10
      except OSError:continue
      dest=out/(kind+'-'+label+'.png')
      shutil.copyfile(f,dest)
      log(dest.name+' '+sha(dest))
      return dest
     time.sleep(.1)
    raise RuntimeError('no F9 image '+label)
   time.sleep(3)
   a=snap('initial')
   if kind=='starter':tap('D',.55)
   elif sky:
    tap('ENTER');send('D',True);time.sleep(.28);send('SPACE',True);time.sleep(.25)
    send('SPACE',False);send('D',False);tap('P')
   else:
    tap('T');tap('D');tap('ENTER');tap('D',1.38);tap('J');tap('P')
   b=snap('input')
   assert sha(a)!=sha(b)
  finally:
   for hwnd in windows(process.pid):u.PostMessageW(hwnd,16,0,0)
   try:process.wait(35)
   except sp.TimeoutExpired:process.terminate();process.wait()
   log('exit_code='+str(process.returncode))
   (out/(kind+'.log')).write_text('\n'.join(events)+'\n',encoding='utf8')
   handle.seek(0)
   data=handle.read().decode('utf8','replace')
   (out/(kind+'-engine.log')).write_text(safe(data),encoding='utf8')
  assert process.returncode==0
if __name__=='__main__':
 for arg in sys.argv[1:] or ['starter','reference']:
  assert arg in ['starter','reference']
  test(arg)

"""Original production artwork for Starforge Duel. Pillow + NumPy, no font files."""
from PIL import Image,ImageDraw,ImageFilter
from pathlib import Path
import math,random
import numpy as np
from math import cos,sin,pi
out=Path(__file__).resolve().parents[1]/'reference/Content/Forge'
out.mkdir(exist_ok=True,parents=True)
random.seed(409)
R=random.randint
S=2
def init(w,h):
 global im,d
 im=Image.new('RGBA',(w*S,h*S))
 d=ImageDraw.Draw(im)
def points(x):return [round(z*S) for z in x]
def p(c,*q):d.polygon(points(q),'#'+c)
def l(c,w,*q):d.line(points(q),'#'+c,width=max(1,int(w*S)),joint='curve')
def rect(c,x,y,w,h):d.rectangle(points((x,y,x+w,y+h)),'#'+c)
def oval(c,x,y,w,h=None,b=0):
 if h is None:h=w
 a=points((x-w,y-h,x+w,y+h))
 if b:d.ellipse(a,outline='#'+c,width=max(1,int(b*S)))
 else:d.ellipse(a,'#'+c)
def finish():return im.resize((im.width//S,im.height//S),Image.Resampling.LANCZOS)
def save(name):finish().save(out/(name+'.png'))
def gradient(stops):
 a=np.arange(im.height)/S
 rgb=np.array([[int(c[i:i+2],16) for i in (0,2,4)] for _,c in stops])
 line=np.stack([np.interp(a,[y for y,_ in stops],k) for k in rgb.T],-1)
 im.paste(Image.fromarray(line.astype('uint8')[:,None,:]).resize(im.size))
def glow(x,y,w,h,c):
 yy,xx=np.ogrid[-1:1:complex(2*h*S),-1:1:complex(2*w*S)]
 arr=np.maximum(0,1-np.sqrt(xx**2+yy**2))**2
 box=(int((x-w)*S),int((y-h)*S))
 layer=Image.fromarray(np.minimum(255,np.float32(im.crop((*box,box[0]+2*w*S,box[1]+2*h*S)).convert('RGB'))+arr[:,:,None]*c).astype('uint8'))
 im.paste(layer,box)
def radial(a,r):return 640+cos(a)*r,302+sin(a)*r
def sky():
 init(1280,720)
 gradient([(0,'060b21'),(175,'282755'),(320,'92527a'),(470,'ff9368'),(600,'ffb644')])
 for _ in range(850):
  x,y=R(0,1280),R(0,405)
  oval(random.choice(['9989b3','675583','fff1c8']),x,y,random.random()*1.2)
 for i in range(42):
  x=R(0,1280);y=R(55,430)
  l('685175',.5,x,y,x-200,y+51)
 for layer in range(3):
  x=-20
  while x<1290:
   w=R(12,48);y=R(182,300)+layer*54+int(90*(1-abs(x-640)/640))
   c=['59416a','422f55','291f41'][layer]
   rect(c,x,y,w,490-y)
   rect(c,x+3,y-15,w*.5,20);rect(c,x+7,y-49,1,45)
   for k in range(R(3,15)):rect(random.choice(['f5815a','84516b']),x+R(2,w-3),R(y,465),1,R(1,7))
   x+=w-1
 for radius,b,col in [(305,2,'986177'),(299,1,'bc7881'),(277,16,'322443'),(273,1,'f69e76'),(266,3,'371d35'),(240,2,'f79877'),(232,1,'f79877')]:
  oval(col,640,302,radius,b=b)
 for i in range(144):
  a=i*pi/72
  l('ffb077' if i%6==0 else '97627b',3,*radial(a,279),*radial(a,295 if i%6==0 else 284))
  if i%12==0:
   p('201931',*radial(a-.063,278),*radial(a,340),*radial(a+.063,278),*radial(a,218))
   l('e7977b',2,*radial(a,227),*radial(a,303))
 glow(640,302,350,315,[200,65,17])
 for i in range(900):
  a=random.random()*pi*2;r=R(115,225)
  l(random.choice(['fd994f','f27047','fff1a0']),random.random()*2,*radial(a,r),*radial(a+.03,r+R(1,9)))
 for r,c in [(163,'ff9b46'),(156,'fff9b4'),(152,'ffb850'),(148,'fff6ba'),(143,'ff7c2f'),(139,'3b1e33')]:oval(c,640,302,r)
 oval('151329',640,296,132)
 glow(640,354,190,130,[106,30,9])
 for r in (96,105,129):oval('9d5451',640,302,r,b=1)
 for n in range(8):
  a=n*pi/4
  p('f69b55',*radial(a-.28,19),*radial(a,116 if n%2==0 else 62),*radial(a+.28,19),640,302)
  p('fff0aa',640,302,*radial(a,116 if n%2==0 else 62),*radial(a+.28,19))
 oval('ffffc4',640,302,13)
 glow(640,302,102,99,[135,66,10])
 for side in (-1,1):
  def X(x):return 640+side*(640-x)
  for x in (0,128,240):
   for y in range(-2,405,16):
    oval('18162b',X(x),y,6,11,3)
  for x,h in [(230,294),(145,199),(38,115)]:
   p('22182e',X(x-72),550,X(x-40),h,X(x+38),h,X(x+66),550)
   p('30223d',X(x-38),h,X(x-4),h-100,X(x+16),h,X(x-13),465)
   l('fe9960',2,X(x+36),h,X(x+54),480)
   for j in range(3):
    u=x-24+j*20
    p('ff7742',X(u),h+14,X(u+6),h+4,X(u+10),h+22,X(u+12),487,X(u-4),487)
    l('ffdf72',4,X(u+6),h+24,X(u+4),480)
   glow(X(x),h+56,97,120,[104,35,12])
   for a in [h,h+66,h+81,h+150]:
    p('171529',X(x-60),a,X(x+55),a,X(x+52),a+14,X(x-62),a+14)
    l('944a45',2,X(x-60),a,X(x+55),a)
  for u in (0,105):
   p('100f21',X(u-11),0,X(u+73),0,X(u-50),317,X(u-110),316)
   l('ba664d',3,X(u+74),0,X(u-48),317)
 for i in range(3):
  for x in range(-10,1280,145):
   oval('201932',x,555+i*20,104,130-i*15,15)
 l('ff9860',2,0,427,1280,427)
 rect('24172c',0,430,1280,20)
 for i in range(80):
  x=R(0,1280);y=R(445,493)
  p('481f39',x,y,x+70,y-8,x+114,y+4,x+180,y+5,x+81,y+17)
 glow(640,508,670,122,[247,76,5])
 for i in range(640):
  x=R(0,1280);y=R(454,500)
  l(random.choice(['ffce62','ff7b36','fd4a23']),1,x,y,x+R(2,15),y+R(-2,0))
 save('Orrery')
def deck():
 init(1280,720)
 rect('13122a',0,492,1280,240)
 for i in range(-11,11):
  for y,z in [(495,520),(521,560),(562,626),(628,715)]:
   def xx(k,y):return 640+(i+k)*(y-330)*.46
   a,b,c,e=xx(0,y),xx(1,y),xx(1,z),xx(0,z)
   p(random.choice(['262039','322235','3e273c','2d263f']),a,y,b-2,y,c-3,z,e,z)
   l('906052',1,e,z,a,y,b-3,y)
   l('120e21',2,a,y+1,e,z-2,c-3,z-2)
   l('684358',1,e+7,z-5,a+6,y+5,b-8,y+5)
   for x in (e+10,c-13):oval('0d1022',x,z-6,2,1)
 for w,h,c,r in [(426,56,'ad6050',2),(405,52,'603343',6),(398,51,'ffb566',1),(335,43,'ab635a',1),(214,27,'825059',2)]:
  oval(c,640,558,w,h,r)
 for i in range(80):
  a=pi*i/40
  l('ed9856',2,640+cos(a)*364,558+sin(a)*47,640+cos(a)*380,558+sin(a)*49)
 rect('fa9346',0,492,1280,3)
 for y in (629,637):
  l('ff7939',2,0,y,1280,y)
 for i in range(20):
  x=i*92-87
  p('100e20',x,655,x+89,655,x+99,718,x-15,718)
  l('523345',3,x,660,x+80,660)
  for j in range(6):l('dc5834',4,x+j*11,669,x+j*11-7,690)
 save('Bridge')
if __name__=='__main__':
 sky();deck()

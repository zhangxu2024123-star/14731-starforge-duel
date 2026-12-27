"""Original articulated character sheets. Rows: sentinel, duelist."""
from art import *
import art
from PIL import Image
def pose(style,state):
 init(512,320)
 dark='130f25'; iron='313055'; mid='6a6992'; white='ffeda9'
 gold='e48348'; pale='f7ba68'; glow='ff7038'; deep='922f34'; core='ef3420'
 if style:
  iron,mid,gold,pale,glow,deep,core='182b50','3869a2','6fafc7','c9faff','5ee8e7','245a83','3285bf'
 atk=state in (3,4,5,6)
 bent=[0,4,21,8,21,6,16,-1,37,16,24,15][state]
 shift=[0,11,-3,18,27,34,36,-25,11,-33,-21,8][state]
 x=184+shift;y=124+bent-(12 if style else 0)
 def poly(c,*q):p(c,*[k+(x if j%2==0 else y) for j,k in enumerate(q)])
 def line(c,t,*q):l(c,t,*[k+(x if j%2==0 else y) for j,k in enumerate(q)])
 def lens(X,Y,r):
  oval(dark,X,Y,r+3);oval(gold,X,Y,r);oval(iron,X,Y,r*.77)
  oval(glow,X,Y,r*.52);oval(white,X+2,Y-2,r*.24)
 def bar(a,b,w,col):
  X,Y=a;U,V=b;z=math.hypot(U-X,V-Y) or 1;dx=(V-Y)*w/z;dy=(X-U)*w/z
  p(dark,X-dx,Y-dy,X+dx,Y+dy,U+dx*.8,V+dy*.8,U-dx*.8,V-dy*.8)
  p(col,X-dx*.88,Y-dy*.88,X+dx*.88,Y+dy*.88,U+dx*.64,V+dy*.64,U-dx*.64,V-dy*.64)
  l(mid,4,X+dx*.64,Y+dy*.64,U+dx*.47,V+dy*.47)
 # Trailing fabric, legs and sabatons
 poly(dark,-21,-53,-59,-28,-97,-25,-160,-54,-121,2,-81,17,-138,38,-88,51,-23,31,3,-24)
 poly(deep,-21,-48,-60,-21,-96,-21,-151,-46,-115,-1,-77,15,-104,7,-124,36,-65,34,-22,21)
 poly(core,-24,-45,-80,-12,-120,-21,-148,-44,-99,-19,-68,-23)
 line(gold,3,-27,-27,-80,-1,-112,-8)
 for sign_ in (-1,1):
  X=184+sign_*(54+14*atk-(25 if state==1 else 0))
  knee=(X+21 if sign_>0 else X+8,y+97)
  bar((x-8,y+42),knee,23 if style else 31,iron)
  bar(knee,(X,274),18 if style else 24,iron)
  p(dark,X-23,254,X+16,261,X+26,276,X+45,285,X+44,296,X-25,295)
  p(mid,X-17,262,X+10,268,X+17,281,X+39,287,X-17,285)
  l(gold,4,X-21,289,X+39,291)
  lens(*knee,12 if style else 17)
  l(pale,3,X+11,257,X+3,265,X-11,263)
 # Body
 bar((x+20,y-24),(x+56,y+23),20,iron)
 lens(x+58,y+26,19)
 poly(dark,-57,-40,11,-57,57,-29,33,35,51,71,10,66,-15,87,-65,73,-47,23)
 poly(iron,-46,-33,20,-44,51,-26,22,36,-25,57,-47,12)
 poly(mid,-40,-31,27,-43,49,-27,22,-8,-11,-12)
 poly(gold,-47,-28,26,-42,48,-28,30,-29,-12,-22)
 for i in range(4):
  h=i*12
  poly(iron,-34,h,8,h+6,32,h-3,25,h+11,7,h+18,-34,h+10)
  line(gold if i==3 else mid,3,-34,h+8,7,h+16,27,h+9)
 poly(deep,-29,47,18,53,-12,88,-24,63,-48,72)
 lens(x+23,y-17,16)
 # Helm
 poly(dark,-22,-90,8,-105,41,-97,56,-68,48,-30,21,-24,-24,-49)
 poly(mid,-18,-88,9,-99,36,-93,50,-75,21,-62,-16,-62)
 poly(iron,-12,-87,18,-97,33,-88,-8,-70)
 poly(gold,-22,-55,-23,-91,-51,-115,2,-98,14,-72,48,-79,61,-90,57,-67,21,-57)
 poly(pale,-47,-112,-1,-97,10,-79,-7,-88)
 poly(glow,7,-59,53,-66,45,-55,30,-52)
 poly(white,22,-59,51,-64,41,-59)
 poly(mid,7,-54,33,-40,49,-52,41,-28,18,-35)
 if style:poly(pale,-14,-70,-89,-94,-39,-96,-75,-106,12,-100)
 else:poly(pale,30,-87,51,-122,46,-84)
 # Distinct weapons
 u,v=[(63,36),(69,12),(42,-56),(134,-25),(162,21),(151,-52),(161,-19),(-49,43),(35,39),(-36,4),(-46,-29),(40,-46)][state]
 X=x+u;Y=y+v
 a=[-.91,-.91,-1.46,0,-.14,.32,0,-1.2,-.45,-1.6,-1.8,-1.52][state]
 def blade(c,*q):
  z=[]
  for j in range(0,len(q),2):
   t,b=q[j],q[j+1];z.extend([X+t*cos(a)-b*sin(a),Y+t*sin(a)+b*cos(a)])
  p(c,*z)
 span=116 if atk else 82
 blade(dark,-51,-8,span,-10,span,10,-51,8)
 blade(gold,-53,-3,span,-5,span,4,-53,4)
 if style:
  blade(dark,22,-15,span,-18,span+12,-5,span-14,12,23,16)
  blade(mid,24,-12,span,-14,span+8,-6,span-12,8,24,11)
  blade(glow,22,6,span-15,1,span+8,-6,span-12,9,22,12)
  blade(pale,15,-35,31,-23,35,24,12,32,23,7)
 else:
  blade(dark,span-50,-49,span+10,-36,span+15,36,span-54,49,span-42,20,span-44,-21)
  blade(gold,span-47,-43,span+8,-32,span+10,32,span-50,43,span-35,19,span-37,-22)
  blade(iron,span-39,-37,span+1,-27,span+3,27,span-40,35,span-29,19,span-29,-21)
  blade(glow,span-8,-25,span+5,-32,span+9,32,span-7,24)
  lens(X+(span-20)*cos(a),Y+(span-20)*sin(a),13)
 elbow=(X-58,Y+12)
 bar((x-28,y-21),elbow,20 if style else 26,iron);bar(elbow,(X,Y),20,mid)
 lens(*elbow,14);lens(X,Y,16)
 poly(dark,-75,-26,-58,-58,-16,-56,6,-29,-5,8,-53,19,-78,2)
 poly(mid,-72,-23,-55,-52,-18,-51,2,-27,-15,1,-54,11,-74,-2)
 poly(iron,-68,-15,-40,-32,-5,-26,-16,-2,-51,9)
 poly(gold,-74,-21,-56,-54,-17,-54,1,-31,-26,-41,-51,-40)
 lens(x-40,y-15,20 if style else 25)
 return finish()
if __name__=='__main__':
 for i in range(2):
  sheet=Image.new('RGBA',(2048,960))
  for j in range(12):sheet.paste(pose(i,j),(512*(j%4),320*(j//4)))
  sheet.save(out/('Lance.png' if i else 'Maul.png'))
 test=Image.open(out/'Orrery.png').convert('RGBA')
 test.alpha_composite(Image.open(out/'Bridge.png'))
 test.alpha_composite(pose(0,4),(298,260));test.alpha_composite(pose(1,2).transpose(Image.Transpose.FLIP_LEFT_RIGHT),(450,260))
 test.thumbnail((900,520))
 if '--preview' in __import__('sys').argv:test.save('check.png')

"""Original 2D demonstration. Coordinates in 720x1280 or 1280x720."""
from math import sin,cos,pi
import cairo,random
def draw(c,W,H,name,u,t):
 def color(s,a=1):
  c.set_source_rgba(*(int(s[i:i+2],16)/255 for i in (0,2,4)),a)
 def rect(s,x,y,w,h):
  color(s);c.rectangle(x,y,w,h);c.fill()
 def disc(s,x,y,r):
  color(s);c.arc(x,y,r,0,2*pi);c.fill()
 def line(s,width,*pts):
  color(s);c.set_line_width(width);c.move_to(*pts[0])
  for p in pts[1:]: c.line_to(*p)
  c.stroke()
 def poly(s,*pts):
  color(s);c.move_to(*pts[0])
  for p in pts[1:]:c.line_to(*p)
  c.close_path();c.fill()
 dark='0a1020';warm='ffbc60';ice='6feae1'
 sky=cairo.LinearGradient(0,0,0,H*.74)
 sky.add_color_stop_rgb(0,.035,.068,.144)
 day=name=='dawn'
 sky.add_color_stop_rgb(1,*( (.97,.48,.24) if day else (.18,.4,.49)))
 c.set_source(sky);c.paint()
 rng=random.Random(55)
 for i in range(122):
  disc('efeacb',rng.random()*W,rng.random()*H*.56,1+.53*sin(t*2+i))
 disc('ffdd94' if day else 'ffeccc',W*.71,H*(.43-u*.21 if day else .24),62)
 for k,s in enumerate(['384f65','25394c','122538']):
  poly(s,(-100,H),*[(x-70*u*(k+1),H*(.48+.07*k+.056*sin(x*.013+k*3)+.04*sin(x*.027))) for x in range(0,W+340,20)],(W+60,H))
 rect('102139',0,.68*H,W,H)
 for j in range(80):
  x=W*(.72+rng.uniform(-.15,.15))+15*sin(j+t);y=H*(.69+rng.random()*.28)
  rect('b68761' if day else '496579',x,y,6+25*rng.random(),1.6)
 if name=='signal':
  x=W*.46;y=H*.39
  rect(dark,x-20,y,40,H);rect('52637a',x-13,y,8,H)
  rect(dark,x-104,y-160,208,342)
  for i,col in enumerate(['ff5942',ice]):
   on=(u>.68)==bool(i)
   disc('293748',x,y-76+i*165,82);disc(col if on else '16182b',x,y-76+i*165,64)
   if on:disc('ffebcb',x-22,y-98+i*165,13)
  return
 if name not in ('bridge','train','dawn'):raise ValueError('Draw this scene in scenes.py first: '+name)
 y=H*.62
 for x in range(-50,W+200,181):
  rect(dark,x,y,29,H);line('233045',12,(x,y+103),(x+181,y),(x+181,y+103),(x,y))
 rect(dark,0,y,W,23);rect('85949a',0,y,W,4)
 if name=='bridge':return
 c.save();c.translate(-200+(W+640)*u if day else W*(.22+.60*u),y)
 for i in range(5):
  x=-230*i-211
  rect(dark,x,-120,222,103);rect('894638',x+4,-110,214,82)
  rect('cc6947',x+4,-110,214,8);rect('eaab61',x+5,-45,212,6)
  for k in range(5):
   rect(dark,x+10+k*41,-94,34,43);rect('ffdc91',x+13+k*41,-91,28,36)
  for j in [34,184]:
   X=x+j;disc(dark,X,-18,18);disc('557083',X,-18,12)
   line('bdaf99',3,(X,-18),(X+11*cos(t*13),-18+11*sin(t*13)))
 color('ffdd99',.19);c.move_to(8,-70);c.line_to(385,-131);c.line_to(385,0);c.fill()
 disc('ffefce',9,-70,9);c.restore()

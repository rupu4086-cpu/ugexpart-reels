import numpy as np
from math import pi
from scipy import signal
from scipy.io import wavfile
from scipy.ndimage import uniform_filter1d,maximum_filter1d
sr=48000
r=np.random.default_rng(7787); sin=np.sin;tw=2*pi
def T(d):return np.arange(round(d*sr))/sr
t=T(60)
bed=np.zeros((len(t),2));reverb=np.zeros_like(bed);fx=np.zeros_like(bed)
def smooth(q):q=np.clip(q,0,1);return q*q*(3-2*q)
def env(x,a,b):return smooth(x/a)*smooth((x[-1]-x)/b)
def fil(q,cutoff,mode='low',n=3):return signal.sosfilt(signal.butter(n,cutoff,btype=mode,output='sos',fs=sr),q,axis=0)
def noise(x,low=230,hi=12000):
 z=fil(r.standard_normal(len(x)),[low,hi],'bandpass')
 return z/z.std()
def send(ts,y,vol=1,pan=0,wet=.25,to=bed):
 i=round(ts*sr);d=min(len(y),len(bed)-i)
 if d<1:return
 f=vol*np.column_stack((y[:d]*(1-pan)**.5,y[:d]*(1+pan)**.5))
 to[i:i+d]+=f;reverb[i:i+d]+=f*wet
def hz(m):return 440*2**((m-69)/12)
def swell(ts,notes,d,vol):
 x=T(d)
 a=env(x,d*.33,d*.42)
 for j,n in enumerate(notes):
  f=hz(n)
  for ch in (-1,1):
   ph=tw*f*(1+.0019*ch)*x+r.random()*6+.125*sin(6.2*x+j)+.107*sin(1.91*x)
   y=sin(ph)+.26*sin(2*ph+.19)+.13*sin(3*ph+.29)+.07*sin(4*ph+.8)
   amp=vol*(.65+(.38 if j<2 else 0))
   send(ts,a*y*(.88+.12*sin(4.2*x+j)),amp,ch*.65,.23)
def piano(ts,m,vol,pan=0,decay=1.6):
 x=T(3.9);note=hz(m);z=tw*note*x
 y=0
 for i,coef in enumerate([1,.48,.173,.098,.078,.041,.03,.009]):
  k=i+1;pf=z*k*(1+.000146*k*k)
  y+=(.59*sin(pf)+.41*sin(pf*1.00245))*coef*np.exp(-x*(decay+i*.83))
 y=y+.16*noise(x,900,5400)*np.exp(-x*130)
 send(ts,y*env(x,.006,.6),vol,pan,.72)
def bass(ts,m,vol,d=2.83):
 x=T(d);p=tw*hz(m)*x
 send(ts,env(x,.032,.91)*(sin(p)+.35*sin(p*2)+.17*sin(p*3))*np.exp(-.41*x),vol,0,.14)
def beat(ts,vol,bright=False):
 x=T(1.55);u=tan=sin(tw*(48*x+2.77*(1-np.exp(-x*21))))
 y=env(x,.002,.12)*(np.tanh(1.36*u)*np.exp(-x*5.7)+.15*noise(x,90,3100 if bright else 430)*np.exp(-x*30))
 send(ts,y,vol,-.08,.33,fx)
def rise(ts,d,vol):
 x=T(d+.63);a=env(x,d,.63)**2
 for p in [-.65,.65]:
  y=noise(x,110,1550)*.61+noise(x,1300,6500)*.23+noise(x,50,330)*.59
  send(ts-d,y*a,vol,p,.31,fx)
def ping(ts,f,d,vol,pan=.0,g=1):
 x=T(d)
 ph=tw*(x*f+f*(g-1)*x*x/(2*d))
 y=(sin(ph)+.26*sin(ph*2)+.09*sin(ph*3))*env(x,min(d*.32,.012),d*.56)
 send(ts,y,vol,pan,.45,fx)
def click(ts,vol,pan=0):
 x=T(.14);y=noise(x,422,5614)+sin(tw*642*x)+sin(tw*311*x)*.61
 send(ts,env(x,.0006,.03)*y*np.exp(-83*x),vol,pan,.12,fx)
def static(ts,d,vol):
 x=T(d)
 y=noise(x,530,6800)*.59+noise(x,120,1300)*.49
 y*=env(x,.012,.057)*(.33+.48*abs(sin(137*x)*sin(76*x))) 
 send(ts,y,vol,.07,.08,fx)
# Original motif, played by the probe and answered by Earth.
for start,notes,dur,level in [
 (0,[38,50,57,64,65],7.0,.012),(4.9,[34,46,53,60,65],6.6,.013),
 (9.4,[36,48,55,62,64],7.9,.012),(15.45,[33,45,52,58,64],6.3,.012),
 (19.86,[34,46,53,62],5.9,.018),(24.44,[38,50,57,65,69],6.36,.012),
 (28.85,[41,48,53,60,64],6.81,.013),(34.1,[36,43,52,55,60],6.6,.012),
 (38.4,[38,45,53,57,64],7.6,.015),(43.6,[34,46,53,60,65],5.29,.013),
 (46.6,[36,48,55,62,64],4.82,.014),(49.7,[33,45,52,57,63],3.51,.011),
 (53.9,[41,48,53,57,60,67],6.45,.018),(57.15,[34,46,53,62,65],4.2,.013)]:
 swell(start,notes,dur,level);bass(start,notes[0]-12 if notes[0]>=39 else notes[0],level*2.55,dur*.74)
for start,seq in [
 (0.15,[74,81,77,69,0,72,74,0]),(9.84,[62,69,65,64,62,0,57,0]),
 (19.93,[58,65,69,0,60,0,0,0]),(25.2,[74,81,77,0,69,72,0,0]),
 (29.49,[65,72,77,69,72,64,65,67]),(35.52,[64,67,72,62,64,0,69,65]),
 (41.56,[62,69,65,74,0,72,0,65]),(47,[70,65,62,0,69,64,61,0]),
 (54.36,[77,84,81,72,0,74,77,0])]:
 for i,n in enumerate(seq):
  if n:piano(start+i*.716,n,.040*(1 if i%2==0 else .77),sin(i*2)*.42,1.56)
for ts in [0.09,5.73,9.76,15.82,17.56,20.22,23.54,25.35,29.53,32.4,38.52,44,46.99,52.86,54.34,57.35]:
 beat(ts,.089 if ts in (20.22,54.34,29.53) else .068,True)
 if ts>1:rise(ts,.49 if ts<25 else .76,.014)
for ts in np.arange(31,52.56,.75):
 beat(ts,.036)
for ts in np.arange(47.05,52.8,.50):
 click(ts,.022+.007*(ts-47)/5,np.sin(ts)*.4)
# Telemetry and noise floor
for ts in [0,2.38,5.68,7.42,11.99,17.39,19.86,23.26,46.71,52.63,54.12,59.34]:
 static(ts,.21 if ts<17 else .34,.041)
for ts in [2.72,3.66,4.59,5.51,13.84,14.62,15.42,47.11,49.97,52.72]:
 ping(ts,1022,.198,.042,.28);ping(ts+.12,1478,.16,.024,-.2)
for ts in [17.65,18.38,19.11,20.98,21.71,22.44]:
 ping(ts,320,.16,.034,-.17,.81);ping(ts+.18,280,.094,.021,.17,.89)
for ts in [10.06,10.18,10.26,34.29,34.81,35.63,36.1,36.36,36.81,37.46,38,38.37,40.61,41.52,42.23,42.75,43.51]:
 click(ts,.035,r.uniform(-.46,.46))
for j in range(3):
 ping(41.66+j*.72, hz(74+3*j),.19,.057,(j-1)*.3)
click(45.89,.127);click(45.945,.054);ping(45.95,880,.15,.046,0,1.38)
for j,n in enumerate([65,72,77]):
 ping(54.31+j*.13,hz(n),.373,.067,.2*j-.2)
for j in range(32):
 click(55.78+r.random()*1.19,.015,r.uniform(-.75,.75))
for chan in [0,1]:
 x=T(2.37)
 imp=noise(x,125,5300)*np.exp(-x*3.37)*smooth(x/.044)
 imp=imp/np.linalg.norm(imp)
 bed[:,chan]+=signal.fftconvolve(.72*reverb[:,chan]+.28*reverb[:,1-chan],imp)[:len(t)]
bed=fil(bed,37,'high')
# Keep narration center, lightly processed like a narrow-band radio call.
fs,v=wavfile.read('voice.wav')
v=signal.resample_poly(v.astype(float)/32768,3,1)
orig=v.copy()
v=.69*v+.34*fil(v,[140,5210],'bandpass')+.22*fil(v,[1360,3850],'bandpass',2)
v*=1+.021*sin(tw*36.1*t)
v=np.tanh(1.27*v)
vg=np.sqrt(np.clip(uniform_filter1d(v*v,3900),0,1))
duck=uniform_filter1d(np.clip(maximum_filter1d(vg,7200)*7,0,1),5000)
music=(bed*1.24+fx)*(.995-.399*duck[:,None])
music*=1-.78*(smooth((t-52.68)/.34)*smooth((54.33-t)/.12))[:,None]
out=music+v[:,None]*.93
for j in (0,1):
 a=fil(v,[425,3590],'bandpass')
 for k in [1,2]:
  L=int(sr*(.138+.033*j)*k)
  out[L:,j]+=a[:-L]*(.086**k)
out*=env(t,.032,.59)[:,None]
out=fil(out,34,'high')
print("music, voice, mix RMS",*(np.sqrt(np.mean(y*y)) for y in [music,v,out]),'peak',np.max(abs(out)))
out=np.tanh(out*1.17)*.91
wavfile.write("story.wav",sr,np.int16(out*32767))

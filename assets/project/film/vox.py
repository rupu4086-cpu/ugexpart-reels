from talk import *
import numpy as np,os
from scipy.io import wavfile as wav
from scipy import signal
from scipy.ndimage import uniform_filter1d
from math import pi
rng=np.random.default_rng(7)
lengths=dict(aa=131,ae=119,ax=69,ah=84,eh=89,er=103,ao=129,iy=112,ih=74,ey=113,ow=125,oy=139,uw=121,uh=73,ch=106,jh=96,n=70,m=70,r=51,t=76,dh=54,d=61,b=61,p=75,k=78,g=64,v=56,hh=60,w=58,y=51,l=63,sh=105,z=85,s=98,pau=137)
vs='aa ae ax ah eh er ao iy ih ey ow oy uw uh'.split()
lines=[ln.strip().split('|') for ln in open('lines') if ln.strip()]
os.makedirs('takes',exist_ok=True)
def render(i,start,cap,txt,dur):
 isq=cap.endswith('?');hasend=cap.endswith('।')
 words=txt.replace('_','/ pau /').split('/')
 phones=[];ds=[];stress=[]
 for j,w in enumerate(words):
  pp=w.split(); last=j==len(words)-1
  if phones and pp[0].split(':')[0]==phones[-1]:ds[-1]*=.96;continue_pause=True;phones+=['pau'];ds+=[.028];stress+=[0]
  stressed=False
  for h,sound in enumerate(pp):
   code=sound.split(':');ph=code[0];phone_len=(lengths[ph] if len(code)==1 else float(code[1]))/1000
   if h==len(pp)-1:phone_len*=1.09 if not last else 1.38
   if ph=='hh' and h>0 and pp[h-1] in ['k','p','g','t','b','d:45']:phone_len=.035
   if h==0 and j and ph!='pau':phone_len+=.005
   if ph in vs and not stressed:stress.append(13.5 if ph not in ('ax','uh','ih') else 4);stressed=True
   else:stress.append(0)
   phones.append(ph);ds.append(phone_len)
  if not last and words[j+1].strip()!='pau' and w.strip()!='pau':
   if (j+1)%3==0 or (j+1)%2==0 or pp[-1].split(':')[0] in vs and words[j+1].split()[0] in vs:
    phones.append('pau');ds.append(.066 if (j+1)%3==0 else .036);stress.append(0)
 pace=min(1.19,(dur-.25)/sum(ds))
 print('%2d %4.1f %4.1f %5.3f'%(i,dur,sum(ds),pace),cap)
 ds=np.array([.093]+[d*pace for d in ds]+[.11])
 phones=['pau']+phones+['pau'];stress=[0]+stress+[0]
 u=flite_synth_phones(' '.join(phones).encode(),voice)
 for name in [b'Unit',b'Target']:
  if utt_relation_present(u,name):utt_relation_delete(u,name)
 tar=utt_relation_create(u,b'Target')
 def target(t,freq):
  it=relation_append(tar,None)
  item_set_float(it,b'pos',float(t));item_set_float(it,b'f0',float(freq))
 base=114+3*np.sin(i*1.7)
 if i in [0,1,6,11,17,19]:base+=5
 if i in [7,10,20,22]:base-=4
 target(0,base-4)
 ends=np.cumsum(ds)
 seg=list(get_items(u,b'Segment'))
 assert len(seg)==len(ds)
 for j,h in enumerate(seg):
  item_set_float(h,b'end',float(ends[j]))
  q=(ends[j]-.48*ds[j])/ends[-1]
  freq=base+11*np.sin(q*pi*1.37)+9*np.sin(q*3.32*pi+i*.58)+stress[j] -16*q
  if isq:freq+=35*max(0,(q-.6)/.4)
  elif not hasend:freq+=21*max(0,(q-.7)/.3)
  elif i in [20,22]:freq-=8*q
  if phones[j] in vs or phones[j]=='pau':target(ends[j]-ds[j]*.45,freq)
 target(ends[-1],freq)
 diphone_synth(u)
 filename=f'takes/{i:02}.wav'
 cst_wave_save_riff(utt_wave(u),filename.encode());delete_utterance(u)
 sr,a=wav.read(filename);return a.astype(float)/32768
if __name__=='__main__':
 sr=16000
 spoken=np.zeros(sr*60)
 for j,(start,cap,txt) in enumerate(lines):
  start=float(start);end=float(lines[j+1][0]) if j+1<len(lines) else 59.97
  a=render(j,start,cap,txt,end-start);d=round((start-.034)*sr)
  a=signal.sosfilt(signal.butter(2,[102,7000],fs=sr,btype='bandpass',output='sos'),a)
  env=np.sqrt(np.maximum(1e-8,uniform_filter1d(a*a,int(sr*.105))))
  a=a/(env+.013)**.60
  a*=.145/(np.sqrt((a*a).mean())+.00001)
  a=np.tanh(a*1.08)
  a[:60]*=np.linspace(0,1,60);a[-60:]*=np.linspace(1,0,60)
  spoken[d:d+len(a)]+=a
 wav.write('voice.wav',sr,np.int16(30000*spoken))

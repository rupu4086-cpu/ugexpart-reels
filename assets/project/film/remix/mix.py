import numpy as np
from scipy.io.wavfile import read, write
from scipy.ndimage import uniform_filter1d, maximum_filter1d
from scipy import signal
sr,v=read("../narration.wav")
v=v.astype(float)
assert sr==48000
music=np.load('../background.npy').astype(float)
out=np.zeros(len(music))
assert len(out)==60*sr
import json
with open('timing.json') as fp: plan=json.load(fp)
cue=plan['cue']
breaks=plan['breaks']
assert abs(breaks[-1]-len(v)/sr)<.003, 'Map every phrase of the supplied narration in timing.json'
breaks[-1]=len(v)/sr
assert all(a<=x<b and b-a>.025 for (x,_),a,b in zip(cue,breaks,breaks[1:]))
assert len(breaks)==len(cue)+1
def idx(t):return round(t*sr)
def sm(a):
 a=np.clip(a,0,1);return a*a*(3-2*a)
logs=[];last=0
for j,(src,dst) in enumerate(cue):
 a,b=map(idx,breaks[j:j+2]); y=v[a:b].copy()
 l=idx(dst)-idx(src)+a
 assert l>=last and l+len(y)<=len(out)
 y[:480]*=sm(np.arange(480)/479)
 y[-480:]*=sm(np.arange(479,-1,-1)/479)
 env=uniform_filter1d(y*y,1920)
 active=y[env>.00045]
 assert len(active)>0, "Silent cue. Check levels and timing."
 db=20*np.log10(np.sqrt(np.mean(active*active)))
 gain=np.clip(((-19.2)-db)*.7,-2.65,3.65)
 logs.append((j+1,dst,round(db,2),round(gain,2)))
 out[l:l+len(y)]=y*10**((gain+5.38)/20)
 last=l+len(y)
print('timeline',logs,flush=True)
write('synced.wav',sr,out.astype(np.float32))
t=np.arange(len(out))/sr
power=np.maximum(0.,uniform_filter1d(out*out,3800))
activity=sm((maximum_filter1d(power,13300)**.5-.007)/.092)
duck=uniform_filter1d(activity,9310)
music*=((.995-.411*duck)*(1-.78*sm((t-52.68)/.34)*sm((54.33-t)/.12))*sm(t/.028)*sm((60-t)/.59))[:,None]
master=music+out[:,None]
def limit(m):
 peak=maximum_filter1d(abs(m).max(axis=1),size=1901)
 gain=uniform_filter1d(np.minimum(1,.80/np.maximum(peak,1.e-8)),size=830)
 print('max attenuation',round(20*np.log10(gain.min()),3),'fraction',round(np.mean(gain<.995),5),flush=True)
 return m*gain[:,None]
master=limit(master)
assert np.isfinite(master).all() and abs(master).max() < .81
print('peak',abs(master).max(),'music rms',np.sqrt((music*music).mean()),'vo rms',np.sqrt((out*out).mean()),flush=True)
write("master.wav",sr,master.astype(np.float32))

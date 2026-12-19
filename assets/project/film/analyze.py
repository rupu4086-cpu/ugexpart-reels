from scipy.io.wavfile import read
from scipy.ndimage import maximum_filter1d
import numpy as np
sr,v=read("narration.wav")
q=np.sqrt((v[:len(v)//240*240].reshape(-1,240)**2).mean(1))
level=20*np.log10(q+1e-8)
print(len(v)/sr,v.max(),v.min(),np.sqrt(np.mean(v*v)))
for lim in [-45,-55]:
 i=np.diff(np.r_[0,(level<lim).astype(int),0])
 print('Level',lim)
 print(' '.join('%5.3f-%5.3f'%(a/200,b/200) for a,b in zip(np.where(i==1)[0],np.where(i==-1)[0]) if b-a>=10))

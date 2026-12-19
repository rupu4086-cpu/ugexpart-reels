import ctypes as ct
from ctypes import c_char_p as s,c_void_p as p,c_float as f,c_int as i
cl=ct.CDLL("libflite.so.1",ct.RTLD_GLOBAL)
for m in ('usenglish','cmulex','cmu_us_kal16'):
 lib=ct.CDLL("libflite_"+m+".so.1",ct.RTLD_GLOBAL)
def bind(name,r,*a,lib=cl):
 fn=getattr(lib,name);fn.restype=r;fn.argtypes=list(a);globals()[name]=fn
bind("flite_init",i);flite_init()
bind("register_cmu_us_kal16",p,s,lib=lib)
voice=register_cmu_us_kal16(None)
bind('item_feat_present',i,p,s)
for args in [('flite_synth_phones',p,s,p),('utt_wave',p,p),('utt_relation',p,p,s),('utt_relation_create',p,p,s),('utt_relation_delete',None,p,s),('utt_relation_present',i,p,s),('relation_append',p,p,p),('relation_head',p,p),('item_next',p,p),('item_feat_float',f,p,s),('item_feat_string',s,p,s),('item_set_float',None,p,s,f),('cst_wave_save_riff',i,p,s),('diphone_synth',p,p),('delete_utterance',None,p)]:
 bind(*args)
def get_items(u,name):
 if utt_relation_present(u,name):
  it=relation_head(utt_relation(u,name))
  while it:
   yield it
   it=item_next(it)
if __name__=='__main__':
 txt='pau m eh n v oy ax jh er w ah n hh uw n pau'
 u=flite_synth_phones(txt.encode(),voice)
 for name in [b'Segment',b'Target',b'Unit']:
  print(name, [[(key,item_feat_string(x,key) if key==b'name' else item_feat_float(x,key)) for key in [b'name',b'end',b'f0',b'pos'] if item_feat_present(x,key)] for x in get_items(u,name)])
 cst_wave_save_riff(utt_wave(u),b'test.wav')
 for name in [b'Unit',b'Target']:
  if utt_relation_present(u,name):utt_relation_delete(u,name)
 time=0
 tar=utt_relation_create(u,b'Target')
 for x in get_items(u,b'Segment'):
  time+=.118
  item_set_float(x,b'end',time)
  n=relation_append(tar,None)
  item_set_float(n,b'pos',time);item_set_float(n,b'f0',118+time*13)
 diphone_synth(u)
 cst_wave_save_riff(utt_wave(u),b'test2.wav')
 delete_utterance(u)

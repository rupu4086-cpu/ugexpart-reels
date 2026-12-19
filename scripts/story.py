"""Run with system Python and PyCairo. Render chapters and join before mastering audio."""
import json,sys,subprocess as sp,pathlib,hashlib,os,math
import cairo,scenes
P=pathlib.Path
def run(*cmd,**kw):sp.run(cmd,check=True,**kw)
def check(ok,why):
 if not ok:raise ValueError(why)
def stamp(f):
 n=round(f*100/24);return f'{n//360000}:{n//6000%60:02d}:{n//100%60:02d}.{n%100:02d}'
def probe(f):
 return json.loads(sp.check_output(['ffprobe','-v','error','-show_format','-show_streams','-of','json',f]))
def main():
 p=P(sys.argv[1]).resolve();plan=json.loads(p.read_text())
 out=P(sys.argv[2]).resolve();out.mkdir(exist_ok=True,parents=True);os.chdir(out)
 draft='--draft' in sys.argv
 W,H={'16:9':(1280,720),'9:16':(720,1280)}[plan['aspect']]
 w,h=(W//3//2*2,H//3//2*2) if draft else (W*3//2,H*3//2)
 if draft:w,h=(384,216) if W>H else (216,384)
 assets=[]
 for key in ('voice','music','effects'):
  if plan.get(key):
   f=(p.parent/plan[key]).resolve()
   check(any(i['codec_type']=='audio' for i in probe(f)['streams']),key+' missing')
   assets.append((key,str(f)))
 check(draft or any(k=='voice' for k,f in assets),'Supply an aligned voice track, or use --draft')
 parts=[];offset=0
 for ch in plan['chapters']:
  cuts=[];n=0;subs=[]
  for sec,scene,caption in ch['shots']:
   count=round(sec*24);check(count>0 and scene,'Empty shot')
   cuts.append((n,count,scene))
   if caption:
    check(not any(c in caption for c in '{}\\\r\n') and caption.count('~')<=1,'Use plain text with one optional ~')
    for j,s in enumerate(caption.split('~')):
     Y=round(H*.80)+(j*53-26 if '~' in caption else 0)
     subs.append(f'Dialogue: 0,{stamp(n)},{stamp(n+count)},{"Gold" if j else "White"},,0,0,0,,{{\\pos({W//2},{Y})}}'+s)
   n+=count
  check(n>0,'Empty chapter')
  tag=hashlib.sha256(P(__file__).read_bytes()+P(scenes.__file__).read_bytes()+str((ch,w,h,offset)).encode()).hexdigest()[:20]
  part=tag+'.mp4';parts.append("file '"+part+"'")
  if not P(part).exists():
   head=f"""[Script Info]
ScriptType: v4.00+
PlayResX: {W}
PlayResY: {H}
WrapStyle: 2
[V4+ Styles]
Format: Name,Fontname,Fontsize,PrimaryColour,SecondaryColour,OutlineColour,BackColour,Bold,Italic,Underline,StrikeOut,ScaleX,ScaleY,Spacing,Angle,BorderStyle,Outline,Shadow,Alignment,MarginL,MarginR,MarginV,Encoding
"""
   for sty,col in [('White','F1FAFF'),('Gold','60BCFF')]:
    head+=f'Style: {sty},Noto Sans Devanagari,59,&H00{col},&H00000000,&H00120903,&H88000000,-1,0,0,0,100,100,0,0,1,3,1,5,0,0,0,1\n'
   P('captions.ass').write_text(head+'[Events]\nFormat: Layer,Start,End,Style,Name,MarginL,MarginR,MarginV,Effect,Text\n'+'\n'.join(subs)+'\n')
   proc=sp.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','bgra','-s',f'{w}x{h}','-r','24','-i','-','-vf','ass=captions.ass:shaping=complex,format=yuv420p','-c:v','libx264','-preset','veryfast','-crf','19','-threads','4','temp.mp4'],stdin=sp.PIPE)
   try:
    surf=cairo.ImageSurface(cairo.FORMAT_RGB24,w,h)
    for start,count,scene in cuts:
     for frame in range(count):
      c=cairo.Context(surf);c.scale(w/W,h/H)
      scenes.draw(c,W,H,scene,frame/max(1,count-1),(offset+start+frame)/24)
      surf.flush();proc.stdin.write(surf.get_data())
   finally:proc.stdin.close();code=proc.wait()
   check(code==0,'Video encode failed');P('temp.mp4').replace(part)
  check(int(probe(part)['streams'][0]['nb_frames'])==n,'Bad cached chapter '+part)
  offset+=n
 check(offset>0,'No shots');duration=offset/24
 P('join.txt').write_text('\n'.join(parts)+'\n')
 cmd=['ffmpeg','-v','error','-y','-f','concat','-safe','1','-i','join.txt']
 filters=[];labels=''
 for i,(k,f) in enumerate(assets,1):
  if k=='voice':check(abs(float(probe(f)['format']['duration'])-duration)<.25,'Align narration and pauses to shot duration')
  if k=='music':cmd+=['-stream_loop','-1']
  cmd+=['-i',f]
  gain={'voice':1,'music':.13,'effects':.25}[k]
  filters.append(f'[{i}:a]aresample=48000,volume={gain},apad,atrim=duration={duration}[a{i}]');labels+=f'[a{i}]'
 if assets:
  filters.append(labels+f'amix=inputs={len(assets)}:normalize=0,alimiter=limit=0.85:latency=1,afade=t=out:st={max(0,duration-.15)}:d=0.15[m]')
  cmd+=['-filter_complex',';'.join(filters),'-map','[m]','-c:a','aac','-b:a','224k','-ac','2']
 dest='preview.mp4' if draft else 'story.mp4'
 run(*cmd,'-map','0:v','-c:v','copy','-movflags','+faststart','-t',str(duration),dest)
 d=probe(dest);v=next(s for s in d['streams'] if s['codec_type']=='video')
 check(int(v['nb_frames'])==offset and abs(float(d['format']['duration'])-duration)<.1 and (v['width'],v['height'])==(w,h),'Duration or dimensions mismatch')
 run('ffmpeg','-v','error','-xerror','-i',dest,'-f','null','-')
 print(dest, duration, 'seconds',len(parts),'chapters',offset,'frames',w,h)
if __name__=='__main__':main()

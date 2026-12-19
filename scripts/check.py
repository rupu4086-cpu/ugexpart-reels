from pathlib import Path
import json,subprocess,sys
f=Path(sys.argv[1])
data=json.loads(subprocess.check_output(['ffprobe','-v','error','-show_streams','-show_format','-of','json',str(f)]))
v,a=data['streams']
assert (v['width'],v['height'],v['codec_name'],v['pix_fmt'],v['r_frame_rate'],int(v['nb_frames']))==(1080,1920,'h264','yuv420p','24/1',1440)
assert (a['codec_name'],a['channels'],a['sample_rate'])==('aac',2,'48000')
assert all(abs(float(x['duration'])-60)<.04 for x in (a,v,data['format']))
print('PASS',f,f.stat().st_size)

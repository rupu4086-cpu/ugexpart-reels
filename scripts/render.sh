#!/usr/bin/env bash
set -euo pipefail
here="$(cd "$(dirname "$0")/.." && pwd)"
dest="${1:?Supply a new output directory}"
for cmd in g++ ffmpeg ffprobe python3 fc-match;do command -v "$cmd" >/dev/null || { echo "Missing $cmd";exit 1; };done
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=5
python3 -c "import scipy,numpy"
for font in 'Noto Sans Devanagari' 'Barlow Condensed' 'DM Mono'; do
 actual=$(fc-match -f '%{family}' "$font")
 [[ "$actual" == *"$font"* ]] || { echo "Missing font $font";exit 1; }
done
mkdir -- "$dest"
cp -R "$here/assets/project" "$dest/source"
cd "$dest/source/film"
bash build
ffmpeg -v error -i ../narration.mp3 -map_metadata -1 -ac 1 -ar 48000 -c:a pcm_f32le narration.wav
python3 backing.py
cd remix
bash render
bash finish
python3 "$here/scripts/check.py" Reel.mp4
cp Reel.mp4 timing.jpg ../../../

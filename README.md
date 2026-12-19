# UGEXPART Reels — 2D Video Generator

Create original cinematic Hindi 2D animated videos from any script, topic or voiceover. Short vertical Reels, long chapter-based documentaries, narrative stories — with Hindi subtitles, sound design and MP4 production.

## Install as a skill

```bash
npx skills add rupu4086-cpu/ugexpart-reels
```

## What it does

- Turns a Hindi script into a complete animated film — storyboard, scenes, captions, score and rendered MP4.
- **Short reels:** 9:16, 1080 × 1920, 24 fps, 60 seconds by default.
- **Long documentaries:** 16:9, 1920 × 1080, chapter-based, 10 minutes by default.
- Synthesized instrumental score, radio pings and sound cues — no audio samples needed.
- Hindi subtitles in Devanagari, timed to the narration.

## Requirements

Linux with Bash, g++ (C++17, OpenMP), Cairo, PangoCairo, Python 3 with NumPy and SciPy, FFmpeg with libx264/AAC, and the fonts Noto Sans Devanagari Bold, Barlow Condensed Bold and DM Mono. No downloads happen during a render.

## Quick start

Replay the included Voyager example:

```bash
bash scripts/render.sh "$PWD/first-render"
```

That creates `first-render/Reel.mp4`. For a new script or topic, read `references/long-form.md` and use `scripts/story.py` with custom artwork in `scripts/scenes.py` — the AI storyboards the script and implements its scenes.

## Notes

- The bundled Voyager narration recording and reference frames are not in this repo (binary media). Add your own narration at `assets/project/narration.mp3` to reproduce the example film.
- The first-person Voyager voice in the example is dramatized. Facts are checked against primary sources such as NASA/JPL.

Made by [Rupu Buragohain](https://github.com/rupu4086-cpu) — UGEXPART.

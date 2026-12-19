# Production and adaptation guide

Explicit Voyager replay and voice replacement only. For all new stories use long-form.md.
## Running the supplied project

Extract the whole folder. From the folder containing SKILL.md, run this in a trusted Linux shell.

    bash scripts/render.sh "$PWD/first-render"

This creates first-render/Reel.mp4, timing.jpg and a source working copy. Use a fresh destination for retries. The script does not download anything. It uses Bash, GNU C++17, OpenMP, Cairo, PangoCairo, Pango, GObject, Fontconfig, Python 3 with NumPy and SciPy, FFmpeg with libx264 and AAC, and ffprobe. The fonts are Noto Sans Devanagari Bold, Barlow Condensed Bold and DM Mono. The build references Linux shared libraries. On Windows use an existing compatible Linux environment. A text-only AI cannot execute the renderer.

## File map

Under assets/project, drawing.h provides Cairo primitives and narration.mp3 is the actual supplied take. Keep the recording private unless the creator authorizes distribution. Paths below are relative to assets/project/film.

- build compiles movie.cpp. This contains the cut schedule, scene calls, grain, captions and transitions.
- pencil.h contains the drawing helpers, procedural sky and Earth, and Devanagari shaping.
- space.h draws the spacecraft, telescope array, signal route and timer.
- room.h draws the engineer, eyes, gestures, control room and telemetry.
- lab.h draws the chip, keyboard, animated hand and memory diagram.
- backing.py synthesizes the instrumental score, reverberation, radio pings, impacts and clicks. No samples are required.
- analyze.py locates potential pauses. remix/lines supplies final captions. remix/timing.json drives remix/mix.py for speech placement, gain, music ducking and limiting.
- remix/render streams frames to FFmpeg. remix/redo and remix/finish mix, mux, verify decoding and make the preview sheet. scripts/check.py checks the format.
- talk.py, vox.py, lines and soundtrack.py preserve the experimental synthetic draft. They are excluded from the final run. The draft uses installed Flite kal16, US English and CMU lexicon libraries with hand-entered Hindi phonemes. Pronunciation is approximate.

## Drawing and timing

Work on a 720 × 1280 grid scaled 1.5× at output. Use ink #0A1020, shadow #344F66, warm rim #FFBC60, cream #FFEFD1, fault #FF6349 and recovery #6FEAE1. Combine angular cel shadows, thin ink lines, selective glow and fine grain. Use near, middle and distant layers with different movement rates. Give faces eye reflections, short blinks, a changing gaze and restrained head turns.

| Seconds | What the reference does | Story purpose |
| --- | --- | --- |
| 0–5.74 | Probe and outward pulses | Hook and mystery |
| 5.74–12.10 | Dish, concerned engineer, date | Place and stakes |
| 12.10–20.23 | Signal, eyes, screen fault | Show what works and what fails |
| 20.23–29.51 | Chip, distant probe, scale | Explain the constraint |
| 29.51–38.52 | Reaction and memory banks | Let viewers see why the fix is hard |
| 38.52–47.00 | Moving blocks and SEND key | Demonstrate solution |
| 47.00–54.36 | Signal round trip | Build anticipation |
| 54.36–60 | Screen changes, celebration, Earth | Confirm result and close |

For new subjects add Frame methods in pencil.h and implement them in headers included by movie.cpp. Replace Frame::draw branches and flash times. Follow the existing in and out transforms, sm(u) for eased progress from zero to one and t for continuous motion. Check hard-coded time conditions inside reused functions. Replace Voyager-specific metadata, text, diagrams and dates. Retune backing.py motif and event times and the 52.68–54.33 second suspense dip in mix.py.

Preview before the full render from assets/project/film in your working copy.

    bash build
    cd remix
    ../movie 432 1.4 8.2 22.1 37.9 48.4 58.9

Inspect frame0.ppm through frame5.ppm. Then run scripts/render.sh from the package root with a fresh destination.

## Voice and subtitles

Replace assets/project/narration.mp3 in your working copy. From assets/project/film run the following.

    ffmpeg -v error -i ../narration.mp3 -map_metadata -1 -ac 1 -ar 48000 -c:a pcm_f32le narration.wav
    python3 analyze.py

Listen on both sides of each break. Cut only in silence. Preserve pitch, speed and every spoken word. In remix/timing.json cue contains pairs [source speech onset, destination onset] in seconds. breaks contains one more value than cue, starting at zero and ending at the decoded sample count divided by 48000. A region begins at destination minus source plus its left break. Add the region duration to get its end. Avoid overlaps and ends beyond 60. For an already aligned minute use {"cue":[[0,0]],"breaks":[0,60]}. If speech exceeds the length, shorten gaps first. Request a shorter take if necessary.

Every remix/lines row contains seconds, a vertical bar, Hindi caption, a second vertical bar and optional phonemes. A tilde breaks a line. For example

    0.32|रात के दो बजे थे।|
    2.70|अचानक पूरे शहर की~बत्ती चली गई।|

Use strictly increasing onsets. Keep to two lines centered around x=345, y=1015. The renderer starts captions about 40 ms early. Inspect vowel marks and conjuncts. This sample has 23 captions across 22 audio regions. Do not reuse timings for different speech.

## Final checks

Listen for chopped syllables, clipping and double voices. Target about −15 LUFS and true peaks below −1 dBTP. Inspect each shot, the first and last words, dates and physical actions. Verify H.264 YUV420p Rec.709, 1,440 frames, stereo 48 kHz AAC and 60 seconds for both streams. The runner checks the format and decodes the entire file. Inspect the result separately for storytelling quality.

Reference facts come from [NASA/JPL](https://www.jpl.nasa.gov/news/nasas-voyager-1-resumes-sending-engineering-updates-to-earth/). The first-person voice is dramatized. April restored engineering data, with science data following later.

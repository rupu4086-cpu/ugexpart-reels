# From a fresh script to a finished film

## Story and duration

Read the whole script before designing shots. Map every paragraph to a chapter and every spoken phrase to a cue. Preserve the user's order, language, names and ending unless editing is requested. With topic alone, research first, then write about 105–125 Hindi words per minute including breathing space. Let the measured read determine final pacing. For fiction track motives and consequences. For an explanation show the actual mechanism. First person suits an object telling its own story only when natural.

For a short, show an intriguing action immediately, pose a problem, demonstrate why it matters and resolve it with a visual callback. For long work plan chapters of roughly 30–90 seconds. Give each a question, fresh evidence or action, and a consequence that leads into the next chapter. A possible ten-minute timeline follows.

| Time | Purpose |
| --- | --- |
| 0–20 s | Show the consequence and pose the main question |
| 20–90 s | Establish the people, place and stakes |
| 90–210 s | Trace the first clues in two chapters |
| 210–330 s | Show a failed attempt and the discovery that changes the plan |
| 330–480 s | Break the mechanism into two illustrated steps |
| 480–560 s | Test the outcome and show its limits |
| 560–600 s | Answer the opening question and revisit its image |

Adapt to 5, 15, 20 minutes or the requested length by adding or removing meaningful beats. Never loop example footage or stretch speech to fill time. For every shot record start, end, narration, framing, subject movement, transition and sound cue. Cut on an action or thought, generally every 2–6 seconds. Give complex diagrams more time.

## Draw each story

Review references/frames.jpg for composition and assets/project/film/pencil.h, room.h and lab.h for drawing techniques. Establish a small palette, character proportions, outfits, prop scale and light direction. Keep deep ink shadows, layered scenery, warm focal light, restrained highlights and clear silhouettes. Alternate wide geographical context, human reactions, object close-ups and animated diagrams. Reserve the lower caption band around 80 percent height. Recompose for portrait.

In a project copy replace the demo imagery in scripts/scenes.py. Implement draw(c,W,H,name,u,t) for each new shot ID and reject unknown IDs. Paint the full background every frame. Coordinates are 720 × 1280 or 1280 × 720. Use normalized shot progress u for a single gesture and absolute seconds t for continuous motion across captions. For a gesture spanning cues derive progress from (t - action_start)/action_duration clamped to 0–1. Ease using u*u*(3-2*u). Anchor joints, synchronize hand and prop contact, use separate foreground and background speeds and seed any texture randomness. Reuse character drawing functions across shots. For example, a story about a lost phone could cut from an empty pocket to a ringing handset under a seat, then a map search and the owner's reaction. Implement these specific actions and location changes. Check for leftover spacecraft, trains, old dates and unrelated text.

## Run and synchronize

Use existing Python 3 with PyCairo, FFmpeg with libass, libx264 and AAC, ffprobe and Noto Sans Devanagari Bold. From the copied package root, verify the environment with the included silent 12-second two-chapter example before editing the scene module.

    /usr/bin/python3 scripts/story.py examples/rail.json test-output --draft

Create film.json at the root. This schema example requires corresponding new scene code and real local sound files.

    {
      "aspect":"9:16",
      "voice":"voice.wav",
      "music":"score.wav",
      "effects":"effects.wav",
      "chapters":[
        {"name":"खोज","shots":[[2.5,"pocket","मेरा फोन कहाँ गया?"],[3,"seat","तभी सीट के नीचे से~आवाज़ आई।"]]},
        {"name":"सुराग","shots":[[3.5,"map","नक्शे पर एक बिंदु चमका।"]]}
      ]
    }

Each shot contains seconds, scene ID and a caption. An empty caption allows a silent beat. Use one optional ~ for a gold second line. Keep each line short and inspect actual width. Measure phrase boundaries from the narration, round cumulative boundaries to frames and use adjacent frame differences divided by 24 for shot seconds. Include leading silence and the final breath. Do not round every phrase independently. Align chapter recordings on one continuous timeline with deliberate pauses, then export one clean narration master. Keep voice duration within 0.25 s of total picture duration. For silent drafts omit missing audio keys. Final mode requires voice.

Paths are relative to the JSON. Use an original or cleared background track, preferably scored to full length. Short music loops automatically. Prepare optional effects as a full-length track with silence between timed events. Keep ambience below speech and soften music around important words. The mixer starts voice at unity, music at 0.13 and effects at 0.25. Adjust source levels after listening. Avoid double narration, abrupt loop points and cut-off final words.

    /usr/bin/python3 scripts/story.py film.json output --draft
    /usr/bin/python3 scripts/story.py film.json output

## Long render and review

Check free disk space and test one representative chapter first. Use the same output folder to resume a stopped run. Never run two jobs in that folder concurrently. The renderer caches completed picture chapters by code, chapter data, size and start frame. Changed code invalidates the picture cache. If external artwork or fonts change use a fresh folder. Audio is mixed after joining so chapter boundaries do not restart the score. Re-run after corrections. Deliver output/story.mp4 only after review. output/preview.mp4 is a reduced draft.

Check the opening, middle and end of every chapter and both sides of each join. Watch motion and subtitle timing, inspect Hindi ligatures, edge clipping, character continuity, topic accuracy and final resolution. Listen through the assembled mix for drift or distortion. Automated checks inspect frame count, dimensions, duration and decode errors. Confirm requested audio streams with ffprobe. Keep the original master and avoid an additional compression pass. Report any unverified checks honestly.

# Singly Linked List — Teaching Video

There are **two** videos in this project, built by two pipelines that share a
palette and a voice but nothing else. This file documents the first at length;
the second has its own section at the end.

1. **The teaching video** (`build_video.sh`) — a narrated slide deck that
   teaches the structure from nothing, with a few stills of the animation in
   it. About twenty-four and a half minutes.
2. **The animation walkthrough** (`build_animation_video.sh`) — the animation
   itself, every operation driven step by step with the page's own notes read
   aloud. About thirty-three minutes, written into `../docs` beside the page it
   explains. See [The Animation Walkthrough](#the-animation-walkthrough).

## The Teaching Video

A narrated, slide-based video that teaches the singly linked list from nothing:
what the structure actually is, what each operation costs and why, the two
classic two-pointer algorithms, and a guided tour of this project's animation
running live. Aimed at beginners with no prior data-structures knowledge.

## Output Files

| File | What it is |
| --- | --- |
| `singly-linked-list-explained.mp4` | The video — 1920×1080, H.264, 30 fps, stereo AAC. Upload-ready for YouTube. |
| `singly-linked-list-explained.m4a` | Audio-only version, for listening on the move or for revision. |
| `singly-linked-list-explained.srt` | Subtitles, timed from the per-scene narration. Upload alongside the video for accurate captions. |
| `poster.png` | The opening title card, 1920×1080. Upload it as the video's custom thumbnail. |

**Runtime:** approximately 24 and a half minutes.
**Narration:** female voice (macOS `Samantha`, US English), softened, at a
measured 150 words per minute.

None of the four are committed — they are build output. Run
`./build_video.sh` to produce them. Superseded builds live in `previous/`.

## Source Files

| File | Purpose |
| --- | --- |
| `narration.md` | The full spoken script, scene by scene — read this to review or edit the wording. |
| `capture_animation.mjs` | Screenshots `docs/animation.html` while it runs, one frame per animation scene, by driving headless Chrome over the DevTools Protocol. No npm packages are installed. |
| `scenes.py` | Slide content *and* narration text, kept together so they cannot drift apart. |
| `make_slides.py` | Renders one 1920×1080 PNG per scene. |
| `make_subtitles.py` | Generates the SRT, timed from the per-scene narration WAVs. |
| `build_video.sh` | The whole pipeline: animation capture → slides → narration → pace correction → one joined, levelled audio track → final video → subtitles. |
| `build/` | Generated slide images (regenerated on every build). |

The contract all of this satisfies — output formats, the slide system, the
narration rules and the verification commands — is
[`../docs/video-spec.md`](../docs/video-spec.md). Read that before changing
anything here; this file only covers how to run the build.

## Rebuilding

```bash
./build_video.sh
```

The script will:

1. screenshot `docs/animation.html` in each state the video shows it in,
2. render the slides,
3. narrate each scene with the `say` command,
4. measure the pace actually spoken and time-stretch every scene to `TARGET_WPM`,
5. join the scenes into one uncompressed track and level it once,
6. encode the slideshow against that single track, export the audio-only version and lift out `poster.png`,
7. generate the SRT subtitles, then clean up the intermediates.

Step 1 needs Google Chrome and node. It is the slowest part of the build and
nothing about it changes when the wording does, so `SKIP_CAPTURE=1` reuses the
frames already sitting in `build/anim`.

Step 5 is a correctness requirement, not a tidy-up. Encoding one mp4 per scene
and concatenating them leaves an AAC priming gap at every join, which is
audible as the room tone cutting out at regular intervals. The audio therefore
stays PCM until the single final encode, and the levelling (two-pass
`loudnorm`) is applied to the joined track so every scene shares one gain
rather than getting its own.

The final mux is deliberate, not incidental: the file is written with
`+faststart` so the index sits at the front and the poster paints the moment
the file is opened, and the AAC priming edit list is dropped so the video
track starts at 0.000 alongside the audio rather than 21 ms late. Without
either, players show black at 0:00. If you change the ffmpeg calls, check
with `ffprobe -show_entries stream=start_time` that both streams still start
at zero.

The narration is cleaned up before it is encoded, and that matters more than
it sounds. Every voice macOS ships by default is the compact 22 kHz tier, and
resampling it straight to the 48 kHz the AAC track needs leaves an audible
hiss. The `CLEANUP` filter chain in `build_video.sh` resamples carefully,
denoises with `afftdn`, then softens the voice — a small consonant lift, a dip
at 7 kHz where sibilance sits, and a high shelf pulling the top down — and
band-limits the empty top end. Levelling is not part of this chain; it happens
once, later, on the joined track.

macOS ships exactly one Samantha, so the "soft" character of the voice comes
entirely from that EQ. An Enhanced or Premium voice samples at 44.1 kHz and
would sound softer still at source, but it is a manual download: **System
Settings → Accessibility → Spoken Content → System Voice → Manage Voices**.
Once one is installed, just re-run the build.

Set `KEEP_INTERMEDIATE=1` to retain the per-scene narration and clips for
inspection.

### Options

All are environment variables:

```bash
TARGET_WPM=150 ./build_video.sh
```

| Variable | Default | Meaning |
| --- | --- | --- |
| `VOICE` | `Samantha` | Any voice from `say -v '?'` |
| `NATIVE_RATE` | `70` | The `say -r` bucket to synthesise at — the slowest one |
| `TARGET_WPM` | `150` | The pace actually delivered, in real words per minute |

`TARGET_WPM` is the knob to turn. `say -r` is not a literal words-per-minute
setting — it is quantised into a few buckets, so asking it for a slower number
does almost nothing. The build instead synthesises at the slowest bucket, then
counts the words, measures how long the voice took, and time-stretches by the
shortfall. Raising `TARGET_WPM` shortens the video roughly in proportion.

### Requirements

- **macOS** — the narration uses the built-in `say` command
- **ffmpeg** — `brew install ffmpeg`
- **node** (18 or newer) and **Google Chrome**, for the animation capture
- **Python 3** with `pillow` and `matplotlib`
  (`matplotlib` is used only for its bundled DejaVu fonts)

## Scene List

| # | Scene | Covers |
| --- | --- | --- |
| 1 | Singly Linked List | Title card, author credit, and the thumbnail |
| 2 | What a Linked List Actually Is | Separate node objects, one arrow each, and `head` as the only way in |
| 3 | One Fact Explains Everything | No indexes — every cost in the structure follows from that |
| 4 | Against the Array You Already Know | Where each one wins, and where each one fails |
| 5 | The Node, in Code | `value` and `next`, and nothing else |
| 6 | The List, in Code | `head`, `tail`, `size`, and why each is cached |
| 7 | Adding at the Front | Constant time, drawn |
| 8 | addFirst, and the Empty-List Case | The one branch, and why it exists |
| 9 | addLast, and What the Tail Cache Buys | Constant time only because `tail` is kept |
| 10 | Reading by Position Means Walking | `get(i)`, and the loop that hides an O(n²) |
| 11 | Removing From the Front Is Free | One reassignment |
| 12 | Removing From the Back Is Not Cheap | Knowing where the node is doesn't help without a back-pointer |
| 13 | Editing In Place: previous and current | The two-cursor pattern behind every removal |
| 14 | Reversing In Place | Three pointers, drawn step by step |
| 15 | reverse(), in Four Statements | The loop, and why the order of the lines is the algorithm |
| 16 | Two Cursors at Different Speeds | `findMiddle`, one pass, no length needed |
| 17 | Same Trick, Two More Answers | Nth from the end, and cycle detection |
| 18 | What Everything Costs | The whole cost table, one line per operation |
| 19 | Why the Class Is Generic | Type safety, no casts, no `ClassCastException` |
| 20 | Running It | The real program output |
| 21 | Measured, Not Asserted | The timings against `ArrayList`, both directions |
| 22 | The Animation, Running | `docs/animation.html` as it looks when opened |
| 23 | Driving It | Play, step, step back, speed, and your own values |
| 24 | Adding at the Front, Live | `addFirst` in the real tool |
| 25 | Watching the Walk | `get(3)` following arrows, one at a time |
| 26 | Why the Back Is Expensive | `removeLast` walking to find the node before the tail |
| 27 | The Flip, Step by Step | `reverse` in the real tool |
| 28 | The Tortoise and the Hare, Live | `findMiddle` with both cursors on screen |
| 29 | Go and Break It | What to try next in the animation |
| 30 | Three Sentences to Keep | The takeaways |
| 31 | Thanks for Watching | Like, subscribe, and where the source code lives |

The first and last scenes carry the branding: scene 1 credits the author out
loud, scene 31 asks for the thumbs up and the subscribe. Both are rendered by
their own slide styles (`poster` and `outro` in `make_slides.py`) and are the
only two scenes with no page number in the footer.

## Editing the Script

Narration lives in `scenes.py`, next to the slide it belongs to. Edit the
`narration` field of a scene, then re-run `./build_video.sh`.

The script is written to be spoken rather than read, and `[[slnc NNN]]`
markers insert a pause of NNN milliseconds where a person would draw
breath. They are instructions to `say`, not words: `make_subtitles.py`
strips them, so keep any new ones in that exact form or they will be read
out loud.

Keep `narration.md` in sync if you change the wording substantially — it is
the human-readable copy used for review.

Note that maths and method names are written out in words — "O of n" rather
than "O(n)", "add first" rather than "addFirst()". Keep that habit, or the
narration will mispronounce them.

**No version numbers.** The video names Java, JUnit, Gradle and Lombok, and
never a version of any of them — in the narration, on the slides, or in the
footer. A version number dates the video the moment the project is upgraded,
while nothing being taught changes.

## Publishing Notes

The video is encoded to YouTube's recommended settings already (1080p,
H.264, 30 fps, stereo AAC at 48 kHz), so it can be uploaded as-is.

**Upload `singly-linked-list-explained.mp4`, with `poster.png` as the
thumbnail and the `.srt` as the captions.** The `.m4a` and the build scripts
have no role on YouTube.

### Adding the subtitles

YouTube auto-generates captions, but they mis-hear method names like
`addFirst` and phrases like "tortoise and hare". Uploading
`singly-linked-list-explained.srt` gives exact wording and makes the video
searchable.

**During upload** — on the *Video elements* step, choose **Add subtitles**
→ **Upload file** → **With timing**, pick the `.srt`, then **Save**.

**After publishing** — YouTube Studio → **Subtitles** → select the video →
next to your language click **Add** → **Upload file** → **With timing** →
choose the `.srt` → **Publish**.

Set the video language (Details → *Show more* → Video language) to English
first, or the subtitle option may not appear.

Two further things that affect how well it plays for viewers:

- **Wait for HD processing.** YouTube serves a low-resolution version
  first; 1080p can take several extra minutes to appear. Code slides are
  unreadable at 360p, so do not share the link until 1080p is available in
  the quality menu.
- **Set the thumbnail.** Do not let YouTube auto-pick a frame — upload
  `poster.png`. It is the same image as the opening scene, drawn large and
  bright enough to stay readable at search-result size, and it carries both
  the topic and the author's name. In YouTube Studio: **Details** →
  **Thumbnail** → **Upload file**. (A custom thumbnail needs a verified
  channel; if the option is missing, verify the account first.)

Suggested description:

> A singly linked list from nothing: what the structure actually is, why it has
> no indexes, and what that one fact costs you on every single operation. We
> build it up in order of price — adding at the front is free, reading by
> position means walking, and removing from the back is expensive even when you
> know exactly where the last node is. Then the two classic two-pointer
> algorithms: reversing the list in place by turning every arrow round, and
> finding the middle in one pass with a slow cursor and a fast one. The whole
> thing is written in Java, with a full test suite and a live animation you can
> drive yourself, and the last third of the video is a tour of that animation
> running. No prior data-structures knowledge needed.

---

## The Animation Walkthrough

The second video is a different thing from the first. Where the teaching video
is a slide deck *about* the data structure, this one **is**
[`../docs/animation.html`](../docs/animation.html): every operation in the
sidebar, driven from its first step to its last, with the page's own step notes
read aloud. It is the page's narration toggle, in effect, turned on and
recorded — which headless Chrome cannot do for itself, so the build extracts
the text the page would speak and narrates it with the series voice instead.

It opens with a poster card and closes with the sign-off card, like every video
in the series.

### Output files

Written into `../docs`, beside the page they are about, and ignored by git:

| File | What it is |
| --- | --- |
| `../docs/singly-linked-list-animation.mp4` | The video — 1920×1080, H.264, 30 fps, stereo AAC. |
| `../docs/singly-linked-list-animation.srt` | Subtitles. The captions quote the animation's notes as written, not the spelled-out form the synthesiser is given. |
| `../docs/singly-linked-list-animation.png` | The opening poster, for the YouTube thumbnail. |

**Runtime:** 32 minutes 43 seconds — 230 scenes, of which 210 are single steps
of the animation. **Narration:** the same softened `Samantha` at a measured 150
words per minute.

### Source files

| File | Purpose |
| --- | --- |
| `anim_scenes.py` | The capture plan and the *authored* words only: the poster, the tour of the tool, one short introduction before each operation, the two reference panels and the sign-off. It deliberately contains none of the step commentary — that belongs to the page. |
| `capture_animation_steps.mjs` | Drives headless Chrome through every step of every operation and photographs each one, returning the text the page would have spoken. |
| `compose_frames.py` | Composites each captured band into a finished 1920×1080 frame, renders the poster, chapter and sign-off cards, and writes the scene list the rest of the build runs on. |
| `make_anim_subtitles.py` | The SRT, timed from the same per-scene narration the timeline is built from. |
| `build_animation_video.sh` | The pipeline: capture → composite → narrate → pace-correct → one joined, levelled track → one encode → poster and subtitles. |
| `build/walkthrough/` | Everything generated. (`build/anim/` belongs to the other video.) |

### Rebuilding

```bash
./build_animation_video.sh              # about 25 minutes end to end
SKIP_CAPTURE=1 ./build_animation_video.sh   # reuse build/walkthrough/shots
KEEP_INTERMEDIATE=1 ./build_animation_video.sh  # keep the per-scene WAVs
```

The capture is the slow half: a couple of hundred screenshots of a real
browser, one per step. `SKIP_CAPTURE=1` reuses them, which is what you want
when only the wording or the frame furniture has changed.

### Two things worth knowing before editing it

**The step words are not ours to write.** They come out of the page through its
own `speakable()`, and `compose_frames.speechify` only spells them out for the
synthesiser — `!=` becomes "is not equal to", `current.next` becomes "current
dot next". If a step reads badly in the video, fix the note in
`docs/animation.html`, where it also fixes the tool.

**Frame durations are laid out against a running clock.** Each frame is held
for exactly as long as its own narration, but the demuxer can only change
picture on a frame boundary. Rounding each of 230 scenes independently put the
picture nearly ten seconds ahead of the voice by the end of the first build, so
each duration now absorbs the previous one's rounding error.

### Publishing

Upload `../docs/singly-linked-list-animation.mp4` with
`../docs/singly-linked-list-animation.png` as the custom thumbnail and the
`.srt` as the captions — the same steps as for the teaching video above.

Suggested description:

> A singly linked list, running. This project ships a single-file animation you
> can open in any browser, and this video drives it: every operation in the
> sidebar — adding, reading, removing, and the classic two-pointer algorithms —
> one statement at a time, with the boxes and arrows redrawing and the real Java
> source highlighted alongside. Watch a node get spliced into the middle, watch
> the walk you have to do to delete from the end even though you know exactly
> where the last node is, and watch the fast cursor lap the slow one when the
> list loops back on itself. Then open the page yourself and press Step.

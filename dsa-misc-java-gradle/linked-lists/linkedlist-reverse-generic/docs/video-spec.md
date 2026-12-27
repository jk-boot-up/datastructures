# Teaching Video Specification

This is the specification the video in [`../video/`](../video/) is built to. It
describes *what the video must be*, not how to run the build — for the build
steps see [`../video/README.md`](../video/README.md).

It is a port of the specification written for the `static-factory-pattern`
project in the `jk-boot-up` repository, and it is deliberately kept in the same
shape so the two can be read against each other. Everything below describes
**this** project's video as it actually exists; the reference figures in §9 are
measured, not aspirational.

---

## 1. What gets produced

One build produces exactly four artefacts, all in `video/`:

| File | Format | Purpose |
| --- | --- | --- |
| `linkedlist-reverse-explained.mp4` | 1920×1080, H.264 High, 30 fps, yuv420p, AAC-LC 192 kbps stereo @ 48 kHz, `+faststart` | The video. Uploaded to YouTube as-is. |
| `linkedlist-reverse-explained.m4a` | AAC 192 kbps stereo | Audio-only, for revision on the move. |
| `linkedlist-reverse-explained.srt` | SubRip | Captions. Uploaded alongside the video. |
| `poster.png` | 1920×1080 PNG | The opening frame, used as the custom thumbnail. |

None of the four are committed. They are build output; the scripts that produce
them are what lives in git. This project's `.gitignore` therefore carries:

```
/video/*.mp4
/video/*.m4a
/video/*.srt
/video/poster.png
/video/build/
```

**Target runtime: 10–13 minutes.** Long enough to teach the idea from nothing,
short enough that a student finishes it. This project's video runs **20 minutes
47 seconds across twenty-four scenes**, which is over that range, and the
overrun is scope rather than pacing: the first five scenes are a short
introduction to the singly linked list, and the last third is a guided tour of
`docs/animation.html` running live.

Like every sibling video in this repository, **this one stays on the single
operation the project is named for.** The other operations the class ships —
`addFirst`, `addLast`, `insertAt`, `get`, `indexOf`, `contains`, the three
removals and `clear` — are not in the video at all. They are documented in the
project README and can be stepped through in the animation; putting them on
screen here buries `reverse()`. If the runtime ever has to come down further,
the animation tour (scenes 17–22) is the self-contained segment to cut, not the
introduction — the introduction is what makes the reversal make sense rather
than have to be memorised.

---

## 2. Source layout

Seven files, all in `video/`, and no others:

| File | Responsibility |
| --- | --- |
| `scenes.py` | The single source of truth: slide content *and* the narration spoken over it, in one `SCENES` list. |
| `make_slides.py` | Renders one 1920×1080 PNG per scene into `build/`. |
| `capture_animation.mjs` | Drives headless Chrome over the DevTools Protocol to screenshot `docs/animation.html` while it runs, one framed 1920×1080 PNG per `shot` scene. |
| `make_subtitles.py` | Writes the SRT, timed from the per-scene narration WAVs. |
| `build_video.sh` | The whole pipeline, one command, no arguments. |
| `narration.md` | The full spoken script, generated from `scenes.py`, for human review. |
| `README.md` | How to rebuild, what the options are, and how to publish. |

The rule behind this layout is that **slide and narration never live apart**. A
scene is a `dict` holding `key`, `kind`, `title`, `body` and `narration`
together, so it is impossible to reword the narration and forget the slide, or
the other way round. The `key` is `NN-name`, and it is what names the slide
PNG, the narration text file and the scene clip, so a build directory listing
reads as the running order.

---

## 3. The pipeline

`build_video.sh` runs seven stages and nothing else:

1. **Animation capture.** The `shot` scenes are written out as a shot list and
   `capture_animation.mjs` screenshots `docs/animation.html` in that state,
   into `build/anim/`. `SKIP_CAPTURE=1` reuses what is already there, which is
   what you want when only the narration has changed.
2. **Slides.** `make_slides.py` renders `build/<key>.png` per scene.
3. **Narration text.** Each scene's `narration` string is written to
   `build/<key>.txt`.
4. **Speech.** macOS `say` speaks each `.txt` to AIFF, which is cleaned (§7)
   into uncompressed 48 kHz stereo as `build/raw-<key>.wav`.
5. **Pace correction.** The build counts the words, measures how long the voice
   actually took, and time-stretches every scene by the shortfall, then pads
   each with a 0.9 s tail, giving `build/scene-<key>.wav` (§6).
6. **One track, one encode.** The scene WAVs are joined losslessly into a
   single PCM master, levelled once in two passes, and encoded against the
   slideshow in a single pass; a second lossless remux applies the two
   opening-frame fixes (§7). The audio-only version and `poster.png` are lifted
   out here.
7. **Subtitles.** `make_subtitles.py` measures the scene WAVs and writes the
   SRT.

**Audio is never encoded per scene.** That is a correctness requirement, not a
preference — see §7.

Intermediates are deleted afterwards unless `KEEP_INTERMEDIATE=1` is set. The
slide PNGs are kept.

**Requirements:** macOS (for `say`), `ffmpeg`, Node 18 or newer and Google
Chrome (for the animation capture — no npm packages are installed), and
Python 3 with `pillow` and `matplotlib`. `matplotlib` is a dependency only for
the DejaVu TTFs it bundles, which is what makes the slides render identically
on any machine without a font install.

---

## 4. The slide system

Canvas is 1920×1080 throughout. Background `#0F172A`, with an accent rule
across the top eight pixels.

### Palette

| Role | Hex | Used for |
| --- | --- | --- |
| `BG` | `#0F172A` | Slide background |
| `PANEL` | `#1E293B` | Code panels and the node boxes |
| `TEXT` | `#E2E8F0` | Body text and node values |
| `MUTED` | `#94A3B8` | Footers, secondary lines, un-flipped arrows |
| `ACCENT` | `#A78BFA` | Top rule, headings, the outline of a highlighted slice |
| `SLOW` | `#38BDF8` | Pointer markers drawn **above** the row; the byline pill |
| `FAST` | `#FBBF24` | Pointer markers drawn **below** the row; the poster eyebrow |
| `PINK` | `#F472B6` | Emphasis and the callout note under a diagram |
| `RED` | `#F87171` | The wrong way, struck through |
| `GREEN` | `#34D399` | The right way, and work already done |
| `LINE` | `#475569` | Rules and outlines |

Colour carries meaning and must stay consistent. Two rules matter more than the
rest here: red is always the approach being rejected and green is always the
one being taught, and **a green arrow in a diagram always means an arrow that
has already been flipped** — that is the single visual idea the whole video
turns on, and it is why the poster itself is drawn with green arrows running
right to left.

Pointer markers are split above and below the row on purpose. Two pointers
frequently sit on the same node during a reversal, and stacking them on one
side makes the labels collide.

### Scene kinds

A scene declares a `kind`, and `make_slides.py` dispatches on it. The set is
deliberately small — a new kind should only be added when an existing one
genuinely cannot carry the idea.

| `kind` | Renders |
| --- | --- |
| `poster` | The title card and thumbnail (§5) |
| `outro` | The sign-off card (§5) |
| `title` | Centred statement, for a closing takeaway |
| `bullets` | A list, with `✓`/`✗` lines auto-coloured green/red |
| `quote` | A definition, against a vertical accent bar |
| `code` | A monospaced panel, auto-fitted, with syntax colouring by line prefix |
| `console` | Real terminal output in a darker panel |
| `list` | One or more linked lists drawn as boxes and arrows |
| `shot` | A screenshot of `docs/animation.html` running, under the video's own top rule and footer |

`list` is where the teaching happens. A row declares `values`, an optional
`label`, and any of `above` / `below` (pointer markers), `back` (nodes whose
arrow has been flipped), `nulled` (nodes whose `next` is now null) and
`highlight` (the slice being worked on). A single row is drawn full size; a
multi-row trace is scaled to 0.7, and a four-row one to 0.55, so one row's
lower labels cannot reach into the next row's upper ones. A long row label
reserves its own measured width, so the chain is pushed right rather than drawn
over the label.

`back` and `nulled` are not interchangeable and must not both be set on a node
that has just been flipped: `back` draws the green arrow to the previous node,
while `nulled` prints `∅` in the node's pointer half. A node whose arrow now
points backwards has a destination, so it takes `back` alone. Only the original
head — which really does end up with a null `next` — takes `nulled`.

A `shot` scene declares which operation the animation should be showing, which
step of it, and which part of the page to frame — the whole tool, the controls,
the diagram, the code panel or the pointers table. Nothing is drawn by hand:
the frame is the real page, rendered by Chrome at output resolution so the
tool's own type stays sharp. Two things are patched out before every capture,
because they are page furniture rather than teaching: the step note's
`line NNN` prefix and the `SinglyLinkedList.java:NNN` suffixes in the header
links. The gutter numbers inside the code listing stay, since they are part of
showing source code rather than a number read at the audience.

Two hard rules for `code` and `console` scenes:

- **Code on a slide must match the real source file.** Condensing is allowed —
  dropping Javadoc, eliding a body with `...` — but not paraphrasing. If the
  source says `Node<T> nextHop = current.next;`, the slide does not say
  `nextHop = current.next;`.
- **Console output must be real.** Run `./gradlew run -q`, paste what it
  printed. Never invent plausible output.

**No technology version numbers, anywhere.** The video names the technologies —
Java, JUnit, Gradle, Lombok — and never a version of any of them. That covers
the narration, the slide bodies, the persistent footer and the published video
description alike. A version number dates the video the moment the project is
upgraded, while nothing being taught changes.

Text must be legible at 360p, because YouTube serves a low-resolution version
first: body text no smaller than 40 px, and code auto-fitted rather than
allowed to overflow. `title`, `poster` and `outro` carry no page footer; every
other kind shows `<n> / <total>` bottom-left and `Generic Linked List  ·  Java`
bottom-right.

---

## 5. Branding

Every video opens and closes with the same two cards.

**The poster (scene 1)** is the title card and the YouTube thumbnail in one, so
it is designed to survive being shrunk to about 320 px wide in a search result:
a vertical gradient wash, an eyebrow line in amber reading
`DATA STRUCTURES - JAVA`, the topic set in 120 px across two lines
(`REVERSE A` / `LINKED LIST`), and one drawn idea — three nodes with `head` on
the *right* and every arrow running green, right to left, into `null` —
wrapped in a single outlined box with the tagline *Same nodes. Every arrow
flipped.*, so the tagline reads as part of the picture rather than as a
floating caption.

The author credit sits in a pill at **bottom left**, at (110, 896). That
position is not arbitrary: it aligns with the eyebrow, title and rule above it,
and it stays clear of YouTube's own furniture — the duration badge sits bottom
right, and the watched-progress bar covers the last forty pixels of height.

The narration of scene 1 credits the author out loud: *"This one is written and
presented by Jayasekhar Konduru."*

**The outro (final scene)** is the same gradient reversed, the title, three
outlined buttons reading LIKE / SUBSCRIBE / SHARE, two short lines pointing at
the repository, and the byline pill centred at the foot. Its narration asks for
the like and the subscribe explicitly, invites a comment, and signs off by
name.

---

## 6. Narration

**Voice: `Samantha`, US English, female. Pace: a measured 150 words per
minute.**

The word "measured" is doing real work there. `say -r` is not a literal
words-per-minute setting: it is quantised into a few buckets and its range is
compressed. On this narration, `-r 165` delivers about 187 real words per
minute, `-r 110` and `-r 130` land in the same bucket at about 170, and
anything at or below `-r 70` bottoms out around 146. Asking for a slower number
therefore does close to nothing, which is how two successive "slow it down"
builds shipped at nearly the same pace.

So the pace is set in two parts, both `build_video.sh` environment variables:

| Variable | Default | Meaning |
| --- | --- | --- |
| `NATIVE_RATE` | `70` | The `say -r` bucket. The slowest one, so the least correction is needed. |
| `TARGET_WPM` | `150` | The pace actually delivered. |

Stage 4b counts the words in `SCENES`, measures how long the voice took, and
time-stretches by exactly the shortfall — two chained `atempo` stages rather
than one strong one, because each stage stays nearer 1.0 and softens the sound
less. The measurement is redone on every build, so the pace stays correct if
the script is reworded or the voice changed. Changing `TARGET_WPM` is the only
supported way to change the pace; a different voice is for experimenting, not
for shipping.

**A slower pace costs runtime, and that is the accepted trade.** Comfort for a
first-time listener wins; if a video ever needs to be shortened, cut scenes
rather than speed the narration back up.

The register is *spoken, not read*. Contractions, short sentences, the odd
aside, and a willingness to say the same thing twice in different words. It
must not sound auto-generated, which in practice means writing sentences a
person would actually say out loud and then reading them back.

Four conventions the script must follow:

- **Pauses are explicit.** `[[slnc NNN]]` inserts NNN milliseconds of silence
  where a person would draw breath — typically 300–400 ms between thoughts,
  500 ms at the end of a trace step. These are instructions to `say`, not
  words, and `make_subtitles.py` strips them before writing captions.
- **Maths, symbols and identifiers are spelled out.** "O of n", not "O(n)".
  "add first", not "addFirst()". "next hop", not "nextHop". The synthesiser
  mispronounces the written forms.
- **No references the video cannot show.** No line numbers, spoken or written,
  no "as we saw in chapter three", no pointing at anything off-screen. The
  audience is a student meeting the topic for the first time.
- **The costs are always justified, never asserted.** Every complexity claim in
  the script is followed by the reason for it, and the reason is always the
  same one: whether the node had to be found first. Scene 3 states that rule
  and scene 15 collects the results of it.

`narration.md` is regenerated from `scenes.py` whenever the wording changes
substantially. It is the review copy, never the source.

---

## 7. Audio and container correctness

These are the things that go silently wrong, so each is specified and each is
verified after every build.

### The audio is one continuous stream until the final encode

An AAC encoder needs a few hundred samples of priming before it can emit its
first frame, so encoding a clip per scene leaves a small hole at the head of
every clip. Concatenating twenty-four of those puts twenty-four holes in the
finished track, one per scene, at exactly the moments the slide changes — the
room tone stops dead and restarts.

Levelling has the same shape of problem: normalising each scene on its own
gives each one its own gain, so the noise floor steps up and down from scene to
scene.

The rule, therefore: **narration stays uncompressed PCM from `say` all the way
to the single final encode.** Scenes are joined losslessly, `loudnorm` runs
once over the joined track in two passes with `linear=true`, and AAC is
produced exactly once. There is then only one priming gap in the file, at time
zero, where nothing is playing.

A related trap sits in the video half of that encode. The concat demuxer
ignores the duration of its last entry, so the final slide has to be listed
twice for it to appear at all — but the repeat then runs for a whole extra
scene, and `-shortest` does not reliably trim it. Pin the output length with
`-t` set to the master audio's duration instead; without it a build ends with
half a minute of silence.

### The narration is cleaned before encoding

Every voice macOS ships by default is the compact 22 kHz tier, and resampling
that straight to the 48 kHz the AAC track needs leaves an audible hiss. macOS
also ships exactly one Samantha, so the "soft" character asked for here comes
entirely from EQ. The filter chain is:

```
aresample=48000:filter_size=256:cutoff=0.98,
highpass=f=85,
afftdn=nr=14:nf=-45,
equalizer=f=3000:t=q:w=1.2:g=1.2,
equalizer=f=7000:t=q:w=1.4:g=-3.5,
treble=f=6000:g=-2,
lowpass=f=10500
```

A long resampler so the upsampling adds no grit; a high-pass below the voice; a
spectral denoise, which is what actually removes the hiss; a small lift at
3 kHz where consonants live; a dip at 7 kHz where sibilance sits and a high
shelf pulling the top down, which together are the "soft" part; and a low-pass
hiding the empty band a 22 kHz source cannot fill. Levelling is deliberately
absent from this chain: it belongs to the joined track, above.

An Enhanced or Premium voice samples at 44.1 kHz and would sound better still,
but it is a manual download (**System Settings → Accessibility → Spoken Content
→ System Voice → Manage Voices**). The chain stays regardless.

### The first frame must be the poster

Three settings, all necessary:

| Setting | Why |
| --- | --- |
| `-bf 0` | B-frames save nothing on a static slide and push the video track's first timestamp past the audio's, so players show black at 0:00. |
| `-ignore_editlist 1` on the remux | Drops the edit list created by the AAC encoder's priming delay, which otherwise starts video 21 ms after audio. |
| `-movflags +faststart` | Moves the `moov` atom to the front. Without it the index sits behind sixty-odd megabytes of video and the player has nothing to draw until it has read the lot. |

---

## 8. Subtitles

Cues are timed from the **encoded scene clips**, not from the raw narration
audio. The clips run marginally longer than the speech they contain because of
encoder frame alignment, and timing against the raw audio lets that difference
accumulate into tens of seconds of caption drift by the end.

Each scene's narration is stripped of `[[slnc]]` markers, split at sentence
boundaries into cues of at most **84 characters**, and spread across that
scene's measured duration less a **0.9 s** tail that matches the `apad` in the
build. `make_subtitles.py` therefore has to run while the per-scene clips still
exist, which is why it is a build stage and not a separate script.

---

## 9. Verification

A build is not finished until it has been measured. Assertions about the output
do not count; these commands do.

```bash
cd video
F=linkedlist-reverse-explained.mp4

# Both streams must start at 0.000000
ffprobe -v error -show_entries stream=codec_type,start_time -of csv=p=0 "$F"

# moov must be near the front — expect an offset of 36
head -c 300000 "$F" | grep -abo moov | head -1

# Loudness: expect about -16 LUFS integrated and a true peak a few dB down
ffmpeg -v info -i "$F" -af ebur128=peak=true -f null - 2>&1 | grep -A 20 Summary

# No speech commands may leak into the captions — expect 0
grep -c '\[\[' linkedlist-reverse-explained.srt

# Look at the first and last frames. Actually look at them.
ffmpeg -v error -ss 0      -i "$F" -frames:v 1 build/f0.png    -y
ffmpeg -v error -sseof -2  -i "$F" -frames:v 1 build/flast.png -y
```

Reference figures for this project, measured on the current build: 1247.13 s
runtime (audio 1247.13 s), 42,806,009 bytes, 267 cues and no `[[` markers in
the SRT, both streams at 0.000000, `moov` at 36, integrated loudness −16.0 LUFS
with LRA 2.3, true peak −4.0 dBFS, largest gap between decoded audio frames one
microsecond over 58,460 frames, video 1920×1080 at 30 fps, audio AAC 48 kHz
stereo.

Slides should also be rendered and looked at *before* committing to a
twenty-minute encode — `python3 make_slides.py build` on its own is cheap, and the
multi-row `list` traces in particular tend to collide, or to contradict
themselves, in ways only the eye catches.

---

## 10. Publishing

The encode already matches YouTube's recommended settings, so the mp4 uploads
unchanged. Upload `poster.png` as the custom thumbnail rather than letting
YouTube auto-pick a frame, and upload the `.srt` as captions — the
auto-generated ones mis-hear method names. Set the video language to English
first, or the subtitle option may not appear. Wait for 1080p processing to
finish before sharing the link; code slides are unreadable at 360p.

[`../video/README.md`](../video/README.md) carries the click-by-click
instructions and a ready-made video description. The project's own
[`README.md`](../README.md) carries the timestamp table, read off the finished
build.

---

## 11. This project's scenes

Twenty-four scenes, 20 minutes 47 seconds.

| # | Starts | Kind | Scene |
| --- | --- | --- | --- |
| 1 | 00:00 | poster | Reverse a Linked List |
| 2 | 00:47 | list | What a Linked Structure Actually Is |
| 3 | 01:56 | quote | One Fact Explains Everything |
| 4 | 02:52 | bullets | Against the Array You Already Know |
| 5 | 03:54 | code | A Node, in Real Code |
| 6 | 05:02 | code | And the List Is Three Fields |
| 7 | 05:42 | list | What Reversing Actually Means |
| 8 | 06:39 | list | One Flip, and the Problem With It |
| 9 | 07:36 | list | The Loop, One Step at a Time |
| 10 | 08:34 | list | And It Finishes Itself |
| 11 | 09:30 | code | The Whole Algorithm |
| 12 | 10:38 | quote | Don't Forget the Tail |
| 13 | 11:41 | code | The Same Thing, Recursively |
| 14 | 12:49 | code | When You Need the Original Back |
| 15 | 13:45 | bullets | Why the Class Is Generic |
| 16 | 14:36 | console | It Runs |
| 17 | 15:14 | shot | The Animation, Running |
| 18 | 15:57 | shot | Driving It |
| 19 | 16:37 | shot | The Flip, Live |
| 20 | 17:15 | shot | The Code, in Step |
| 21 | 17:48 | shot | The Pointers, Written Down |
| 22 | 18:19 | shot | Go and Break It |
| 23 | 19:07 | bullets | What to Take Away |
| 24 | 20:14 | outro | Thanks for Watching |

The shape is worth copying, because it is what makes the video teachable:
**describe the structure → state the one fact everything follows from →
contrast it with the structure the student already knows → show the two classes
that implement it → specify the reversal as a picture → show the naive version
failing → trace the fix → read the real code → name the bug the textbook
version has → show the alternatives and what they cost → run it → tour the live
tool → one slide to keep.**

Scenes 2 to 6 are the introduction to the structure and nothing more, and they
earn their five minutes: the reversal is a rewiring of arrows, so the student
has to know what an arrow *is* before the algorithm can be anything but
memorised. Scene 7 onwards is the reversal, and only the reversal.

The six `shot` scenes hang off the end of that line rather than interrupting
it: by the time the tour of `docs/animation.html` starts, the student already
knows what they are looking at, so the tour can be about *driving the tool*
rather than about the algorithm. A student who stops halfway has still learned
something useful at every point along that line.

---

## 12. Porting this to a new project

1. Copy `make_slides.py`, `make_subtitles.py`, `capture_animation.mjs` and
   `build_video.sh` into the new project's `video/`.
2. Rename the three `OUT_*` values in `build_video.sh` and the default output
   name in `make_subtitles.py`.
3. Change the footer label in `make_slides.py`, the poster's two title lines
   and its drawn idea and tagline, and the syntax-colouring rules for the
   identifiers the new topic actually uses.
4. Read the real source. Run the real demo and keep its output.
5. Write `scenes.py`, following the shape in §11 and scoped to whatever the
   video is actually meant to cover.
6. `python3 make_slides.py build`, and look at every slide.
7. `./build_video.sh`, then run every check in §9.
8. Generate `narration.md`, write `video/README.md`, and update the project's
   own README with the video link and a timestamp table.
9. Add the `/video/*` block from §1 to `.gitignore`.

# Teaching Video Specification

This is the specification the video in [`../videos/`](../videos/) is built to.
It describes *what the video must be*, not how to run the build — for the build
steps see [`../videos/README.md`](../videos/README.md).

It is a port of the specification written for the `static-factory-pattern`
project in the `jk-boot-up` repository, by way of the `linkedlist-reverse-between`
project in this one, and it is deliberately kept in the same shape so the three
can be read against each other. Everything below describes **this** project's
video as it actually exists; the reference figures in §9 are measured, not
aspirational.

---

## 1. What gets produced

One build produces exactly four artefacts, all in `videos/`:

| File | Format | Purpose |
| --- | --- | --- |
| `singly-linked-list-explained.mp4` | 1920×1080, H.264 High, 30 fps, yuv420p, AAC-LC 192 kbps stereo @ 48 kHz, `+faststart` | The video. Uploaded to YouTube as-is. |
| `singly-linked-list-explained.m4a` | AAC 192 kbps stereo | Audio-only, for revision on the move. |
| `singly-linked-list-explained.srt` | SubRip | Captions. Uploaded alongside the video. |
| `poster.png` | 1920×1080 PNG | The opening frame, used as the custom thumbnail. |

None of the four are committed. They are build output; the scripts that produce
them are what lives in git. This project's `.gitignore` therefore carries:

```
/videos/*.mp4
/videos/*.m4a
/videos/*.srt
/videos/poster.png
/videos/build/
/videos/previous/
```

Note the folder name: this project's videos live in `videos/`, a sibling of
`docs/`, not inside it and not in a folder called `video/`. Superseded builds
are moved to `videos/previous/` rather than overwritten.

**Target runtime: 10–13 minutes.** Long enough to teach the idea from nothing,
short enough that a student finishes it. This project's video runs **24 minutes 32 seconds
across thirty-one scenes** — well past the upper end of the range, for three
reasons: this video covers a whole data structure rather than a single
algorithm, the narration is delivered at a measured 150 wpm (§6), and the last
third is a guided tour of `docs/animation.html` actually running (§4). That
segment is a self-contained eight scenes, so it is the obvious thing to cut if
the runtime ever has to come back inside the target.

---

## 2. Source layout

Six build files plus the two documents, all in `videos/`, and no others:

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
| `ACCENT` | `#A78BFA` | Top rule, headings, the outline of a highlighted node |
| `SLOW` | `#38BDF8` | Pointer markers drawn **above** the row; the byline pill |
| `FAST` | `#FBBF24` | Pointer markers drawn **below** the row; the poster eyebrow |
| `PINK` | `#F472B6` | Emphasis and the callout note under a diagram |
| `RED` | `#F87171` | The wrong way, or the cost being warned about |
| `GREEN` | `#34D399` | The right way, and work already done |
| `LINE` | `#475569` | Rules and outlines |

Colour carries meaning and must stay consistent. Two rules matter more than the
rest here: red is always the approach being rejected and green is always the
one being taught, and **a green arrow in a diagram always means an arrow that
has already been flipped** — which is what makes the reversal scenes readable
at a glance.

Pointer markers are split above and below the row on purpose. Two pointers
frequently sit on the same node — `slow` and `fast` at the start of the
middle-finding walk, `previous` and `current` throughout a reversal — and
stacking them on one side makes the labels collide.

### Scene kinds

A scene declares a `kind`, and `make_slides.py` dispatches on it. The set is
deliberately small — a new kind should only be added when an existing one
genuinely cannot carry the idea.

| `kind` | Renders |
| --- | --- |
| `poster` | The title card and thumbnail (§5) |
| `outro` | The sign-off card (§5) |
| `title` | Centred statement, for a closing takeaway |
| `bullets` | A list, with `✓`/`✗` lines auto-coloured green/red, auto-fitted |
| `quote` | A definition, against a vertical accent bar |
| `code` | A monospaced panel, auto-fitted, with syntax colouring by line prefix |
| `console` | Real terminal output in a darker panel |
| `list` | One or more linked lists drawn as boxes and arrows |
| `shot` | A screenshot of `docs/animation.html` running, under the video's own top rule and footer |

`list` is this project's replacement for the generic `diagram` kind, and it is
where the teaching happens. A row declares `values`, an optional `label`, and
any of `above` / `below` (pointer markers), `back` (nodes whose arrow has been
flipped), `nulled` (nodes whose `next` is now null) and `highlight` (the node
being worked on). A single row is drawn full size; a trace of two or three rows
is scaled to 0.7 so one row's lower labels cannot reach into the next row's
upper ones, and a four-row trace to 0.55 so the block fits between the title
rule and the footer at all. A row label reserves its own width, so a long label
never has the chain drawn over it.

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
  source says `Node<T> fresh = new Node<>(value, head);`, the slide does not
  say `fresh = new Node(value, head);`.
- **Console output must be real.** Run `./gradlew demo`, paste what it printed.
  Never invent plausible output — including the timings in the ArrayList
  comparison, which are whatever this machine actually measured.

**No technology version numbers, anywhere.** The video names the technologies —
Java, JUnit, Gradle, Lombok — and never a version of any of them. That covers
the narration, the slide bodies and the persistent footer alike, which reads
`Singly Linked List  ·  Java`. A version number dates the video the moment the
project is upgraded, while nothing being taught changes.

Text must be legible at 360p, because YouTube serves a low-resolution version
first: body text no smaller than 40 px where the line count allows, code
auto-fitted rather than allowed to overflow. `title`, `poster` and `outro`
carry no page footer; every other kind shows `<n> / <total>` bottom-left and
`Singly Linked List  ·  Java` bottom-right.

---

## 5. Branding

Every video opens and closes with the same two cards.

**The poster (scene 1)** is the title card and the YouTube thumbnail in one, so
it is designed to survive being shrunk to about 320 px wide in a search result:
a vertical gradient wash, an eyebrow line in amber reading
`DATA STRUCTURES - JAVA`, the topic set in 120 px across two lines
(`SINGLY` / `LINKED LIST`), and one drawn chain —
`head → [A|•] → [B|•] → [C|•] → null` — wrapped in a single outlined box with
the tagline *No indexes. Just arrows.*, so the tagline reads as part of the
idea rather than as a floating caption.

The author credit sits in a pill at **bottom left**, at (110, 896). That
position is not arbitrary: it aligns with the eyebrow, title and rule above it,
and it stays clear of YouTube's own furniture — the duration badge sits bottom
right, and the watched-progress bar covers the last forty pixels of height.

The narration of scene 1 credits the author out loud: *"This one is written and
presented by Jayasekhar Konduru."*

**The outro (final scene)** is the same gradient reversed, the title, three
outlined buttons reading LIKE / SUBSCRIBE / SHARE, two short lines pointing at
the repository, and the byline pill centred at the foot. Its narration asks for
the like and the subscribe explicitly, invites a comment suggesting the next
topic, and signs off by name.

---

## 6. Narration

**Voice: `Samantha`, US English, female, softened. Pace: a measured 150 words
per minute.**

macOS ships exactly one Samantha, so "soft" is not a voice selection — it is
done in the cleanup chain (§7): the consonant lift at 3 kHz is halved, a dip is
taken at 7 kHz where sibilance sits, and a high shelf takes the top down. The
result is the same voice with the edge off. An Enhanced or Premium Samantha,
if one is ever installed, would be softer still at source.

The word "measured" is doing real work in the pace. `say -r` is not a literal
words-per-minute setting: it is quantised into a few buckets and its range is
compressed. On this narration, `-r 165` delivers about 187 real words per
minute, `-r 110` and `-r 130` land in the same bucket at about 170, and
anything at or below `-r 70` bottoms out around 146. Asking for a slower number
therefore does close to nothing.

So the pace is set in two parts, both `build_video.sh` environment variables:

| Variable | Default | Meaning |
| --- | --- | --- |
| `NATIVE_RATE` | `70` | The `say -r` bucket. The slowest one, so the least correction is needed. |
| `TARGET_WPM` | `150` | The pace actually delivered. |

Stage 5 counts the words in `SCENES`, measures how long the voice took, and
time-stretches by exactly the shortfall — two chained `atempo` stages rather
than one strong one, because each stage stays nearer 1.0 and softens the sound
less. The measurement is redone on every build, so the pace stays correct if
the script is reworded or the voice changed. Changing `TARGET_WPM` is the only
supported way to change the pace; a different voice is for experimenting, not
for shipping.

**A slower pace costs runtime, and that is the accepted trade.** At a true
150 wpm this project's video runs well past the 10–13 minute target in §1.
Comfort for a first-time listener wins; if a video ever needs to be shortened,
cut scenes rather than speed the narration back up.

The register is *spoken, not read*. Contractions, short sentences, the odd
aside, and a willingness to say the same thing twice in different words. It
must not sound auto-generated, which in practice means writing sentences a
person would actually say out loud and then reading them back.

Five conventions the script must follow:

- **Open with the structure itself.** The first teaching scene explains, in
  plain language and before any code, what a singly linked list *is*: separate
  node objects, each holding a value and one arrow to the next, and a `head`
  reference that is the only way in. A student meeting the topic for the first
  time gets the shape before any operation on it.
- **Pauses are explicit.** `[[slnc NNN]]` inserts NNN milliseconds of silence
  where a person would draw breath — typically 300–400 ms between thoughts.
  These are instructions to `say`, not words, and `make_subtitles.py` strips
  them before writing captions.
- **Maths, symbols and identifiers are spelled out.** "O of n", not "O(n)".
  "add first", not "addFirst()". "find middle", not "findMiddle". The
  synthesiser mispronounces the written forms.
- **No references the video cannot show.** No line numbers, spoken or written,
  no numbered chapters, no "as we saw earlier", no pointing at anything
  off-screen.
- **No version numbers, spoken or shown.** See §4. "Java", never "Java 21";
  "JUnit", never "JUnit 5".

`narration.md` is regenerated from `scenes.py` whenever the wording changes
substantially. It is the review copy, never the source.

---

## 7. Audio and container correctness

These are the things that go silently wrong, so each is specified and each is
verified after every build.

### The audio is one continuous stream until the final encode

An AAC encoder needs a few hundred samples of priming before it can emit its
first frame, so encoding a clip per scene leaves a small hole at the head of
every clip. Concatenating thirty-one of those puts thirty-one holes in the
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
that straight to the 48 kHz the AAC track needs leaves an audible hiss. The
filter chain is:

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
spectral denoise, which is what actually removes the hiss; then the three
stages that make the voice soft — a *small* lift at 3 kHz where consonants
live, a dip at 7 kHz where sibilance does, and a shelf pulling the top down —
and a low-pass hiding the empty band a 22 kHz source cannot fill. Levelling is
deliberately absent from this chain: it belongs to the joined track, above.

### The first frame must be the poster

Three settings, all necessary:

| Setting | Why |
| --- | --- |
| `-bf 0` | B-frames save nothing on a static slide and push the video track's first timestamp past the audio's, so players show black at 0:00. |
| `-ignore_editlist 1` on the remux | Drops the edit list created by the AAC encoder's priming delay, which otherwise starts video 21 ms after audio. |
| `-movflags +faststart` | Moves the `moov` atom to the front. Without it the index sits behind twenty-odd megabytes of video and the player has nothing to draw until it has read the lot. |

---

## 8. Subtitles

Cues are timed from the **encoded scene clips**, not from the raw narration
audio. The clips run marginally longer than the speech they contain because of
encoder frame alignment, and timing against the raw audio lets that difference
accumulate into tens of seconds of caption drift by the end.

Each scene's narration is stripped of `[[slnc]]` markers, split at sentence
boundaries into cues of at most **84 characters**, and spread across that
scene's measured duration less a **0.9 s** tail that matches the `apad` in the
build.

---

## 9. Verification

A build is not finished until it has been measured. Assertions about the output
do not count; these commands do.

```bash
cd videos
F=singly-linked-list-explained.mp4

# Both streams must start at 0.000000
ffprobe -v error -show_entries stream=codec_type,start_time -of csv=p=0 "$F"

# moov must be near the front — expect an offset of 36
head -c 300000 "$F" | grep -abo moov | head -1

# Integrated loudness, range and true peak
ffmpeg -v info -i "$F" -af ebur128=peak=true -f null - 2>&1 | grep -A 12 "Summary:"

# No speech commands may leak into the captions — expect 0
grep -c '\[\[' singly-linked-list-explained.srt

# Look at the first and last frames. Actually look at them.
ffmpeg -v error -ss 0      -i "$F" -frames:v 1 build/f0.png    -y
ffmpeg -v error -sseof -2  -i "$F" -frames:v 1 build/flast.png -y
```

Reference figures for this project, measured on the current build: 1472.59 s
runtime (video 1472.57 s, audio 1472.59 s), 49,881,115 bytes, 310 cues and no
`[[` markers in the SRT, both streams at 0.000000, `moov` at 36, integrated
loudness −16.0 LUFS with LRA 2.5, true peak −3.9 dBFS, largest gap between
decoded audio frames one microsecond over 69,028 frames, video 1920×1080 at
30 fps, audio AAC 48 kHz stereo.

Slides should also be rendered and looked at *before* committing to a
half-hour encode — `python3 make_slides.py build` on its own is cheap, and the
multi-row `list` traces and the long `bullets` lists in particular tend to
collide or overflow in ways only the eye catches.

---

## 10. Publishing

The encode already matches YouTube's recommended settings, so the mp4 uploads
unchanged. Upload `poster.png` as the custom thumbnail rather than letting
YouTube auto-pick a frame, and upload the `.srt` as captions — the
auto-generated ones mis-hear method names. Set the video language to English
first, or the subtitle option may not appear. Wait for 1080p processing to
finish before sharing the link; code slides are unreadable at 360p.

[`../videos/README.md`](../videos/README.md) carries the click-by-click
instructions and a ready-made video description. The project's own
[`README.md`](../README.md) carries the timestamp table, read off the finished
SRT.

---

## 11. This project's scenes

Thirty-one scenes, 24 minutes 32 seconds. Start times are measured from the
finished scene audio.

| # | Starts | Kind | Scene |
| --- | --- | --- | --- |
| 1 | 00:00 | poster | Singly Linked List |
| 2 | 00:34 | list | What a Linked List Actually Is |
| 3 | 01:33 | quote | One Fact Explains Everything |
| 4 | 02:23 | bullets | Against the Array You Already Know |
| 5 | 03:24 | code | The Node, in Code |
| 6 | 04:01 | code | The List, in Code |
| 7 | 04:50 | list | Adding at the Front |
| 8 | 05:36 | code | addFirst, and the Empty-List Case |
| 9 | 06:24 | code | addLast, and What the Tail Cache Buys |
| 10 | 07:10 | list | Reading by Position Means Walking |
| 11 | 08:11 | list | Removing From the Front Is Free |
| 12 | 08:52 | list | Removing From the Back Is Not Cheap |
| 13 | 10:00 | code | Editing In Place: previous and current |
| 14 | 11:02 | list | Reversing In Place |
| 15 | 12:17 | code | reverse(), in Four Statements |
| 16 | 13:13 | list | Two Cursors at Different Speeds |
| 17 | 14:15 | bullets | Same Trick, Two More Answers |
| 18 | 15:32 | bullets | What Everything Costs |
| 19 | 16:39 | code | Why the Class Is Generic |
| 20 | 17:26 | console | Running It |
| 21 | 18:10 | console | Measured, Not Asserted |
| 22 | 19:01 | shot | The Animation, Running |
| 23 | 19:44 | shot | Driving It |
| 24 | 20:26 | shot | Adding at the Front, Live |
| 25 | 20:54 | shot | Watching the Walk |
| 26 | 21:21 | shot | Why the Back Is Expensive |
| 27 | 21:52 | shot | The Flip, Step by Step |
| 28 | 22:24 | shot | The Tortoise and the Hare, Live |
| 29 | 22:54 | shot | Go and Break It |
| 30 | 23:26 | quote | Three Sentences to Keep |
| 31 | 24:05 | outro | Thanks for Watching |

The shape is worth copying, because it is what makes the video teachable:
**describe the structure from nothing → state the one fact everything follows
from → compare it with the array the student already knows → show the node and
the list in code → walk the operations in cost order, cheapest first → do the
two classic algorithms → total up what everything costs → run it → measure it →
tour the live tool → one card to keep.** The eight `shot` scenes hang off the
end of that line rather than interrupting it: by the time the tour of the live
animation starts, the student already knows what they are looking at, so the
tour can be about *driving the tool* rather than about the structure. A student
who stops halfway has still learned something useful at every point along that
line.

The departure from the source specification is that this video teaches a *data
structure* rather than a single algorithm, so it has no one technique to build
to. The ordering does the work instead: every operation is introduced by what
it costs, so that by the time the cost table arrives the student has already
seen why each row says what it says.

---

## 12. Porting this to a new project

1. Copy `make_slides.py`, `make_subtitles.py`, `capture_animation.mjs` and
   `build_video.sh` into the new project's video folder.
2. Rename the three `OUT_*` values in `build_video.sh` and the default output
   name in `make_subtitles.py`.
3. Change the footer label in `make_slides.py`, the poster's two title lines,
   its drawing and its tagline, and the syntax-colouring rules for the
   identifiers the new topic actually uses.
4. Read the real source. Run the real demo and keep its output.
5. Write `scenes.py` — following the shape in §11.
6. `python3 make_slides.py build`, and look at every slide.
7. `./build_video.sh`, then run every check in §9.
8. Generate `narration.md`, write the video folder's `README.md`, and update
   the project's own README with the video link and a timestamp table read off
   the finished SRT.
9. Add the ignore block from §1 to `.gitignore`.

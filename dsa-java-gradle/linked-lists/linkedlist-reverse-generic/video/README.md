# Reverse a Generic Linked List — Teaching Video

A narrated, slide-based video on one algorithm. It opens with a short
introduction to the singly linked list — what a node is, why there are no
indexes, and how that compares with the array list you already use — and then
spends the rest of its length on the reversal: traced arrow by arrow, in the
loop, in the recursion, and in a copy. The last third is a guided tour of this
project's animation running live. Aimed at beginners with no prior
data-structures knowledge.

## Output Files

| File | What it is |
| --- | --- |
| `linkedlist-reverse-explained.mp4` | The video — 1920×1080, H.264, 30 fps, stereo AAC. Upload-ready for YouTube. |
| `linkedlist-reverse-explained.m4a` | Audio-only version, for listening on the move or for revision. |
| `linkedlist-reverse-explained.srt` | Subtitles, timed from the per-scene narration. Upload alongside the video for accurate captions. |
| `poster.png` | The opening title card, 1920×1080. Upload it as the video's custom thumbnail. |

**Runtime:** 20 minutes 47 seconds.
**Narration:** female voice (macOS `Samantha`, US English), softened, at a
measured 150 words per minute.

None of the four are committed — they are build output. Run
`./build_video.sh` to produce them. The superseded earlier build lives in
`previous/`.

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
| 1 | Reverse a Linked List | Title card, author credit, and the thumbnail |
| 2 | What a Linked Structure Actually Is | Separate node objects, one arrow each, and `head` as the only way in |
| 3 | One Fact Explains Everything | No indexes — every cost in the structure follows from that |
| 4 | Against the Array You Already Know | Where each one wins, and where each one fails |
| 5 | A Node, in Real Code | `value` and `next`, the generic `T`, and why `toString` skips `next` |
| 6 | And the List Is Three Fields | `head`, `tail`, `size`, and what each one buys |
| 7 | What Reversing Actually Means | Same objects, every arrow turned round, ends swapped |
| 8 | One Flip, and the Problem With It | Why the naive flip loses the rest of the list |
| 9 | The Loop, One Step at a Time | The three-pointer trace, first half |
| 10 | And It Finishes Itself | The trace ending, and why `previous` *is* the new head |
| 11 | The Whole Algorithm | `reverse()`, four statements, and the empty and single-node cases |
| 12 | Don't Forget the Tail | The bug that passes every obvious test and then eats data |
| 13 | The Same Thing, Recursively | `reverseFrom`, and why O(n) stack means don't ship it |
| 14 | When You Need the Original Back | `reversedCopy`, and what the extra memory buys |
| 15 | Why the Class Is Generic | One class, one `reverse()`, zero casts |
| 16 | It Runs | The real program output, Strings and Integers |
| 17 | The Animation, Running | `docs/animation.html` as it looks when opened |
| 18 | Driving It | Play, step, step back, speed, and your own values |
| 19 | The Flip, Live | `reverse` mid-loop, with the boundary visible |
| 20 | The Code, in Step | The source panel, highlighted statement by statement |
| 21 | The Pointers, Written Down | The live pointer table, and how to test yourself with it |
| 22 | Go and Break It | What to try next in the animation |
| 23 | What to Take Away | The takeaways |
| 24 | Thanks for Watching | Like, subscribe, and where the source code lives |

Scenes 2 to 6 are the introduction to the structure and nothing more; scene 7
onwards is the reversal. **The other operations the class ships — `addFirst`,
`addLast`, `insertAt`, `get`, `indexOf`, the removals, `clear` — are
deliberately not in the video.** They are documented in the project README and
can be stepped through in `docs/animation.html`; putting them on screen here
buries the one algorithm the video is named for. If you add scenes, keep that
line.

The first and last scenes carry the branding: scene 1 credits the author out
loud, scene 24 asks for the thumbs up and the subscribe. Both are rendered by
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

**Code and console output are quoted, never paraphrased.** Every listing on a
slide comes out of `SinglyLinkedList.java` or `Node.java`, and every console
line comes from a real `./gradlew run`. Condensing is fine — dropping Javadoc,
eliding a body — but rewording is not.

**No version numbers.** The video names Java, Gradle, JUnit and Lombok, and
never a version of any of them — in the narration, on the slides, or in the
footer. A version number dates the video the moment the project is upgraded,
while nothing being taught changes.

## Publishing Notes

The video is encoded to YouTube's recommended settings already (1080p,
H.264, 30 fps, stereo AAC at 48 kHz), so it can be uploaded as-is.

**Upload `linkedlist-reverse-explained.mp4`, with `poster.png` as the
thumbnail and the `.srt` as the captions.** The `.m4a` and the build scripts
have no role on YouTube.

### Adding the subtitles

YouTube auto-generates captions, but they mis-hear method names like
`addFirst` and phrases like "next hop". Uploading
`linkedlist-reverse-explained.srt` gives exact wording and makes the video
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

> Reversing a linked list, from nothing. We start with a short introduction to
> the structure itself — separate objects held together only by arrows, with no
> indexes anywhere — because that one fact is what the whole algorithm turns
> on. Then the reversal, and nothing but the reversal: why the obvious one-line
> flip destroys the rest of your list, the three pointers that fix it, the
> four-statement loop traced node by node, the recursive version and why you
> should not ship it, the copy that leaves the original intact, and the stale
> tail bug that passes every obvious test. Written in Java with generics, a
> full test suite, and a live animation you can drive yourself — the last third
> of the video is a tour of that animation running. No prior data-structures
> knowledge needed.

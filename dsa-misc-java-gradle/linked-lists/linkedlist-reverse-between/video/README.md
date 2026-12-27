# Reverse Between — Teaching Video

A narrated, slide-based video that teaches in-place slice reversal — and the
sentinel node that removes its awkward case — using this project's code.
Aimed at beginners with no prior data-structures knowledge.

## Output Files

| File | What it is |
| --- | --- |
| `linkedlist-reverse-between-explained.mp4` | The video — 1920×1080, H.264, 30 fps, stereo AAC. Upload-ready for YouTube. |
| `linkedlist-reverse-between-explained.m4a` | Audio-only version, for listening on the move or for revision. |
| `linkedlist-reverse-between-explained.srt` | Subtitles, timed from the per-scene narration. Upload alongside the video for accurate captions. |
| `poster.png` | The opening title card, 1920×1080. Upload it as the video's custom thumbnail. |

**Runtime:** approximately 19 and a half minutes.
**Narration:** female voice (macOS `Samantha`, US English).

None of the four are committed — they are build output. Run
`./build_video.sh` to produce them.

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
denoises with `afftdn`, lifts the consonant range slightly, band-limits the
empty top end. That drops the noise floor by roughly 15 dB. Levelling is not
part of this chain — it happens once, later, on the joined track.

An Enhanced or Premium voice would sound better still — those sample at
44.1 kHz — but they are a manual download: **System Settings → Accessibility
→ Spoken Content → System Voice → Manage Voices**. Once one is installed,
just re-run the build.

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
| 1 | Poster | Title card, author credit, and the thumbnail |
| 2 | What We're Trying to Do | `reverseBetween(1, 3)`, and the zero- vs one-based warning |
| 3 | The Answer That Misses the Point | Copying the values out, and what it costs |
| 4 | First, Reversing a Whole List | The three-pointer loop, and why the order of the four lines matters |
| 5 | What One Flip Actually Does | A single arrow turning round; nothing else moves |
| 6 | So What's Different for a Slice? | The three pieces of bookkeeping around the same loop |
| 7 | The Awkward Case | `from == 0`, and the sentinel that deletes the special case |
| 8 | The Sentinel in Place | Why `beforeSlice` is never null |
| 9 | The Whole Method | `reverseBetween(int, int)` end to end |
| 10 | Tracing reverseBetween(1, 3) | Three flips, drawn node by node |
| 11 | Stitching It Back In | The two lines that reconnect both ends |
| 12 | Without a Sentinel | The same algorithm, and the two `if`s it costs |
| 13 | What It Costs | O(to) time, O(1) space — and `reversedBetweenCopy` as the alternative |
| 14 | Running It | The real program output, every slice and the trace |
| 15 | The Animation, Running | `docs/animation.html` as it looks when opened |
| 16 | Driving It | Play, step, step back, speed, and your own values |
| 17 | Watching the Walk | The walk to the slice, live |
| 18 | The First Flip, Live | One arrow turning round in the real tool |
| 19 | The Code, in Step | The code panel tracking the drawing |
| 20 | Every Pointer, Every Step | The pointers table as a debugger view |
| 21 | The Stitches, Live | Both stitches, crossing the drawing |
| 22 | The Special Case, Out Loud | The same slice without a sentinel |
| 23 | Go and Break It | What to try next in the animation |
| 24 | Two Sentences to Keep | The takeaways |
| 25 | Thanks for Watching | Like, subscribe, and where the source code lives |

The first and last scenes carry the branding: scene 1 credits the author out
loud, scene 25 asks for the thumbs up and the subscribe. Both are rendered by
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
than "O(n)", "reverse between, one and three" rather than
"reverseBetween(1, 3)". Keep that habit, or the narration will mispronounce
them.


**No version numbers.** The video names the technologies — Java, JUnit, Gradle,
Lombok — and never a version of any of them, in the narration, on the slides,
in the footer or in the published description. A version number dates the video
the moment the project is upgraded, while nothing being taught changes.

## Publishing Notes

The video is encoded to YouTube's recommended settings already (1080p,
H.264, 30 fps, stereo AAC at 48 kHz), so it can be uploaded as-is.

**Upload `linkedlist-reverse-between-explained.mp4`, with `poster.png` as the
thumbnail and the `.srt` as the captions.** The `.m4a` and the build scripts
have no role on YouTube.

### Adding the subtitles

YouTube auto-generates captions, but they mis-hear method names like
`reverseBetween` and words like "sentinel". Uploading `linkedlist-reverse-between-explained.srt` gives
exact wording and makes the video searchable.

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

> Reverse only part of a linked list, in place — the slice from one index to
> another, leaving every node outside it exactly where it was. We start with
> the ordinary three-pointer reversal of a whole list, show what a single
> flipped arrow really does in memory, and then add the three pieces of
> bookkeeping that turn it into a slice reversal. Along the way we meet the
> sentinel node: the trick that takes the awkward "what if the slice starts at
> the head" case and makes it stop existing, rather than handling it with yet
> another if. Both versions are in the repository, with and without the
> sentinel, so you can see exactly what it buys. Written in Java, O(1) extra space, no
> prior data-structures knowledge needed.

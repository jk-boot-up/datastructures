# Find the Middle — Teaching Video

A narrated, slide-based video that teaches the slow/fast pointer technique
using this project's code. Aimed at beginners with no prior data-structures
knowledge.

## Output Files

| File | What it is |
| --- | --- |
| `linkedlist-find-middle-explained.mp4` | The video — 1920×1080, H.264, 30 fps, stereo AAC. Upload-ready for YouTube. |
| `linkedlist-find-middle-explained.m4a` | Audio-only version, for listening on the move or for revision. |
| `linkedlist-find-middle-explained.srt` | Subtitles, timed from the encoded scene clips. Upload alongside the video for accurate captions. |
| `poster.png` | The opening title card, 1920×1080. Upload it as the video's custom thumbnail. |

**Runtime:** approximately 10 and a half minutes.
**Narration:** female voice (macOS `Samantha`, US English).

None of the four are committed — they are build output. Run
`./build_video.sh` to produce them.

## Source Files

| File | Purpose |
| --- | --- |
| `narration.md` | The full spoken script, scene by scene — read this to review or edit the wording. |
| `scenes.py` | Slide content *and* narration text, kept together so they cannot drift apart. |
| `make_slides.py` | Renders one 1920×1080 PNG per scene. |
| `make_subtitles.py` | Generates the SRT, timed from the encoded scene clips. |
| `build_video.sh` | The whole pipeline: slides → narration → per-scene clips → final video → subtitles. |
| `build/` | Generated slide images (regenerated on every build). |

## Rebuilding

```bash
./build_video.sh
```

The script will:

1. render the slides,
2. narrate each scene with the `say` command,
3. pair every slide with its narration into a clip,
4. concatenate the clips, export the audio-only version and lift out `poster.png`,
5. generate the SRT subtitles, then clean up the intermediates.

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
empty top end, and normalises to YouTube's -16 LUFS target. That drops the
noise floor by roughly 15 dB.

An Enhanced or Premium voice would sound better still — those sample at
44.1 kHz — but they are a manual download: **System Settings → Accessibility
→ Spoken Content → System Voice → Manage Voices**. Once one is installed,
just re-run the build.

Set `KEEP_INTERMEDIATE=1` to retain the per-scene narration and clips for
inspection.

### Options

Both are environment variables:

```bash
VOICE=Ava RATE=155 ./build_video.sh
```

| Variable | Default | Meaning |
| --- | --- | --- |
| `VOICE` | `Samantha` | Any voice from `say -v '?'` |
| `RATE` | `165` | Speaking rate in words per minute |

### Requirements

- **macOS** — the narration uses the built-in `say` command
- **ffmpeg** — `brew install ffmpeg`
- **Python 3** with `pillow` and `matplotlib`
  (`matplotlib` is used only for its bundled DejaVu fonts)

## Scene List

| # | Scene | Covers |
| --- | --- | --- |
| 1 | Poster | Title card, author credit, and the thumbnail |
| 2 | What We're Working With | Nodes and `next` — and why there are no indexes |
| 3 | The Problem | No index, no length, no walking backwards |
| 4 | The Obvious Way | `findMiddleTwoPass()` — count, then walk |
| 5 | The Cheat | `findMiddleFromSize()`, and when you do not have a size |
| 6 | The Idea | Two runners at different speeds |
| 7 | The Whole Thing | `findMiddle()`, and why the `&&` order matters |
| 8 | Watch It Run | The race traced over five nodes |
| 9 | And With an Even Number | Why four nodes give you the *second* middle |
| 10 | The Edges | One node, two nodes, and the empty list |
| 11 | What Each One Costs | ~0.5n, ~1.5n, ~2n — and why the clever one is not the fastest |
| 12 | Where This Turns Up Again | Cycle detection, palindromes, merge sort, nth-from-end |
| 13 | Running It | The real program output, all three methods agreeing |
| 14 | One Sentence to Keep | The takeaway |
| 15 | Thanks for Watching | Like, subscribe, and where the source code lives |

The first and last scenes carry the branding: scene 1 credits the author out
loud, scene 15 asks for the thumbs up and the subscribe. Both are rendered by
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

Note that maths is written out in words — "one and a half n" rather than
"~1.5n", "O of n" rather than "O(n)". Keep that habit, or the narration will
mispronounce them.


**No version numbers.** The video names the technologies — Java, JUnit, Gradle,
Lombok — and never a version of any of them, in the narration, on the slides,
in the footer or in the published description. A version number dates the video
the moment the project is upgraded, while nothing being taught changes.

## Publishing Notes

The video is encoded to YouTube's recommended settings already (1080p,
H.264, 30 fps, stereo AAC at 48 kHz), so it can be uploaded as-is.

**Upload `linkedlist-find-middle-explained.mp4`, with `poster.png` as the
thumbnail and the `.srt` as the captions.** The `.m4a` and the build scripts
have no role on YouTube.

### Adding the subtitles

YouTube auto-generates captions, but they mis-hear method names like
`findMiddleTwoPass`. Uploading `linkedlist-find-middle-explained.srt` gives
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

> Find the middle of a linked list in a single pass, using two pointers moving
> at different speeds — the tortoise and hare technique. We start from the
> obvious answer (count the nodes, then walk half way), show the version that
> cheats by reading a stored size, and then build the one-pass race and trace
> it node by node, including why an even-length list gives you the second of
> the two middle nodes. We also count the real cost of all three, and find
> that the clever one is not actually the fastest — it is simply the only one
> that works when nobody knows the length. Written in Java, no prior data-structures
> knowledge needed. Full source code, tests and an interactive animation are
> in the repository.

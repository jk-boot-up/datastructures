#!/usr/bin/env bash
#
# Builds the Reverse a Generic Linked List teaching video.
#
#   1. screenshots docs/animation.html as it runs           (capture_animation.mjs)
#   2. renders one 1920x1080 slide per scene                (make_slides.py)
#   3. narrates each scene with a female voice              (macOS `say`)
#   4. cleans each narration into uncompressed audio, then
#      measures the pace and stretches it to TARGET_WPM     (ffmpeg)
#   5. joins those into ONE continuous track and levels it once
#   6. encodes the slideshow against that track, in a single pass
#   7. writes the audio-only version, the poster and the subtitles
#
# Stage 1 drives headless Chrome over the DevTools Protocol so the section of
# the video that walks through the animation shows the real tool, in the real
# states, rather than a set of drawings of it. It needs Google Chrome and node;
# set SKIP_CAPTURE=1 to reuse the frames already in build/anim.
#
# Stages 5 and 6 are the important ones, and they are the reason this script
# does not simply build a little mp4 per scene and staple them together. An
# AAC encoder needs a few hundred samples of priming before it can emit its
# first frame, so a per-scene encode leaves a small hole at the head of every
# clip. Concatenating one per scene puts that many holes in the finished
# track, once per scene, at exactly the moments the slide changes: the room
# tone stops dead and restarts, which is audible as a click or a cut. Keeping
# the audio as one uncompressed stream until the very last step means there is
# only ever one priming gap, at the start of the file, where nothing is
# playing anyway.
#
# The same reasoning applies to loudness. Normalising each scene on its own
# gives each one its own gain, so the noise floor steps up and down from scene
# to scene. Levelling the joined track once, in two passes, keeps it steady.
#
# Outputs:
#   singly-linked-list-explained.mp4   1080p H.264 + AAC, ready for YouTube
#   singly-linked-list-explained.m4a   audio-only version (podcast / revision)
#   singly-linked-list-explained.srt   captions
#   poster.png                                 title card, for the YouTube thumbnail
#
# Requirements: macOS (for `say`), ffmpeg, node and Google Chrome (for the
# animation capture), python3 with pillow + matplotlib.
#
set -euo pipefail

cd "$(dirname "$0")"

BUILD=build
VOICE="${VOICE:-Samantha}"     # female US English voice, softened below
CHROME_BIN="${CHROME_BIN:-/Applications/Google Chrome.app/Contents/MacOS/Google Chrome}"
export CHROME_BIN

# Pace. Read this before changing either number.
#
# `say -r` is not a literal words-per-minute setting. It is quantised into a
# handful of buckets and its range is compressed: measured on this narration,
# -r 165 delivers about 187 real words per minute, -r 110 and -r 130 are the
# same bucket at about 170, and everything at or below -r 70 bottoms out at
# about 144. That is why asking for a slower number twice barely changed
# anything.
#
# So the rate is set in two parts. NATIVE_RATE picks the slowest bucket, which
# is the closest the voice can get on its own and therefore needs the least
# correction. TARGET_WPM is the pace actually delivered: stage 4b counts the
# words, measures how long the voice took, and time-stretches by exactly the
# shortfall. Change TARGET_WPM to change the pace; the build re-measures
# itself, so it stays correct if the script is edited or the voice changed.
NATIVE_RATE="${NATIVE_RATE:-70}"
TARGET_WPM="${TARGET_WPM:-150}"   # the settled pace across these videos

TAIL_PAD=0.9                   # silence after each scene, so slides do not snap past
TARGET_I=-16                   # YouTube's loudness target, LUFS
TARGET_TP=-1.5                 # true peak ceiling, dBTP
TARGET_LRA=11

# Every voice macOS ships by default is the compact 22 kHz tier. Resampling
# that straight up to the 48 kHz the AAC track needs leaves an audible hiss,
# so the narration is cleaned before anything else happens to it:
#
#   aresample   a long filter, so the upsampling itself adds no grit
#   highpass    drops rumble below the voice
#   afftdn      spectral denoise — this is what removes the hiss
#   equalizer   a small lift around 3 kHz, where consonants live
#   equalizer   a dip at 7 kHz, which is where this voice gets sibilant
#   treble      a gentle shelf down above 6 kHz
#   lowpass     hides the empty band above what a 22 kHz source can carry
#
# The last three are the "soft Samantha" the narration was asked for. macOS
# ships exactly one Samantha — there is no separate soft variant to select — so
# the softening is done here instead: the consonant lift is halved rather than
# removed (take it out entirely and the words start to blur), the sibilance
# band is dipped, and the top shelved down. The voice keeps its clarity but
# stops sounding brittle over a quarter of an hour.
#
# Measured against the unfiltered encode, the noise floor drops about 15 dB.
# Note that loudnorm is deliberately *not* in this chain: it belongs to the
# joined track, not to the individual scenes.
CLEANUP="aresample=48000:filter_size=256:cutoff=0.98,highpass=f=85,\
afftdn=nr=14:nf=-45,equalizer=f=3000:t=q:w=1.2:g=1.2,\
equalizer=f=7000:t=q:w=1.4:g=-3.5,treble=f=6000:g=-2,lowpass=f=10500"

OUT_VIDEO=linkedlist-reverse-explained.mp4
OUT_AUDIO=linkedlist-reverse-explained.m4a
OUT_SUBS=linkedlist-reverse-explained.srt
OUT_POSTER=poster.png            # first frame, doubles as the YouTube thumbnail

command -v ffmpeg  >/dev/null || { echo "ffmpeg is required"; exit 1; }
command -v ffprobe >/dev/null || { echo "ffprobe is required"; exit 1; }
command -v say     >/dev/null || { echo "macOS 'say' is required"; exit 1; }

mkdir -p "$BUILD"
# The .txt narration files are cleared too: they are what stage 4 loops over,
# so a renamed or deleted scene would otherwise leave a stale one behind and
# get narrated into the finished video.
rm -f "$BUILD"/*.aiff "$BUILD"/*.txt "$BUILD"/raw-*.wav "$BUILD"/scene-*.wav \
      "$BUILD"/*.m4a "$BUILD"/scene-*.mp4 \
      "$BUILD"/audio.txt "$BUILD"/video.txt "$BUILD"/master*.wav "$BUILD"/joined.mp4

echo "==> 1/7  capturing docs/animation.html"
if [ "${SKIP_CAPTURE:-0}" = "1" ]; then
    echo "shots  -> skipped (SKIP_CAPTURE=1), reusing $BUILD/anim"
else
    command -v node >/dev/null || { echo "node is required to capture the animation"; exit 1; }
    [ -x "$CHROME_BIN" ] || { echo "Google Chrome is required to capture the animation"; exit 1; }
    python3 - "$BUILD/shots.json" <<'PY'
import json, sys
from scenes import SCENES
shots = [dict(key=s["key"], **s["shot"]) for s in SCENES if s["kind"] == "shot"]
with open(sys.argv[1], "w") as fh:
    json.dump(shots, fh, indent=2)
print("shots  -> %d frames to capture" % len(shots))
PY
    node capture_animation.mjs "$BUILD/shots.json" "$BUILD/anim"
fi

echo "==> 2/7  rendering slides"
python3 make_slides.py "$BUILD"

echo "==> 3/7  writing narration text"
python3 - "$BUILD" <<'PY'
import sys, os
from scenes import SCENES
out = sys.argv[1]
for s in SCENES:
    with open(os.path.join(out, s["key"] + ".txt"), "w") as fh:
        fh.write(s["narration"])
    print("text   ->", s["key"] + ".txt")
PY

echo "==> 4/7  narrating with voice '$VOICE'"
for txt in "$BUILD"/*.txt; do
    key=$(basename "$txt" .txt)
    aiff="$BUILD/$key.aiff"

    say -v "$VOICE" -r "$NATIVE_RATE" -o "$aiff" -f "$txt"

    # Cleaned and left as uncompressed 48 kHz stereo. Nothing is encoded here,
    # and nothing is padded or stretched yet — see the note at the top.
    ffmpeg -y -loglevel error -i "$aiff" \
        -af "$CLEANUP" \
        -ac 2 -ar 48000 -c:a pcm_s16le "$BUILD/raw-$key.wav"

    echo "speech -> raw-$key.wav"
done

echo "==> 4b/7  measuring the delivered pace and correcting it to $TARGET_WPM wpm"
python3 - "$BUILD" "$TARGET_WPM" "$TAIL_PAD" <<'PY'
import math, os, re, subprocess, sys
from scenes import SCENES

build, target, tail = sys.argv[1], float(sys.argv[2]), sys.argv[3]


def seconds(path):
    return float(subprocess.check_output([
        "ffprobe", "-v", "error", "-show_entries", "format=duration",
        "-of", "default=nw=1:nk=1", path]).strip())


# What the voice actually delivered. Pause markers are stripped from the word
# count because they are silence, but their duration stays in the measurement:
# a pause is part of the pace, and should stretch with everything else.
words = sum(len(re.sub(r"\[\[[^\]]*\]\]", " ", s["narration"]).split())
            for s in SCENES)
spoken = sum(seconds(os.path.join(build, "raw-%s.wav" % s["key"])) for s in SCENES)
actual = words / (spoken / 60.0)
tempo = target / actual

print("  %d words in %.1f s  ->  %.1f wpm as spoken" % (words, spoken, actual))
print("  stretching by %.4f to reach %.0f wpm" % (tempo, target))

# Two gentle stretches rather than one strong one: atempo softens less when
# each stage stays near 1.0, and the pair multiplies to the factor wanted.
stage = math.sqrt(tempo)
chain = "atempo=%.6f,atempo=%.6f,apad=pad_dur=%s" % (stage, stage, tail)

for s in SCENES:
    src = os.path.join(build, "raw-%s.wav" % s["key"])
    dst = os.path.join(build, "scene-%s.wav" % s["key"])
    subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-i", src,
                    "-af", chain, "-ac", "2", "-ar", "48000",
                    "-c:a", "pcm_s16le", dst], check=True)
    print("paced  -> scene-%s.wav  %.2fs" % (s["key"], seconds(dst)))
PY

echo "==> 5/7  joining the narration and levelling it once"
for f in "$BUILD"/scene-*.wav; do
    echo "file '$(basename "$f")'" >> "$BUILD/audio.txt"
done

# Lossless join: PCM in, PCM out, sample for sample. No gaps can appear here.
ffmpeg -y -loglevel error -f concat -safe 0 -i "$BUILD/audio.txt" \
    -c:a pcm_s16le "$BUILD/master.wav"

# Two-pass loudnorm. The first pass only measures; the second applies a single
# linear gain across the whole track, so quiet scenes stay quiet relative to
# loud ones instead of each being dragged to the same level.
MEASURED=$(ffmpeg -hide_banner -i "$BUILD/master.wav" \
    -af "loudnorm=I=$TARGET_I:TP=$TARGET_TP:LRA=$TARGET_LRA:print_format=json" \
    -f null - 2>&1 | python3 -c '
import json, re, sys
blob = re.search(r"\{[^{]*input_i.*?\}", sys.stdin.read(), re.S).group(0)
m = json.loads(blob)
print(":".join("measured_%s=%s" % (k, m["input_" + k])
               for k in ("i", "tp", "lra", "thresh")))
print(m["target_offset"])
' )
MEASURED_PARAMS=$(echo "$MEASURED" | head -1)
OFFSET=$(echo "$MEASURED" | tail -1)

ffmpeg -y -loglevel error -i "$BUILD/master.wav" \
    -af "loudnorm=I=$TARGET_I:TP=$TARGET_TP:LRA=$TARGET_LRA:$MEASURED_PARAMS:offset=$OFFSET:linear=true" \
    -ac 2 -ar 48000 -c:a pcm_s16le "$BUILD/master-norm.wav"

echo "==> 6/7  encoding"
# Each slide is held for exactly as long as its own narration runs. The concat
# demuxer ignores the duration of the last entry, hence the repeat.
python3 - "$BUILD" <<'PY'
import os, subprocess, sys
from scenes import SCENES
build = sys.argv[1]
lines = []
for s in SCENES:
    wav = os.path.join(build, "scene-" + s["key"] + ".wav")
    dur = float(subprocess.check_output([
        "ffprobe", "-v", "error", "-show_entries", "format=duration",
        "-of", "default=nw=1:nk=1", wav]).strip())
    lines.append("file '%s.png'\nduration %.3f" % (s["key"], dur))
lines.append("file '%s.png'" % SCENES[-1]["key"])
with open(os.path.join(build, "video.txt"), "w") as fh:
    fh.write("\n".join(lines) + "\n")
PY

# One encode, one audio stream, one priming gap — and that one is at time zero
# where nothing is playing.
#
# -bf 0 disables B-frames. They save nothing on a static slide, and they push
# the video track's first timestamp past the audio's, which leaves players
# showing black for the opening moment instead of the poster.
#
# The length is pinned to the audio explicitly rather than left to -shortest.
# The concat demuxer ignores the duration of its last entry, so the repeat
# above has to be there for the final slide to appear at all — but it then
# runs for a full extra scene, and -shortest does not reliably trim it. That
# is what left half a minute of silence on the end of an earlier build.
AUDIO_LEN=$(ffprobe -v error -show_entries format=duration \
    -of default=nw=1:nk=1 "$BUILD/master-norm.wav")

ffmpeg -y -loglevel error \
    -f concat -safe 0 -i "$BUILD/video.txt" \
    -i "$BUILD/master-norm.wav" \
    -map 0:v -map 1:a \
    -c:v libx264 -preset slow -crf 18 -pix_fmt yuv420p -r 30 -bf 0 \
    -c:a aac -b:a 192k -ar 48000 -ac 2 \
    -t "$AUDIO_LEN" "$BUILD/joined.mp4"

# Two fixes for the opening frame, both lossless:
#
#   -ignore_editlist  drops the edit list the AAC encoder's priming delay
#                     creates, which otherwise starts the video track 21 ms
#                     after the audio and shows black at 0:00.
#   +faststart        moves the moov atom to the front of the file. Without
#                     it the index sits after 20-odd megabytes of video, so a
#                     player has nothing to draw until it has read the lot.
ffmpeg -y -loglevel error -ignore_editlist 1 -i "$BUILD/joined.mp4" \
    -c copy -movflags +faststart "$OUT_VIDEO"

echo "==> 7/7  audio-only version, poster and subtitles"
ffmpeg -y -loglevel error -i "$OUT_VIDEO" -vn -c:a aac -b:a 192k -ac 2 \
    -movflags +faststart "$OUT_AUDIO"

# The opening poster doubles as the YouTube thumbnail, so lift it out of the
# build directory where it is easy to find at upload time.
cp "$BUILD/01-poster.png" "$OUT_POSTER"

# Subtitles are timed from the per-scene narration audio, which is exactly what
# the video timeline was built from, so this must run before the cleanup below.
python3 make_subtitles.py "$BUILD" "$OUT_SUBS"

# Keep only the slides; drop the narration intermediates.
if [ -z "${KEEP_INTERMEDIATE:-}" ]; then
    rm -f "$BUILD"/*.aiff "$BUILD"/*.txt "$BUILD"/raw-*.wav "$BUILD"/scene-*.wav "$BUILD"/master*.wav \
          "$BUILD"/audio.txt "$BUILD"/video.txt "$BUILD"/joined.mp4
fi

echo
echo "Done."
ffprobe -v error -show_entries format=duration,size -of default=nw=1 "$OUT_VIDEO"
echo "  video:     $OUT_VIDEO"
echo "  audio:     $OUT_AUDIO"
echo "  subtitles: $OUT_SUBS"
echo "  poster:    $OUT_POSTER"

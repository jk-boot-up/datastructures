#!/usr/bin/env bash
#
# Builds the *animation walkthrough* video for Singly Linked List.
#
# This is the sibling of build_video.sh. That one builds a slide deck about the
# data structure with a few stills of the animation in it. This one is the
# animation: every operation in the sidebar of docs/animation.html, driven from
# its first step to its last, with the page's own step notes read aloud — the
# page's narration toggle turned on and recorded, which headless Chrome cannot
# do for itself.
#
#   1. photographs every step of every operation      (capture_animation_steps.mjs)
#   2. composites each one into a 1920x1080 frame     (compose_frames.py)
#   3. narrates every scene with a female voice       (macOS `say`)
#   4. cleans the speech, measures the delivered pace
#      and stretches it to TARGET_WPM                 (ffmpeg)
#   5. joins the narration into ONE track, levelled once
#   6. encodes the whole thing in a single pass
#   7. writes the poster and the subtitles
#
# Stages 5 and 6 are done exactly the way build_video.sh does them, and for the
# same reason: an AAC encoder needs priming before its first frame, so encoding
# per scene and concatenating leaves a hole at every join. With two hundred and
# thirty scenes that would be two hundred and thirty audible clicks. The audio
# stays uncompressed until the last step, so there is one priming gap, at time
# zero, where nothing is playing.
#
# Outputs, all written into ../docs beside the page they are about:
#   singly-linked-list-animation.mp4   1080p H.264 + AAC
#   singly-linked-list-animation.srt   captions
#   singly-linked-list-animation.png   title card / thumbnail
#
# The capture is the slow part — a couple of hundred screenshots of a real
# browser. Set SKIP_CAPTURE=1 to reuse what is already in build/walkthrough/shots.
#
# Requirements: macOS (for `say`), ffmpeg, node and Google Chrome, python3 with
# pillow + matplotlib.
#
set -euo pipefail

cd "$(dirname "$0")"

# Its own build directory: build/anim already belongs to build_video.sh, which
# keeps its handful of animation stills there.
BUILD=build/walkthrough
SHOTS="$BUILD/shots"
FRAMES="$BUILD/frames"
MANIFEST="$BUILD/manifest.json"
SCENES="$BUILD/scenes.json"
PLAN="$BUILD/plan.json"

VOICE="${VOICE:-Samantha}"
CHROME_BIN="${CHROME_BIN:-/Applications/Google Chrome.app/Contents/MacOS/Google Chrome}"
export CHROME_BIN

# See the long note in build_video.sh: `say -r` is quantised and cannot be
# trusted to deliver a words-per-minute figure, so the voice is set to its
# slowest bucket and the shortfall is measured and corrected in stage 4b.
NATIVE_RATE="${NATIVE_RATE:-70}"
TARGET_WPM="${TARGET_WPM:-150}"

TARGET_I=-16
TARGET_TP=-1.5
TARGET_LRA=11

CLEANUP="aresample=48000:filter_size=256:cutoff=0.98,highpass=f=85,\
afftdn=nr=14:nf=-45,equalizer=f=3000:t=q:w=1.2:g=1.2,\
equalizer=f=7000:t=q:w=1.4:g=-3.5,treble=f=6000:g=-2,lowpass=f=10500"

DOCS=../docs
OUT_VIDEO="$DOCS/singly-linked-list-animation.mp4"
OUT_SUBS="$DOCS/singly-linked-list-animation.srt"
OUT_POSTER="$DOCS/singly-linked-list-animation.png"

command -v ffmpeg  >/dev/null || { echo "ffmpeg is required"; exit 1; }
command -v ffprobe >/dev/null || { echo "ffprobe is required"; exit 1; }
command -v say     >/dev/null || { echo "macOS 'say' is required"; exit 1; }

mkdir -p "$BUILD" "$DOCS"
rm -f "$BUILD"/*.aiff "$BUILD"/*.txt "$BUILD"/raw-*.wav "$BUILD"/scene-*.wav \
      "$BUILD"/master*.wav "$BUILD"/audio.txt "$BUILD"/video.txt "$BUILD"/joined.mp4

echo "==> 1/7  photographing every step of docs/animation.html"
if [ "${SKIP_CAPTURE:-0}" = "1" ]; then
    echo "shots  -> skipped (SKIP_CAPTURE=1), reusing $SHOTS"
else
    command -v node >/dev/null || { echo "node is required for the capture"; exit 1; }
    [ -x "$CHROME_BIN" ] || { echo "Google Chrome is required for the capture"; exit 1; }
    python3 -c "
import json, anim_scenes
json.dump(anim_scenes.plan(), open('$PLAN', 'w'), indent=2)
"
    node capture_animation_steps.mjs "$PLAN" "$SHOTS" "$MANIFEST"
fi

echo "==> 2/7  compositing frames"
python3 compose_frames.py "$SHOTS" "$MANIFEST" "$FRAMES" "$SCENES"

echo "==> 3/7  writing narration text"
python3 - "$BUILD" "$SCENES" <<'PY'
import json, os, sys
build, scenes_path = sys.argv[1], sys.argv[2]
scenes = json.load(open(scenes_path))
for s in scenes:
    with open(os.path.join(build, s["key"] + ".txt"), "w") as fh:
        fh.write(s["narration"])
print("text   -> %d files" % len(scenes))
PY

echo "==> 4/7  narrating with voice '$VOICE'"
for txt in "$BUILD"/*.txt; do
    key=$(basename "$txt" .txt)
    aiff="$BUILD/$key.aiff"
    say -v "$VOICE" -r "$NATIVE_RATE" -o "$aiff" -f "$txt"
    ffmpeg -y -loglevel error -i "$aiff" -af "$CLEANUP" \
        -ac 2 -ar 48000 -c:a pcm_s16le "$BUILD/raw-$key.wav"
    rm -f "$aiff"
done
echo "speech -> $(ls "$BUILD"/raw-*.wav | wc -l | tr -d ' ') scenes"

echo "==> 4b/7  measuring the delivered pace and correcting it to $TARGET_WPM wpm"
python3 - "$BUILD" "$SCENES" "$TARGET_WPM" <<'PY'
import json, math, os, re, subprocess, sys

build, scenes_path, target = sys.argv[1], sys.argv[2], float(sys.argv[3])
scenes = json.load(open(scenes_path))


def seconds(path):
    return float(subprocess.check_output([
        "ffprobe", "-v", "error", "-show_entries", "format=duration",
        "-of", "default=nw=1:nk=1", path]).strip())


# Pause markers are stripped from the word count because they are silence, but
# their duration stays in the measurement: a pause is part of the pace and
# should stretch with everything else.
words = sum(len(re.sub(r"\[\[[^\]]*\]\]", " ", s["narration"]).split()) for s in scenes)
spoken = sum(seconds(os.path.join(build, "raw-%s.wav" % s["key"])) for s in scenes)
actual = words / (spoken / 60.0)
tempo = target / actual
print("  %d words in %.1f s  ->  %.1f wpm as spoken" % (words, spoken, actual))
print("  stretching by %.4f to reach %.0f wpm" % (tempo, target))

# Two gentle stretches rather than one strong one: atempo softens less when
# each stage stays near 1.0, and the pair multiplies to the factor wanted.
stage = math.sqrt(tempo)
for s in scenes:
    chain = "atempo=%.6f,atempo=%.6f,apad=pad_dur=%s" % (stage, stage, s["pad"])
    subprocess.run(["ffmpeg", "-y", "-loglevel", "error",
                    "-i", os.path.join(build, "raw-%s.wav" % s["key"]),
                    "-af", chain, "-ac", "2", "-ar", "48000", "-c:a", "pcm_s16le",
                    os.path.join(build, "scene-%s.wav" % s["key"])], check=True)
print("paced  -> %d scenes" % len(scenes))
PY

echo "==> 5/7  joining the narration and levelling it once"
python3 - "$BUILD" "$SCENES" <<'PY'
import json, os, sys
build, scenes_path = sys.argv[1], sys.argv[2]
scenes = json.load(open(scenes_path))
# Listed in the running order from the scene file rather than by globbing the
# directory: the order of these two hundred-odd files is the video.
with open(os.path.join(build, "audio.txt"), "w") as fh:
    for s in scenes:
        fh.write("file 'scene-%s.wav'\n" % s["key"])
PY

ffmpeg -y -loglevel error -f concat -safe 0 -i "$BUILD/audio.txt" \
    -c:a pcm_s16le "$BUILD/master.wav"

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
python3 - "$BUILD" "$SCENES" <<'PY'
import json, os, subprocess, sys
build, scenes_path = sys.argv[1], sys.argv[2]
scenes = json.load(open(scenes_path))

# Each frame is held for exactly as long as its own narration runs — but the
# demuxer can only change picture on a frame boundary, so every scene's
# duration is quantised. Two hundred and thirty scenes of that rounding one way
# would put the picture nearly ten seconds ahead of the voice by the end, which
# is what happened on the first build. So the durations are laid out against a
# running clock and each one absorbs the previous one's rounding error: any
# single frame can be a thirtieth of a second out, and none of it accumulates.
FPS = 30
lines, clock, laid = [], 0.0, 0
for s in scenes:
    wav = os.path.join(build, "scene-%s.wav" % s["key"])
    clock += float(subprocess.check_output([
        "ffprobe", "-v", "error", "-show_entries", "format=duration",
        "-of", "default=nw=1:nk=1", wav]).strip())
    frames = round(clock * FPS) - laid
    laid += frames
    lines.append("file 'frames/%s.png'\nduration %.4f" % (s["key"], frames / FPS))

# The concat demuxer ignores the duration of its last entry, so the final frame
# is listed with a generous hold and then once more; the encode is
# length-limited to the audio below, which trims whatever is left over.
lines.append("file 'frames/%s.png'\nduration 30" % scenes[-1]["key"])
lines.append("file 'frames/%s.png'" % scenes[-1]["key"])
with open(os.path.join(build, "video.txt"), "w") as fh:
    fh.write("\n".join(lines) + "\n")
PY

AUDIO_LEN=$(ffprobe -v error -show_entries format=duration \
    -of default=nw=1:nk=1 "$BUILD/master-norm.wav")

# -bf 0 disables B-frames: they save nothing on a held frame and they push the
# video track's first timestamp past the audio's, which shows black at 0:00.
ffmpeg -y -loglevel error \
    -f concat -safe 0 -i "$BUILD/video.txt" \
    -i "$BUILD/master-norm.wav" \
    -map 0:v -map 1:a \
    -c:v libx264 -preset slow -crf 18 -pix_fmt yuv420p -r 30 -bf 0 \
    -c:a aac -b:a 192k -ar 48000 -ac 2 \
    -t "$AUDIO_LEN" "$BUILD/joined.mp4"

# -ignore_editlist drops the edit list the AAC priming delay creates, which
# otherwise starts the video 21 ms late; +faststart moves the index to the
# front so a player has something to draw immediately.
ffmpeg -y -loglevel error -ignore_editlist 1 -i "$BUILD/joined.mp4" \
    -c copy -movflags +faststart "$OUT_VIDEO"

echo "==> 7/7  poster and subtitles"
cp "$FRAMES/00-poster.png" "$OUT_POSTER"
python3 make_anim_subtitles.py "$BUILD" "$SCENES" "$OUT_SUBS"

if [ -z "${KEEP_INTERMEDIATE:-}" ]; then
    rm -f "$BUILD"/*.aiff "$BUILD"/*.txt "$BUILD"/raw-*.wav "$BUILD"/scene-*.wav \
          "$BUILD"/master*.wav "$BUILD"/audio.txt "$BUILD"/video.txt "$BUILD"/joined.mp4
fi

echo
echo "Done."
ffprobe -v error -show_entries format=duration,size -of default=nw=1 "$OUT_VIDEO"
echo "  video:     $OUT_VIDEO"
echo "  subtitles: $OUT_SUBS"
echo "  poster:    $OUT_POSTER"

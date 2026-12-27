#!/usr/bin/env python3
"""Generate the SRT for the animation walkthrough video.

The sibling of `make_subtitles.py`, and the same method: each scene's spoken
duration is measured from the narration WAV the video timeline was laid out
from, so a caption cannot drift away from the frame it belongs to.

The difference is where the words come from. This video's scenes are written by
`compose_frames.py` into a JSON file rather than declared in a Python module,
and each one carries two versions of its text: `narration`, which is what the
synthesiser was given, and `caption`, which is the readable original. The
captions use the second — the viewer should read the animation's own note as
the page writes it, not the spelled-out form that stops the voice saying
"exclamation mark equals".

Usage:
    python3 make_anim_subtitles.py <build_dir> <scenes.json> <output.srt>
"""

import json
import os
import re
import subprocess
import sys

from make_subtitles import MAX_CHARS, duration, ts

# Every step frame is followed by a short silence and every spoken card by a
# longer one; the pad is written into the scene list at build time so the two
# stay in step.
DEFAULT_PAD = 0.35


def split_cues(text, max_chars=MAX_CHARS):
    """Caption-sized chunks, preferring sentence ends.

    The animation's step notes are short and already end in a full stop, so
    most of them come out as a single cue.
    """
    text = re.sub(r"\s+", " ", text).strip()
    sentences = re.findall(r"[^.!?]+[.!?]?", text)
    cues, cur = [], ""
    for s in sentences:
        s = s.strip()
        if not s:
            continue
        if len(cur) + len(s) + 1 <= max_chars:
            cur = (cur + " " + s).strip()
            continue
        if cur:
            cues.append(cur)
        while len(s) > max_chars:
            cut = s.rfind(" ", 0, max_chars)
            cut = cut if cut > 0 else max_chars
            cues.append(s[:cut].strip())
            s = s[cut:].strip()
        cur = s
    if cur:
        cues.append(cur)
    return cues


def main():
    if len(sys.argv) < 4:
        sys.exit("usage: make_anim_subtitles.py <build_dir> <scenes.json> <out.srt>")
    build, scenes_path, out_path = sys.argv[1:4]

    with open(scenes_path) as fh:
        scenes = json.load(fh)

    blocks, index, clock = [], 1, 0.0
    for scene in scenes:
        clip = os.path.join(build, "scene-" + scene["key"] + ".wav")
        if not os.path.exists(clip):
            sys.exit("missing %s — run build_animation_video.sh, which keeps the\n"
                     "per-scene narration alive until this step has run." % clip)

        total = duration(clip)
        speech = max(total - scene.get("pad", DEFAULT_PAD), 0.1)
        cues = split_cues(scene["caption"])

        chars = sum(len(c) for c in cues) or 1
        t = clock
        for cue in cues:
            span = speech * (len(cue) / chars)
            blocks.append("%d\n%s --> %s\n%s\n" % (index, ts(t), ts(t + span), cue))
            index += 1
            t += span
        clock += total

    with open(out_path, "w") as fh:
        fh.write("\n".join(blocks))
    print("subtitles -> %s  (%d cues, %s total)" % (out_path, index - 1, ts(clock)))


if __name__ == "__main__":
    main()

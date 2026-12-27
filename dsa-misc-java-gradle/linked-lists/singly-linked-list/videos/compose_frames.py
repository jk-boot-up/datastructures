#!/usr/bin/env python3
"""Turn the captured animation frames into finished 1920x1080 video frames.

Every frame of this video is a photograph of `docs/animation.html`, so there is
no slide layout to do — only the furniture that turns a screenshot into a shot:
the accent rule along the top, a caption bar naming the operation and counting
the steps, and the series footer.

Three kinds of frame come out of here:

  step    the band of the page — diagram, step note, highlighted source —
          pasted under a caption bar
  chapter the same band, dimmed, with the operation's name over it; one before
          each operation, held while its introduction is spoken
  panel   a full-bleed shot of the whole page, for the scenes that introduce
          the tool and the two reference tables at the end

It also writes the scene list the rest of the build works from: for each frame,
the words to speak over it and the caption text to put in the subtitles. The
step narration is the animation's own note, cleaned up for a speech synthesiser
rather than rewritten — see `speechify`.

Usage:
    python3 compose_frames.py <shot_dir> <manifest.json> <out_dir> <scenes.json>
"""

import json
import os
import re
import sys

from PIL import Image, ImageDraw

import anim_scenes
from make_slides import (
    ACCENT, BG, FAST, GREEN, LINE, MUTED, PANEL, SANS, SANS_B, SLOW, TEXT,
    MONO_B, POSTER_BOTTOM, POSTER_TOP, W, H, f, gradient, kind_outro,
    name_pill,
)

FOOTER_RIGHT = "Singly Linked List  ·  Java"


# --------------------------------------------------------------- narration
#
# The step notes are written to be *read* on a page, so a few things in them
# have to be spelled out before they can be spoken. None of this changes what
# the animation says; it only stops the synthesiser mangling it.
#
# The page has already done its share: `speakable()` strips the markup and
# turns "O(1)" into "O of 1" before the text ever reaches this script.

SPEECH_FIXES = [
    (r"\(s\)", "s"),                       # "3 arrow(s)" -> "3 arrows"
    (r"\(\)", " "),                        # "get()" -> "get"
    (r"([A-Za-z])\(([^)]{1,24})\)", r"\1 of \2"),   # "nodeAt(index)"
    (r"\bn²", "n squared"),
    (r"==", " is equal to "),
    (r"!=", " is not equal to "),
    (r"\+\+", " plus one"),
    (r"--", " minus one"),
    (r"=", " equals "),
    (r"(?<=[A-Za-z])\.(?=[A-Za-z])", " dot "),      # "current.next"
    (r"(?<=[a-z])(?=[A-Z])", " "),                  # addFirst -> add First
    (r"\s*→\s*", ", [[slnc 150]] "),                # the page's own arrow
    (r"\s*—\s*", ", "),
    (r"\s+", " "),
]


def speechify(note):
    """The animation's step note, said out loud rather than read."""
    text = note
    for pattern, replacement in SPEECH_FIXES:
        text = re.sub(pattern, replacement, text)
    return text.strip()


def caption(text):
    """The same words as they should appear in the subtitles.

    The step notes are used as the page writes them — a viewer should read
    "current != null", not the spelled-out form the synthesiser needs. The only
    thing removed is the `[[slnc]]` pause markers in the authored narration,
    which are instructions to `say` rather than words.
    """
    return re.sub(r"\s+", " ", re.sub(r"\[\[[^\]]*\]\]", " ", text)).strip()


# ------------------------------------------------------------------ frames

def base():
    img = Image.new("RGB", (W, H), BG)
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, W, 8], fill=ACCENT)
    return img, d


def footer(d, left):
    d.text((70, H - 44), left, font=f(SANS, 26), fill=(96, 112, 140))
    d.text((W - 70, H - 44), FOOTER_RIGHT, font=f(SANS, 26),
           fill=(80, 94, 118), anchor="ra")


def caption_bar(d, title, right=None):
    """Operation name on the left, step counter on the right."""
    d.text((70, 30), title, font=f(SANS_B, 40), fill=TEXT)
    if right:
        d.text((W - 70, 38), right, font=f(MONO_B, 30), fill=MUTED, anchor="ra")


def place_band(img, band_path, band):
    """Paste a captured band, centred in what is left of the frame."""
    shot = Image.open(band_path).convert("RGB")
    x = (W - shot.width) // 2
    y = band["header"] + (H - band["header"] - band["footer"] - shot.height) // 2
    img.paste(shot, (x, y))
    # A hairline around it, so the page reads as a window rather than as
    # something that bled into the background.
    ImageDraw.Draw(img).rectangle([x - 1, y - 1, x + shot.width, y + shot.height],
                                  outline=LINE, width=1)
    return x, y, shot.width, shot.height


def frame_step(scene, shot_dir, band):
    img, d = base()
    place_band(img, os.path.join(shot_dir, scene["shot"] + ".png"), band)
    caption_bar(d, scene["title"], scene.get("counter"))
    footer(d, scene.get("group", ""))
    return img


def frame_chapter(scene, shot_dir, band):
    """The operation's own name, over its opening state, dimmed right down."""
    img, d = base()
    x, y, w, h = place_band(img, os.path.join(shot_dir, scene["shot"] + ".png"), band)
    region = img.crop((x, y, x + w, y + h))
    img.paste(Image.blend(region, Image.new("RGB", region.size, (6, 10, 26)), 0.88),
              (x, y))

    # The dimmed page still has text of its own under here, so the card gets a
    # solid plate rather than trusting the dimming to be enough contrast.
    d = ImageDraw.Draw(img)
    d.rounded_rectangle([W // 2 - 730, 336, W // 2 + 730, 706], radius=28,
                        fill=(9, 14, 34), outline=ACCENT, width=3)
    d.text((W // 2, 372), scene["op_name"], font=f(MONO_B, 88), fill=TEXT, anchor="ma")
    d.line([(W // 2 - 300, 512), (W // 2 + 300, 512)], fill=ACCENT, width=5)
    d.text((W // 2, 546), scene["op_cost"], font=f(SANS_B, 46), fill=FAST, anchor="ma")
    d.text((W // 2, 626), scene["op_blurb"], font=f(SANS, 38), fill=MUTED, anchor="ma")
    caption_bar(d, scene["group"])
    footer(d, "%d steps" % scene["steps"])
    return img


def frame_panel(scene, shot_dir, band):
    img, d = base()
    shot = Image.open(os.path.join(shot_dir, scene["shot"] + ".png")).convert("RGB")
    img.paste(shot.resize((W, H)) if shot.size != (W, H) else shot, (0, 0))
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, W, 8], fill=ACCENT)
    # The page is light-on-dark already, but the footer sits over whatever the
    # page happens to be drawing there, so it gets its own scrim.
    scrim = Image.new("RGB", (W, 86), (6, 10, 26))
    img.paste(Image.blend(img.crop((0, H - 86, W, H)), scrim, 0.95), (0, H - 86))
    d = ImageDraw.Draw(img)
    footer(d, scene["title"])
    return img


def frame_poster(scene, shot_dir, band):
    """Title card and YouTube thumbnail in one."""
    img, d = base()
    gradient(img, POSTER_TOP, POSTER_BOTTOM)
    d = ImageDraw.Draw(img)

    d.rectangle([0, 0, W, 14], fill=FAST)
    d.text((110, 88), "DATA STRUCTURES  -  JAVA", font=f(SANS_B, 36), fill=FAST)

    d.text((110, 156), "SINGLY LINKED LIST", font=f(SANS_B, 96), fill=TEXT)
    d.text((110, 272), "THE ANIMATION", font=f(SANS_B, 120), fill=ACCENT)
    d.rectangle([110, 438, 620, 448], fill=(244, 114, 182))

    # The claim the video has to make good on, drawn as the thing itself: the
    # tool's own controls, and a list mid-operation underneath them.
    d.rounded_rectangle([110, 492, W - 110, 842], radius=26,
                        outline=ACCENT, width=4)
    # DejaVu has no colour emoji, so the page's speaker glyph is left off rather
    # than drawn as an empty box.
    buttons = [("▶ Play", ACCENT), ("Step ▶", SLOW), ("◀ Step back", SLOW),
               ("⟲ Reset", MUTED), ("Narration on", GREEN)]
    x = 168
    for label, colour in buttons:
        fnt = f(SANS_B, 32)
        w = int(fnt.getlength(label)) + 56
        d.rounded_rectangle([x, 536, x + w, 604], radius=14,
                            fill=PANEL, outline=colour, width=3)
        d.text((x + w // 2, 552), label, font=fnt, fill=colour, anchor="ma")
        x += w + 24

    box_w, box_h, gap = 150, 96, 74
    left, top = 300, 656
    for i, value in enumerate("ABCDE"):
        bx = left + i * (box_w + gap)
        on = i == 2
        d.rounded_rectangle([bx, top, bx + box_w, top + box_h], radius=12,
                            fill=PANEL, outline=FAST if on else SLOW, width=4)
        d.line([(bx + box_w - 44, top), (bx + box_w - 44, top + box_h)],
               fill=SLOW, width=3)
        d.text((bx + (box_w - 44) // 2, top + 22), value,
               font=f(SANS_B, 48), fill=TEXT, anchor="ma")
        ax = bx + box_w
        d.line([(ax, top + box_h // 2), (ax + gap - 14, top + box_h // 2)],
               fill=TEXT, width=5)
        d.polygon([(ax + gap - 14, top + box_h // 2 - 13),
                   (ax + gap - 14, top + box_h // 2 + 13),
                   (ax + gap + 8, top + box_h // 2)], fill=TEXT)
    d.text((left + 5 * (box_w + gap) + 6, top + 26), "null",
           font=f(MONO_B, 38), fill=MUTED)
    d.text((left + 2 * (box_w + gap) + box_w // 2, top + box_h + 22), "current",
           font=f(MONO_B, 30), fill=FAST, anchor="ma")

    name_pill(d, 110, 896)
    return img


def frame_outro(scene, shot_dir, band):
    img, d = base()
    kind_outro(scene, img, d)
    return img


RENDERERS = {
    "step": frame_step,
    "chapter": frame_chapter,
    "panel": frame_panel,
    "poster": frame_poster,
    "outro": frame_outro,
}


# ------------------------------------------------------------- scene list

def build_scenes(manifest):
    """Weave the captured frames together with the written script.

    The result is the running order of the video: title card, the tour of the
    tool, then every operation as one chapter frame plus one frame per step,
    then the two reference panels and the sign-off.
    """
    by_op = {}
    for item in manifest["frames"]:
        if item["kind"] == "step":
            by_op.setdefault(item["opKey"], []).append(item)

    scenes = [dict(
        key=anim_scenes.POSTER["key"], kind="poster",
        title=anim_scenes.POSTER["title"],
        narration=anim_scenes.POSTER["narration"],
        caption=caption(anim_scenes.POSTER["narration"]),
    )]

    for scene in anim_scenes.OPENING:
        scenes.append(dict(
            key=scene["key"], kind="panel", shot=scene["key"],
            title=scene["title"], narration=scene["narration"],
            caption=caption(scene["narration"]),
        ))

    for op in anim_scenes.OPS:
        steps = by_op.get(op["key"])
        if not steps:
            sys.exit("no frames captured for " + op["key"])
        # Name, group, cost and description come out of the page itself, so the
        # chapter card always says what the tool says.
        meta = manifest["ops"][op["key"]]
        scenes.append(dict(
            key=op["key"] + "-00", kind="chapter", shot=steps[0]["key"],
            title=op["title"], narration=op["intro"], caption=caption(op["intro"]),
            op_name=meta["name"], op_cost=meta["big"], op_blurb=meta["blurb"],
            group=meta["group"], steps=len(steps),
        ))
        for item in steps:
            scenes.append(dict(
                key=item["key"], kind="step", shot=item["key"],
                title=meta["name"], group=meta["group"],
                counter="step %d / %d" % (item["step"], item["total"]),
                narration=speechify(item["note"]),
                caption=caption(item["note"]),
            ))

    for scene in anim_scenes.CLOSING:
        scenes.append(dict(
            key=scene["key"], kind="panel", shot=scene["key"],
            title=scene["title"], narration=scene["narration"],
            caption=caption(scene["narration"]),
        ))

    scenes.append(dict(
        key=anim_scenes.OUTRO["key"], kind="outro",
        title=anim_scenes.OUTRO["title"], body=anim_scenes.OUTRO["body"],
        narration=anim_scenes.OUTRO["narration"],
        caption=caption(anim_scenes.OUTRO["narration"]),
    ))

    # How long each frame is held after its narration ends. A step is one small
    # move and the next one should follow promptly, the way it does when you
    # hold Step down; a card that has just made a point wants a beat after it.
    for scene in scenes:
        scene["pad"] = 0.35 if scene["kind"] == "step" else 0.9
    return scenes


def main():
    if len(sys.argv) < 5:
        sys.exit("usage: compose_frames.py <shot_dir> <manifest.json> "
                 "<out_dir> <scenes.json>")
    shot_dir, manifest_path, out_dir, scenes_path = sys.argv[1:5]
    os.makedirs(out_dir, exist_ok=True)

    with open(manifest_path) as fh:
        manifest = json.load(fh)
    scenes = build_scenes(manifest)

    for scene in scenes:
        img = RENDERERS[scene["kind"]](scene, shot_dir, manifest["band"])
        img.save(os.path.join(out_dir, scene["key"] + ".png"))

    with open(scenes_path, "w") as fh:
        json.dump(scenes, fh, indent=2)

    words = sum(len(re.sub(r"\[\[[^\]]*\]\]", " ", s["narration"]).split())
                for s in scenes)
    print("frames -> %s  (%d frames, %d spoken words, about %d minutes)"
          % (out_dir, len(scenes), words, round(words / 150)))


if __name__ == "__main__":
    main()

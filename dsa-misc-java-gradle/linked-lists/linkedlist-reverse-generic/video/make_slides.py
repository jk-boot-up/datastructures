#!/usr/bin/env python3
"""Render one 1920x1080 PNG slide per scene for the Singly Linked List video.

Scenes of kind "shot" are the exception: their picture is a screenshot of
docs/animation.html taken by capture_animation.mjs, so this script only places
it on the canvas and puts the video's own furniture back on top.
"""

import os
import sys
import matplotlib
from PIL import Image, ImageDraw, ImageFont

from scenes import SCENES

W, H = 1920, 1080

BG = (15, 23, 42)
PANEL = (30, 41, 59)
TEXT = (226, 232, 240)
MUTED = (148, 163, 184)
ACCENT = (167, 139, 250)
SLOW = (56, 189, 248)      # pointers drawn above the row
FAST = (251, 191, 36)      # pointers drawn below the row
PINK = (244, 114, 182)
RED = (248, 113, 113)
GREEN = (52, 211, 153)
LINE = (71, 85, 105)

FONT_DIR = os.path.join(os.path.dirname(matplotlib.__file__), "mpl-data", "fonts", "ttf")
SANS = os.path.join(FONT_DIR, "DejaVuSans.ttf")
SANS_B = os.path.join(FONT_DIR, "DejaVuSans-Bold.ttf")
MONO = os.path.join(FONT_DIR, "DejaVuSansMono.ttf")
MONO_B = os.path.join(FONT_DIR, "DejaVuSansMono-Bold.ttf")


def f(path, size):
    return ImageFont.truetype(path, size)


def base_slide():
    img = Image.new("RGB", (W, H), BG)
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, W, 8], fill=ACCENT)
    return img, d


def gradient(img, top, bottom):
    """A vertical wash, used by the poster and the sign-off card."""
    d = ImageDraw.Draw(img)
    for y in range(H):
        t = y / (H - 1)
        d.line([(0, y), (W, y)],
               fill=tuple(int(a + (b - a) * t) for a, b in zip(top, bottom)))


def footer(d, label):
    d.text((70, H - 58), label, font=f(SANS, 24), fill=(80, 94, 118))
    # No version numbers anywhere in this video: "Java", never "Java 21". A
    # version dates the video the moment the project is upgraded, while none of
    # what is being taught changes.
    d.text((W - 70, H - 58), "Generic Linked List  ·  Java",
           font=f(SANS, 24), fill=(80, 94, 118), anchor="ra")


def draw_title(d, text):
    d.text((100, 92), text, font=f(SANS_B, 62), fill=TEXT)
    d.line([(100, 190), (W - 100, 190)], fill=LINE, width=2)


def kind_title(scene, img, d):
    d.text((W // 2, 400), scene["title"], font=f(SANS_B, 104), fill=TEXT, anchor="ma")
    y = 580
    for ln in scene["body"]:
        d.text((W // 2, y), ln, font=f(SANS, 42), fill=MUTED, anchor="ma")
        y += 72
    d.line([(W // 2 - 220, 545), (W // 2 + 220, 545)], fill=ACCENT, width=4)


def kind_bullets(scene, img, d):
    draw_title(d, scene["title"])
    top = 275
    # A long list — the complexity table, for instance — is shrunk to fit
    # rather than allowed to run off the bottom of the slide. 40 px is the
    # floor the specification sets for body text at 360p, so the pitch is
    # what gives, and the type only follows it down a little.
    pitch = min(62, ((H - 120) - top) // max(1, len(scene["body"])))
    size = max(30, min(40, int(pitch * 0.66)))
    mono_size = max(24, int(size * 0.75))
    y = top
    for ln in scene["body"]:
        col = TEXT
        fnt = f(SANS, size)
        if ln.startswith("✗"):
            col = RED
        elif ln.startswith("✓"):
            col = GREEN
        elif ln.startswith("previous") or ln.startswith("current"):
            col = SLOW
        elif ln.startswith("nth from the end") or ln.startswith("hasCycle"):
            col = FAST
        elif "   " in ln.strip():
            # a multi-column line: mono keeps the columns lined up
            fnt = f(MONO, mono_size)
        d.text((110, y), ln, font=fnt, fill=col)
        y += pitch


def kind_quote(scene, img, d):
    draw_title(d, scene["title"])
    d.rectangle([100, 260, 112, 800], fill=ACCENT)
    y = 290
    for ln in scene["body"]:
        col = TEXT
        fnt = f(SANS, 44)
        if ln.startswith("—"):
            col, fnt = MUTED, f(SANS, 34)
        elif ln.startswith("In plain") or ln.startswith("The trick"):
            col, fnt = ACCENT, f(SANS_B, 42)
        d.text((150, y), ln, font=fnt, fill=col)
        y += 62


def fit_mono(lines, max_w, max_h, line_ratio, start=34, floor=16):
    """Largest mono font size where the block fits the given box."""
    for size in range(start, floor - 1, -1):
        lh = int(size * line_ratio)
        if lh * len(lines) + 56 > max_h:
            continue
        fnt = f(MONO_B, size)
        widest = max((fnt.getlength(ln) for ln in lines), default=0)
        if widest <= max_w:
            return size, lh
    return floor, int(floor * line_ratio)


def kind_code(scene, img, d):
    draw_title(d, scene["title"])
    lines = scene["body"].split("\n")
    top = 250
    avail_h = (H - 110) - top
    size, lh = fit_mono(lines, W - 272, avail_h, 1.52)
    box_h = lh * len(lines) + 56
    d.rounded_rectangle([100, top, W - 100, top + box_h],
                        radius=16, fill=(2, 6, 23), outline=LINE, width=2)
    y = top + 28
    for ln in lines:
        col = TEXT
        fnt = f(MONO, size)
        s = ln.strip()
        if s.startswith("//") or s.startswith("..."):
            col = (100, 180, 130)
        elif s.startswith("throw") or s.startswith("requireNonEmpty"):
            col = RED
        elif s.startswith("previous") or s.startswith("current"):
            col = SLOW
        elif "nextHop" in s or "beforeSlice" in s or "sliceTail" in s:
            col = FAST
        elif "sentinel" in s and s.startswith("Node<T>"):
            col = PINK
        elif s.startswith("while") or s.startswith("for "):
            col = PINK
            fnt = f(MONO_B, size)
        elif s.startswith("return"):
            col = GREEN
        elif s.startswith("public") or s.startswith("private") or s.startswith("final class"):
            col = ACCENT
            fnt = f(MONO_B, size)
        d.text((136, y), ln, font=fnt, fill=col)
        y += lh


def kind_console(scene, img, d):
    draw_title(d, scene["title"])
    lines = scene["body"].split("\n")
    top = 250
    size, lh = fit_mono(lines, W - 272, (H - 110) - top, 1.62, start=32)
    d.rounded_rectangle([100, top, W - 100, top + lh * len(lines) + 56],
                        radius=16, fill=(2, 6, 23), outline=LINE, width=2)
    y = top + 28
    for ln in lines:
        col = TEXT
        if ln.startswith("$"):
            col = MUTED
        elif ln.startswith("---") or ln.startswith("list "):
            col = MUTED
        elif "->" in ln:
            col = ACCENT
        elif ln.startswith("flip"):
            col = SLOW
        elif ln.startswith("stitch") or ln.startswith("result"):
            col = GREEN
        d.text((136, y), ln, font=f(MONO, size), fill=col)
        y += lh


def chain(d, values, y, above=(), below=(), back=(), nulled=(), highlight=(),
          scale=1.0, left=300):
    """Draw a linked list as boxes and arrows.

    `above` and `below` are lists of `(index, label)` pointer markers, drawn
    over and under the row so that two pointers on the same node stay legible.
    `back` is the set of node indexes whose arrow has been flipped to point at
    the node *before* them — that is what a reversal actually does, and seeing
    the arrow turn round is the whole point of the trace slides. `nulled` marks
    nodes whose `next` is now null, and `highlight` outlines the slice.

    `y` is the top of the boxes; `kind_list` leaves room for the markers.
    """
    box_w, box_h = int(190 * scale), int(110 * scale)
    gap = int(76 * scale)
    ptr = int(54 * scale)          # width of the next-pointer half of a node
    val_font = f(SANS_B, int(46 * scale))
    lbl_font = f(SANS_B, int(34 * scale))
    nul_font = f(SANS, int(30 * scale))

    total = len(values) * box_w + (len(values) - 1) * gap
    x = max(left, (W - total) // 2)
    centres, lefts = [], []
    for i, v in enumerate(values):
        centres.append(x + box_w // 2)
        lefts.append(x)
        # the node itself: value on the left, the next pointer on the right
        d.rounded_rectangle([x, y, x + box_w, y + box_h], radius=12,
                            fill=PANEL,
                            outline=ACCENT if i in highlight else LINE,
                            width=4 if i in highlight else 3)
        d.line([(x + box_w - ptr, y), (x + box_w - ptr, y + box_h)],
               fill=LINE, width=2)
        d.text((x + (box_w - ptr) // 2, y + box_h // 2), str(v),
               font=val_font, fill=TEXT, anchor="mm")
        if i in nulled or (i == len(values) - 1 and i not in back):
            d.text((x + box_w - ptr // 2, y + box_h // 2), "∅",
                   font=nul_font, fill=MUTED, anchor="mm")
        x += box_w + gap

    # Forward arrows, drawn in the gaps that no flipped arrow has claimed.
    ay = y + box_h // 2
    for i in range(len(values) - 1):
        if i in nulled or i in back or (i + 1) in back:
            continue
        ax = lefts[i] + box_w
        d.line([(ax, ay), (ax + gap - 14, ay)], fill=MUTED, width=3)
        d.polygon([(ax + gap - 14, ay - 10), (ax + gap - 14, ay + 10),
                   (ax + gap, ay)], fill=MUTED)

    # A flipped arrow: node i now points back at node i-1. Drawn in green,
    # because green is the part of the work that is already done.
    for i in back:
        if i == 0:
            continue
        ax = lefts[i]
        d.line([(ax, ay), (ax - gap + 14, ay)], fill=GREEN, width=4)
        d.polygon([(ax - gap + 14, ay - 11), (ax - gap + 14, ay + 11),
                   (ax - gap, ay)], fill=GREEN)

    for idx, label in above:
        if idx is None or idx >= len(centres):
            continue
        cx = centres[idx]
        d.polygon([(cx - 14, y - 40), (cx + 14, y - 40), (cx, y - 10)], fill=SLOW)
        d.text((cx, y - 44), label, font=lbl_font, fill=SLOW, anchor="md")
    for idx, label in below:
        if idx is None or idx >= len(centres):
            continue
        cx = centres[idx]
        d.polygon([(cx - 14, y + box_h + 40), (cx + 14, y + box_h + 40),
                   (cx, y + box_h + 10)], fill=FAST)
        d.text((cx, y + box_h + 46), label, font=lbl_font, fill=FAST, anchor="ma")
    return centres


def kind_list(scene, img, d):
    """One or more linked lists, with optional pointer markers."""
    draw_title(d, scene["title"])
    rows = scene["body"]["rows"]
    note = scene["body"].get("note")

    # A single list is drawn full size. A trace of several is scaled down, so
    # that one row's lower label never reaches into the next row's upper one,
    # and a four-step trace is scaled down again to fit between the title rule
    # and the footer at all.
    scale = 1.0 if len(rows) == 1 else 0.7 if len(rows) <= 3 else 0.55
    box_h = int(110 * scale)
    # A marker is a 30px triangle 10px clear of the box, then its label. The
    # triangle is a fixed size at any scale, so the margin cannot simply be
    # scaled with the boxes or the labels of adjacent rows run together.
    margin = 46 + int(34 * scale)
    pitch = margin * 2 + box_h

    # Centre the block of rows between the title rule and the footer.
    bottom = H - (120 if note else 90)
    y = 210 + max(0, (bottom - 210 - pitch * len(rows)) // 2) + margin

    # A full-size row is narrow enough that centring it would run the chain
    # straight over a long row label, so the label reserves its own width.
    left = 300
    for row in rows:
        if row.get("label"):
            lbl_font = f(SANS_B, int(40 * scale))
            left = max(left, 110 + int(lbl_font.getlength(row["label"])) + 50)

    for row in rows:
        if row.get("label"):
            d.text((110, y + box_h // 2), row["label"],
                   font=f(SANS_B, int(40 * scale)),
                   fill=row.get("colour", MUTED), anchor="lm")
        chain(d, row["values"], y,
              row.get("above", ()), row.get("below", ()),
              row.get("back", ()), row.get("nulled", ()),
              row.get("highlight", ()), scale, left)
        y += pitch

    if note:
        d.text((W // 2, H - 115), note, font=f(SANS_B, 38), fill=PINK, anchor="ma")


AUTHOR = "Jayasekhar Konduru"

# The poster doubles as the YouTube thumbnail, so everything on it has to
# survive being shrunk to about 320 pixels wide in a search result: few
# words, very large type, and strong colour contrast.
POSTER_TOP = (12, 44, 92)
POSTER_BOTTOM = (10, 18, 58)


def name_pill(d, x, y):
    """The author's name in a box, sized to the text. x=None centres it."""
    text = "by " + AUTHOR
    fnt = f(SANS_B, 54)
    w = int(fnt.getlength(text)) + 96
    if x is None:
        x = (W - w) // 2
    d.rounded_rectangle([x, y, x + w, y + 104], radius=52,
                        fill=(12, 18, 46), outline=SLOW, width=4)
    d.text((x + w // 2, y + 22), text, font=fnt, fill=SLOW, anchor="ma")


def kind_poster(scene, img, d):
    """Title card and YouTube thumbnail in one."""
    gradient(img, POSTER_TOP, POSTER_BOTTOM)
    d = ImageDraw.Draw(img)

    d.rectangle([0, 0, W, 14], fill=FAST)
    d.text((110, 88), "DATA STRUCTURES  -  JAVA", font=f(SANS_B, 36), fill=FAST)

    d.text((110, 156), "REVERSE A", font=f(SANS_B, 120), fill=TEXT)
    d.text((110, 296), "LINKED LIST", font=f(SANS_B, 120), fill=ACCENT)

    d.rectangle([110, 462, 620, 472], fill=PINK)

    # One box around the whole idea: the same three nodes, with every arrow
    # already turned round, and the sentence that says what that means.
    d.rounded_rectangle([110, 516, W - 110, 842], radius=26,
                        outline=ACCENT, width=4)

    # null <- [A|*] <- [B|*] <- [C|*] <- head. The arrows point backwards
    # because that is the entire operation: no node moves, every arrow flips.
    box_w, box_h, gap = 210, 130, 96
    left, top = 430, 566
    d.text((left + 3 * (box_w + gap) - 6, top - 54), "head",
           font=f(MONO_B, 34), fill=GREEN)
    for i, value in enumerate("ABC"):
        x = left + i * (box_w + gap)
        d.rounded_rectangle([x, top, x + box_w, top + box_h], radius=14,
                            fill=PANEL, outline=SLOW, width=4)
        d.line([(x + 62, top), (x + 62, top + box_h)], fill=SLOW, width=3)
        d.text((x + 62 + (box_w - 62) // 2, top + 30), value,
               font=f(SANS_B, 64), fill=TEXT, anchor="ma")
        d.text((x + 31, top + 40), "•", font=f(SANS_B, 54), fill=SLOW,
               anchor="ma")
        # The flipped arrow leaves this node's pointer half and runs left.
        ax = x
        d.line([(ax, top + box_h // 2), (ax - gap + 18, top + box_h // 2)],
               fill=GREEN, width=7)
        d.polygon([(ax - gap + 18, top + box_h // 2 - 18),
                   (ax - gap + 18, top + box_h // 2 + 18),
                   (ax - gap - 10, top + box_h // 2)], fill=GREEN)
    d.text((left - gap - 120, top + 40), "null", font=f(MONO_B, 44), fill=MUTED)

    d.text((W // 2, 758), "Same nodes. Every arrow flipped.",
           font=f(SANS_B, 54), fill=TEXT, anchor="ma")

    # Bottom left, on the same edge as the eyebrow, the title and the rule, and
    # clear of YouTube's furniture: the duration badge sits bottom right, and
    # the watched-progress bar covers the last forty pixels of the height.
    name_pill(d, 110, 896)


def kind_outro(scene, img, d):
    """The sign-off card: like, subscribe, and who made it."""
    gradient(img, POSTER_BOTTOM, POSTER_TOP)
    d = ImageDraw.Draw(img)

    d.rectangle([0, 0, W, 14], fill=FAST)

    d.text((W // 2, 150), scene["title"], font=f(SANS_B, 96), fill=TEXT, anchor="ma")
    d.line([(W // 2 - 240, 290), (W // 2 + 240, 290)], fill=PINK, width=6)

    labels = [("LIKE", GREEN), ("SUBSCRIBE", RED), ("SHARE", SLOW)]
    box_w, gap = 480, 60
    left = (W - (box_w * 3 + gap * 2)) // 2
    for i, (label, colour) in enumerate(labels):
        x = left + i * (box_w + gap)
        d.rounded_rectangle([x, 350, x + box_w, 490], radius=24,
                            fill=(12, 18, 46), outline=colour, width=5)
        d.text((x + box_w // 2, 388), label, font=f(SANS_B, 58),
               fill=colour, anchor="ma")

    y = 580
    for ln in scene["body"]:
        d.text((W // 2, y), ln, font=f(SANS, 42), fill=MUTED, anchor="ma")
        y += 66

    name_pill(d, None, 880)


def kind_shot(scene, img, d):
    """A screenshot of docs/animation.html, actually running.

    capture_animation.mjs has already framed the shot at 16:9 and rendered it
    at output resolution, so there is nothing to lay out here — only the two
    bits of furniture that tie a screenshot back into the video: the accent
    rule along the top, and a scrim under the footer so the page number stays
    readable over whatever the animation happens to be drawing.
    """
    shot_dir = os.environ.get("SHOT_DIR", os.path.join("build", "anim"))
    path = os.path.join(shot_dir, scene["key"] + ".png")
    if not os.path.exists(path):
        sys.exit(
            "missing %s\nRun ./build_video.sh, which captures the animation "
            "frames before rendering the slides." % path
        )

    shot = Image.open(path).convert("RGB")
    if shot.size != (W, H):
        # Chrome rounds a scaled clip to whole pixels, so a frame can come back
        # a pixel short. The encoder needs every input exactly the same size.
        shot = shot.resize((W, H), Image.LANCZOS)
    img.paste(shot, (0, 0))

    # Solid rather than translucent: the animation prints its own caption
    # ("source - highlighted line is the step you are watching") along the
    # very bottom of the page, and anything less than opaque leaves it
    # ghosting through the footer.
    d.rectangle([0, H - 104, W, H], fill=BG)

    d.rectangle([0, 0, W, 8], fill=ACCENT)


RENDERERS = {
    "shot": kind_shot,
    "poster": kind_poster,
    "outro": kind_outro,
    "title": kind_title,
    "bullets": kind_bullets,
    "quote": kind_quote,
    "code": kind_code,
    "console": kind_console,
    "list": kind_list,
}


def main():
    out_dir = sys.argv[1] if len(sys.argv) > 1 else "build"
    os.makedirs(out_dir, exist_ok=True)
    for i, scene in enumerate(SCENES, start=1):
        img, d = base_slide()
        RENDERERS[scene["kind"]](scene, img, d)
        if scene["kind"] not in ("title", "poster", "outro"):
            footer(d, "%d / %d" % (i, len(SCENES)))
        path = os.path.join(out_dir, scene["key"] + ".png")
        img.save(path)
        print("slide  ->", path)


if __name__ == "__main__":
    main()

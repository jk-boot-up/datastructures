"""Builds docs/animation.html for one structure in Java, C++ and C from one story.

A story is stories/<slug>.py with TITLE, SUBTITLE and story(v). v says which project the page is for:

    v.lang        "java", "cpp" or "c"          v.recursive, v.generic    True or False
    v.language    "Java", "C++" or "C"          v.remove                  "remove", or "delete" in C

story(v) returns the first picture and a list of steps, each made with step(...). A step names the
heading of the demo that it belongs to, and the page shows what the demo printed under it. Those
lines come from the project's own tested output, never from the story, so they cannot be wrong.
Pictures are the ones of dskit/structure.py.
"""

import hashlib
import importlib
import json
import os
import re
import sys
import tempfile
from pathlib import Path
from types import SimpleNamespace

from dskit import catalogue, structure
from videokit import animation, audio, config, narrate, tts

ROOT = Path(__file__).resolve().parents[2]
LANGS = {"java": ("dsa-gradle-java", "Java"), "cpp": ("dsa-c-plus-plus", "C++"), "c": ("dsa-c", "C")}
TEMPLATE = Path(structure.__file__).with_name("anim_template.html")
CLIPS = Path(os.environ["VIDEOKIT_HOME"]) / "animkit"
# The course voice, as in every project's videokit.toml: female, slow, with long pauses.
VOICE = config.Settings(engine="piper", voice="en_US-amy-medium", speed=0.8, sentence_gap=0.7, pause_scale=1.5)
# A page never says which version of a project it is, or which release of a language.
NUMBERED = re.compile(r"\bv[1-4]\b|\bversion \w+\b|\b(Java|JUnit|Gradle|C) ?\d|\bC\+\+ ?\d\d|\bline \d|\b(first|second|third) (act|demo)\b", re.I)


def step(heading, title, say, picture, caption="", show=None):
    """show: parts of the printed lines to show, when the whole section is too much for one step.

    "a|b" stands for a line with a or with b, where the languages use different words."""
    return SimpleNamespace(heading=heading, title=title, say=" ".join(say.split()), picture=picture,
                           caption=caption, show=show)


def words(heading):
    """The words of a heading, to compare it with the name of a test in DemoRunsTest."""
    return re.sub(r"[^a-z0-9]", "", heading.lower())


def printed(pdir, lang):
    """{heading: lines} of what the demo prints, from the project's recorded output."""
    out = {}
    if lang == "java":
        test = next(pdir.glob("src/test/java/**/DemoRunsTest.java")).read_text()
        for name, body in re.findall(r"@Test\s+void (\w+)\(\) \{(.*?)\n    \}", test, re.S):
            out[words(name)] = [json.loads('"%s"' % t).strip() for t in re.findall(r'prints\("((?:[^"\\]|\\.)*)"\)', body)]
        return out
    for part in (pdir / "tests" / "expected-output.txt").read_text().strip().split("\n\n"):
        head, *lines = part.split("\n")
        out[words(head)] = [t.strip() for t in lines]
    return out


def console(s, sections, where):
    heading = next((words(h) for h in s.heading.split("|") if words(h) in sections), None)     # "a|b": either heading
    if heading is None:
        raise SystemExit("animkit: %s prints no %r; it has %s" % (where, s.heading, list(sections)))
    lines = sections[heading]
    for want in s.show or []:
        if not any(w in t for t in lines for w in want.split("|")):
            raise SystemExit("animkit: %s does not print %r under %r" % (where, want, s.heading))
    return [[t, ""] for t in lines if not s.show or any(w in t for want in s.show for w in want.split("|"))]


def projects(slug):
    """(folder, v) of every finished project of a structure, in all three languages."""
    for lang, (course, language) in LANGS.items():
        base = ROOT / course
        for pdir in sorted(base.glob("*/[0-9][0-9]-*")):
            m = re.fullmatch(r"\d\d-(.+?)(?:-v(\d))?", pdir.name)
            if m.group(1) != slug:
                continue
            kinds = [k[0] if isinstance(k, tuple) else k for k in catalogue.versions(slug)]
            kind = kinds[int(m.group(2) or 1) - 1]
            yield pdir, SimpleNamespace(lang=lang, language=language, recursive="recursive" in kind,
                                        generic="generic" in kind, remove="delete" if lang == "c" else "remove")


def clip(text):
    """The path of the spoken text. The same words are voiced once, for all languages and versions."""
    CLIPS.mkdir(parents=True, exist_ok=True)
    path = CLIPS / (hashlib.sha1((VOICE.voice_id() + "\n" + text).encode()).hexdigest()[:16] + ".m4a")
    if not path.exists():
        clip.engine = getattr(clip, "engine", None) or tts.from_settings(VOICE)
        samples, _ = narrate.speak(clip.engine, text, VOICE.sentence_gap, VOICE.pause_scale)
        with tempfile.TemporaryDirectory() as tmp:
            import soundfile
            wav, done = Path(tmp) / "s.wav", Path(tmp) / "s.m4a"
            soundfile.write(wav, samples, clip.engine.sample_rate)
            audio.encode(wav, done, audio.loudnorm_filter(wav, VOICE.loudness, VOICE.true_peak), "64k")
            os.replace(done, path) if done.stat().st_dev == CLIPS.stat().st_dev else path.write_bytes(done.read_bytes())
        clip.voiced = getattr(clip, "voiced", 0) + 1
    return path


def build(slug, voiced):
    module = importlib.import_module("stories." + slug.replace("-", "_"))
    pages = 0
    for pdir, v in projects(slug):
        where = str(pdir.relative_to(ROOT))
        if where in getattr(module, "KEEP", ()):
            continue
        sections = printed(pdir, v.lang)
        hero, steps = module.story(v)
        for s in steps:
            bad = NUMBERED.search(s.say + " " + s.title + " " + s.caption)
            if bad or narrate.FORBIDDEN.search(s.say):
                raise SystemExit("animkit: %s: %r may not be said (%s)" % (where, bad and bad.group(), s.title))
        title = "%s in %s" % (module.TITLE, v.language)
        data = [dict(label=s.title, narration=s.say, caption=s.caption, svg=structure.svg(s.picture),
                     console=console(s, sections, where)) for s in steps]
        html = (TEMPLATE.read_text().replace("__TITLE__", title).replace("__SUBTITLE__", module.SUBTITLE)
                .replace("__STEPS__", json.dumps(data, indent=1, ensure_ascii=False))
                .replace("__START_SVG__", json.dumps(structure.svg(hero), ensure_ascii=False)))
        docs = pdir / "docs"
        docs.mkdir(exist_ok=True)
        (docs / "animation.html").write_text(animation.inject(html, [s.say for s in steps]))
        if voiced:
            out = docs / "audio"
            out.mkdir(exist_ok=True)
            for old in out.glob("step-*.m4a"):
                old.unlink()
            for n, s in enumerate(steps, 1):
                os.link(clip(s.say), out / ("step-%d.m4a" % n))
        pages += 1
    print("%s: %d pages, %d new clips" % (slug, pages, getattr(clip, "voiced", 0)))
    if not pages:
        raise SystemExit("animkit: no projects for %r" % slug)


# Pages of the older courses, whose steps depend on what the viewer types.
LIVE = ("dsa-misc-java-gradle/*/*/docs/animation.html", "dsa-java-maven/*/*/docs/animation.html")


def controls():
    n = 0
    for course, _ in LANGS.values():
        for page in sorted((ROOT / course).glob("*/*/docs/animation.html")):
            page.write_text(animation.inject(page.read_text(), animation.steps(page)))
            n += 1
    script = "%s\n<script>\n%s</script>\n%s\n" % (animation.BEGIN, Path(__file__).with_name("web").joinpath("live.js").read_text(), animation.END)
    for pattern in LIVE:
        for page in sorted(ROOT.glob(pattern)):
            html = animation.BLOCK.sub("", page.read_text())
            i = html.lower().rfind("</body>")
            page.write_text(html[:i] + script + html[i:])
            n += 1
    print("%d pages have the newest controls" % n)
    check()


def check():
    """Every animation page of the repository must have the audio switch and the three themes."""
    pages = [p for p in sorted(ROOT.glob("dsa-*/*/*/docs/animation.html"))]
    bad = [p for p in pages for t in [p.read_text()]
           if not ("Audio: off" in t and "☀ Light" in t and "◐ Medium" in t and "☾ Dark" in t and animation.BEGIN in t)]
    for p in bad:
        print("no audio switch or themes: %s" % p.relative_to(ROOT))
    if bad:
        raise SystemExit(1)
    print("%d animation pages, all with an audio switch and three themes" % len(pages))


def main(argv):
    cmd, slugs = (argv or ["help"])[0], argv[1:]
    if cmd in ("build", "pages") and slugs:
        for slug in slugs:
            build(slug, cmd == "build")
        check()
    elif cmd == "controls":
        controls()
    elif cmd == "check":
        check()
    elif cmd == "guides" and slugs:
        import guides
        for slug in [e[1] for e in catalogue.ENTRIES] if slugs == ["all"] else slugs:
            guides.build(slug)
    elif cmd == "missing":
        have = {p.stem.replace("_", "-") for p in (Path(__file__).parent / "stories").glob("*.py")}
        print("\n".join(e[1] for e in catalogue.ENTRIES if e[1] not in have))
    else:
        print("usage: see tools/animkit/animkit.sh")


if __name__ == "__main__":
    sys.modules["animkit"] = sys.modules["__main__"]
    main(sys.argv[1:])

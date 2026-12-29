"""Writes the documents of a project that has no ds.toml story of its own.

    tools/animkit/animkit.sh guides <slug>...      (or: guides all)

    README.md                what the structure is, how to run it, what it costs, its operations in code
    docs/<name>-explained.md the story of the animation, with its pictures and what the demo prints
    docs/images/*.svg        the pictures

Nothing is typed in by hand: the descriptions are the comments of the code, the story is the one of
the animation, and every printed line comes from the demo itself, so none of them can disagree.
"""

import importlib
import re
import shutil
import subprocess
import tempfile
from functools import lru_cache
from html import escape

from animkit import ROOT, console, printed, projects
from dskit import catalogue, structure

HELPERS = re.compile(r"(?i)^(costs|mixed|lines|check|stepcounter|step_counter|steps|demo)$|demo$")
FENCE = {"java": "java", "cpp": "cpp", "c": "c"}
KINDS = {(False, False): "with loops, for one type of element", (True, False): "recursively, for one type of element",
         (False, True): "with loops, for any type of element", (True, True): "recursively, for any type of element"}


def standalone(picture):
    """The picture as a file: fixed colours and a dark background, so it reads on any page."""
    svg = re.sub(r"var\(--[\w-]+, *([^()]+)\)", r"\1", structure.svg(picture))
    w, h = (float(t) for t in re.search(r'viewBox="0 0 ([\d.]+) ([\d.]+)"', svg).groups())
    head = '<svg xmlns="http://www.w3.org/2000/svg" viewBox="-20 -20 %g %g" width="%g" height="%g" role="img">' % (w + 40, h + 40, w + 40, h + 40)
    back = '<rect x="-20" y="-20" width="%g" height="%g" rx="12" fill="#0f172a"/>' % (w + 40, h + 40)
    return head + back + svg[svg.index(">") + 1:] + "\n"


def plain(comment):
    """The paragraphs of a /** ... */ comment, without its marks."""
    text = re.sub(r"(?m)^\s*\* ?", "", comment.strip()[3:-2]).strip()
    text = re.sub(r"(?s)(^|\s)@(param|throws|return)\b.*", "", text)
    text = re.sub(r"\{@(?:code|link|literal) ([^}]*)\}", r"`\1`", text).replace("<p>", "")
    text = re.sub(r"</?(?:b|i|em|strong|ul|ol|li|p)>", "", text)
    return [" ".join(p.split()) for p in re.split(r"\n\s*\n", text) if p.strip()]


def md(text):
    return re.sub(r"<(?=[\w/])", "&lt;", text) if "`" not in text else text


def body(code, start):
    """The function that begins at start, up to its closing brace; None for a declaration."""
    depth, i = 0, start
    while i < len(code):
        two = code[i:i + 2]
        if two == "/*":
            i = code.index("*/", i) + 2
            continue
        if two == "//":
            i = code.index("\n", i)
            continue
        if code[i] in "\"'":
            quote, i = code[i], i + 1
            while code[i] != quote:
                i += 2 if code[i] == "\\" else 1
        elif code[i] == ";" and depth == 0:
            return None
        elif code[i] == "{":
            depth += 1
        elif code[i] == "}":
            depth -= 1
            if depth == 0:
                return code[start:i + 1]
        i += 1
    return None


def definition(path, declared):
    """The function that a header only declares, from the .c or .cpp file beside it."""
    name = re.search(r"(\w+)\s*\(", declared)
    beside = path.with_suffix({".h": ".c", ".hpp": ".cpp"}.get(path.suffix, ".none"))
    if not name or not beside.exists():
        return None
    code = beside.read_text()
    m = re.search(r"(?m)^[A-Za-z][^\n;{}()]*\b%s\s*\([^;{}]*\)[^;{}()]*\{" % name.group(1), code)
    return m and body(code, m.start())


def functions(path):
    """(name, comment, source) of every function of a file that has a comment."""
    code = path.read_text()
    for m in re.finditer(r"/\*\*(?:(?!\*/).)*\*/\n", code, re.S):
        source = body(code, m.end())
        if source is None:                       # only declared here, and written in the file beside it
            source = definition(path, code[m.end():code.find(";", m.end())])
            name = source and re.search(r"(\w+)\s*\(", source)
            if name:
                yield name.group(1), " ".join(plain(m.group())), source
            continue
        head = re.sub(r"(?m)^\s*(@\w+(\(.*\))?|template *<.*>)\s*$", "", source.split("{")[0]).strip()
        if re.match(r"(?:(?:public|private|protected|static|final|abstract|sealed) +)*(class|struct|enum|record|interface|typedef|union|namespace)\b", head):
            continue
        name = re.search(r"(operator\S+|~?\w+)\s*\(", head)
        if name:
            indent = re.match(r"[ \t]*", code[m.end():]).group()
            whole = code[m.start():m.end() + len(source)]
            first = re.search(r"[ \t]*$", code[:m.start()]).group()
            lines = [t[len(indent):] if t.startswith(indent) else t for t in (first + whole).split("\n")]
            yield name.group(1), " ".join(plain(m.group())), "\n".join(lines)


def sources(pdir, lang):
    base = pdir / "src" / ("main" if lang == "java" else "")
    files = sorted(p for p in base.rglob("*") if p.suffix in (".java", ".cpp", ".hpp", ".c", ".h"))
    return files


def intro(pdir, lang, slug):
    """The description at the top of the structure's own file: the longest one of the project's main files."""
    best = []
    for path in sources(pdir, lang):
        if HELPERS.search(path.stem) or path.suffix in (".c", ".cpp"):
            continue
        for m in re.finditer(r"/\*\*(?:(?!\*/).)*\*/\n(?=\s*(?:@\w+(?:\([^\n]*\))?\s*)*(?:#ifndef|#pragma|#include|template|(?:public |final |abstract |sealed )*(?:class|record|interface)\b|(?:class|struct)\b))", path.read_text(), re.S):
            text = plain(m.group())
            if sum(map(len, text)) > sum(map(len, best)):
                best = text
    if not best:
        raise SystemExit("guides: no description in %s" % pdir)
    return best


def first_comment(path):
    m = re.search(r"/\*\*(?:(?!\*/).)*\*/", path.read_text(), re.S)
    text = plain(m.group())[0] if m and plain(m.group()) else ""
    return re.split(r"(?<=[.:]) (?=[A-Z])", text)[0]


@lru_cache(None)
def output(pdir, lang):
    """Everything the demo prints. The C and C++ demos are recorded; the Java one is compiled and run."""
    if lang != "java":
        return (pdir / "tests" / "expected-output.txt").read_text().rstrip()
    files = [str(p) for p in sources(pdir, lang)]
    main = re.search(r"mainClass = '([\w.]+)'", (pdir / "build.gradle").read_text()).group(1)
    with tempfile.TemporaryDirectory() as tmp:
        subprocess.run(["javac", "-d", tmp, *files], check=True, capture_output=True, text=True)
        done = subprocess.run(["java", "-Xmx512m", "-Xss1m", "-cp", tmp, main], check=True, capture_output=True, text=True)
    text = done.stdout.rstrip()
    tests = next(pdir.glob("src/test/java/**/DemoRunsTest.java")).read_text()
    for want in re.findall(r'prints\("((?:[^"\\]|\\.)*)"\)', tests):
        if want.encode().decode("unicode_escape").encode("latin-1", "ignore").decode("utf-8", "ignore").strip() not in text and want.replace('\\"', '"').strip() not in text:
            raise SystemExit("guides: %s does not print %r" % (pdir, want))
    return text


def sections(text):
    for part in text.split("\n\n"):
        head, *lines = part.strip("\n").split("\n")
        yield head, lines


def cost_lines(text):
    """What the demo prints about the best, average and worst case, and about space."""
    out = [t.strip() for _, lines in sections(text) for t in lines if re.search(r"\bbest\b.*\bworst\b|O\(|^\s*space\b", t)]
    return list(dict.fromkeys(out))


def cell(text):
    return md(text).replace("|", "\\|")


def write(pdir, v, slug, module, siblings, before, after):
    entry = next(e for e in catalogue.ENTRIES if e[1] == slug)
    category = dict(catalogue.CATEGORIES)[entry[0]]
    text = output(pdir, v.lang)
    said = printed(pdir, v.lang)
    where = str(pdir.relative_to(ROOT))
    hero, steps = module.story(v)
    images = pdir / "docs" / "images"
    if images.exists():
        shutil.rmtree(images)
    images.mkdir(parents=True)
    (images / "structure.svg").write_text(standalone(hero))
    files = sources(pdir, v.lang)
    own = [p for p in files if not HELPERS.search(p.stem)]
    title = module.TITLE

    found = [(n, c, s, p) for p in own for n, c, s in functions(p)]
    found = [(n, c, s, p if s.strip().split("\n")[-1] and all(t.strip() in p.read_text() for t in s.split("\n")) else p.with_suffix({".h": ".c", ".hpp": ".cpp"}[p.suffix])) for n, c, s, p in found]
    ops = [f for f in found if "O(" in f[1]]
    rest = [f for f in found if "O(" not in f[1] and len(f[2]) > 250]

    explained = "%s-explained.md" % pdir.name[3:]
    run, test = (("./gradlew run", "./gradlew test") if v.lang == "java" else ("make run", "make test"))
    out = ["# %s in %s" % (title, v.language), "", "**%s**" % module.SUBTITLE, "",
           "![%s](docs/images/structure.svg)" % title, ""]
    for p in intro(pdir, v.lang, slug):
        out += [md(p), ""]
    out += ["## The example", "", "%s. The demo follows this one example from beginning to end:" % entry[3].rstrip("."), "",
            "| What happens | What we see |", "| --- | --- |"]
    out += ["| %s | %s |" % (cell(head), cell(next((t.strip() for t in lines if t.strip()), ""))) for head, lines in sections(text)]
    out += ["", "- **[The story, step by step](docs/%s)**, with a picture for each step and what the demo prints" % explained,
            "- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme."
            " Open it from a copy of the repository on your computer.", "",
            "## Run it", "", "```bash", "%s      # the demo" % run.ljust(16), "%s      # the tests, which also check what the demo prints" % test.ljust(16), "```", ""]
    costs = cost_lines(text)
    out += ["## What it costs: best, average and worst case", ""]
    if ops:
        out += ["| Operation | What it does, and its cost in time and space |", "| --- | --- |"]
        out += ["| `%s` | %s |" % (n, cell(c)) for n, c, _, _ in ops]
        out += [""]
    if costs:
        out += ["The demo measures it, and prints:", "", "```text", *costs, "```", ""]
    if v.recursive:
        out += ["Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.", ""]
    show = (ops or rest)[:6]
    if show:
        out += ["## The operations in code", ""]
        for n, _, s, p in show:
            out += ["### `%s`" % n, "", "```" + FENCE[v.lang], s, "```", "", "From [%s](%s)." % (p.name, p.relative_to(pdir)), ""]
        helpers = [f for f in (rest if ops else []) if f[2] not in {x[2] for x in show}][:4]
        if helpers:
            out += ["### The functions they use", ""]
            for n, _, s, p in helpers:
                out += ["```" + FENCE[v.lang], s, "```", ""]
    out += ["## The files", "", "| File | What is in it |", "| --- | --- |"]
    tests = sorted(p for p in (pdir / ("src/test" if v.lang == "java" else "tests")).rglob("*") if p.is_file())
    for p in files + tests:
        what = "What the demo has to print" if p.name == "expected-output.txt" else first_comment(p)
        if p in tests and re.match(r"(?i)test_|.*Test\.java$", p.name) and p.name != "DemoRunsTest.java":
            what = "The tests: every behaviour of the structure, and its edge cases"
        if not what:
            what = "The tests" if p in tests else "The demo" if re.search("(?i)demo", p.stem) else "Declarations for the file with the same name" if p.suffix in (".h", ".hpp") else ""
        out.append("| [%s](%s) | %s |" % (p.name, p.relative_to(pdir), cell(what)))
    if len(siblings) > 1:
        out += ["", "## The same structure, written in other ways", "", "| Project | How it is written |", "| --- | --- |"]
        for q, w in siblings:
            here = q == pdir
            out.append("| %s | %s%s |" % ("**%s**" % q.name if here else "[%s](../%s)" % (q.name, q.name), KINDS[w.recursive, w.generic], " (this project)" if here else ""))
    steps_nav = " · ".join(t for t in (before and "Before this: [%s](%s)" % before, after and "Next: [%s](%s)" % after,
                                       "[All projects](../../index.md)") if t)
    out += ["", "---", "", "%s. %s" % (category, steps_nav), ""]
    (pdir / "README.md").write_text("\n".join(out))

    doc = ["# %s, explained" % title, "", "**%s**" % module.SUBTITLE, "",
           "This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.", ""]
    names, drawn = {}, {}
    for s in steps:
        svg = standalone(s.picture)
        name = drawn.get(svg)
        if name is None:
            base = re.sub(r"[^a-z0-9]+", "-", s.title.lower()).strip("-")[:60]
            names[base] = names.get(base, 0) + 1
            name = drawn[svg] = base + (chr(96 + names[base]) if names[base] > 1 else "") + ".svg"
            (images / name).write_text(svg)
        doc += ["## %s" % s.title, "", "![%s](images/%s)" % (escape(s.caption or s.title).replace("[", "(").replace("]", ")"), name), ""]
        if s.caption:
            doc += ["*%s*" % md(s.caption).replace("*", "\\*"), ""]
        doc += [md(re.sub(r"\s*Thanks for watching[.!]?", "", s.say)), ""]
        lines = [t for t, _ in console(s, said, where)]
        if lines:
            doc += ["```text", *lines, "```", ""]
    doc += ["## Everything the demo prints", "", "```text", text, "```", "", "[Back to the project](../README.md)", ""]
    (pdir / "docs" / explained).write_text("\n".join(doc))


def documented(pdir):
    """True for a project whose documents dskit makes from its ds.toml."""
    toml = pdir / "ds.toml"
    return toml.exists() and "TODO" not in toml.read_text()


def build(slug):
    module = importlib.import_module("stories." + slug.replace("-", "_"))
    every = list(projects(slug))
    order = [e[1] for e in catalogue.ENTRIES]
    i, n = order.index(slug), 0
    for pdir, v in every:
        if documented(pdir):
            continue
        course = pdir.parents[1]

        def beside(k):
            if not 0 <= k < len(order):
                return None
            cat = catalogue.ENTRIES[k][0]
            q = next(p for p in sorted((course / cat).glob("[0-9][0-9]-*")) if re.fullmatch(r"\d\d-%s(-v1)?" % re.escape(order[k]), p.name))
            return catalogue.ENTRIES[k][2], "../../%s/%s" % (cat, q.name)

        write(pdir, v, slug, module, [(q, w) for q, w in every if w.lang == v.lang], beside(i - 1), beside(i + 1))
        n += 1
    print("%s: documents of %d projects" % (slug, n))

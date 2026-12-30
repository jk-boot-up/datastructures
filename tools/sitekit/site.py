#!/usr/bin/env python3
"""Builds the website's front page, index.html, from the index.md of the three courses, START-HERE.md and the projects' READMEs.

    python3 tools/sitekit/site.py            write index.html
    python3 tools/sitekit/site.py check      only say whether index.html is up to date, and whether something is missing
"""
import html
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
GITHUB = "https://github.com/jk-boot-up/datastructures"
COURSES = [("java", "Java", "dsa-gradle-java"), ("cpp", "C++", "dsa-c-plus-plus"), ("c", "C", "dsa-c")]
ROW = re.compile(r"^\|(?: *\d+ *\|)? *\[([^\]]+)\]\(([a-z-]+/[a-z0-9-]+)/README\.md\) *\| *([^|]*?) *\|", re.M)
NAME = re.compile(r"^(.*?)(?: v\d)?(?: \(([^)]*)\))?$")


def course(folder):
    """The categories of a course's index.md: title and projects, each with its path, name, form and worked example."""
    result = []
    for part in re.split(r"^## ", (ROOT / folder / "index.md").read_text(), flags=re.M)[1:]:
        rows = []
        for name, path, example in ROW.findall(part):
            structure, form = NAME.match(name).groups()
            rows.append({"path": path, "name": structure, "form": form or "", "example": example})
        if rows:
            result.append((part.partition("\n")[0].strip(), rows))
    return result


def idea(path):
    """The one sentence in bold at the top of a README."""
    found = re.search(r"^\*\*(.+)\*\*$", (ROOT / path / "README.md").read_text(), re.M)
    return found.group(1).replace("`", "") if found else ""


def structures(rows):
    """The projects that are forms of one structure belong together: 01-static-array-v1, -v2 and so on."""
    result = {}
    for row in rows:
        result.setdefault(re.sub(r"-v\d$", "", row["path"]), []).append(row)
    return result


def anchor(title):
    return re.sub(r"[^a-z]+", "-", title.lower()).strip("-")


def start():
    """What START-HERE.md of the Java course explains, and where each course begins."""
    text = (ROOT / COURSES[0][2] / "START-HERE.md").read_text()
    intro = " ".join(re.split(r"^#+ .*$", text, flags=re.M)[2].strip().split("\n\n")[0].split()).replace("**", "")
    ideas = re.findall(r"^## \d+\. (.+)$", text, re.M)
    return intro, ideas


def build():
    e = html.escape
    courses = {key: course(folder) for key, _, folder in COURSES}
    cards, chips, watch, count = [], [], 0, 0
    for title, rows in courses["java"]:
        chips.append('<a href="#%s">%s</a>' % (anchor(title), e(title)))
        cards.append('<section class="cat" id="%s"><h2>%s</h2><div class="cards">' % (anchor(title), e(title)))
        for base, forms in structures(rows).items():
            count += 1
            parts = []
            for key, language, folder in COURSES:
                lines = []
                for row in [r for _, rs in courses[key] for r in rs if re.sub(r"-v\d$", "", r["path"]) == base]:
                    path = folder + "/" + row["path"]
                    page = path + "/docs/animation.html"
                    form = row["form"]
                    label = "%s in %s%s" % (row["name"], language, ", " + form.lower() if form else "")
                    go = ""
                    if (ROOT / page).exists():
                        watch += 1
                        go = '<a class="go" href="%s" aria-label="Watch %s">▶ Watch</a>' % (page, e(label))
                    lines.append('<li><span>%s</span>%s<a href="%s/tree/main/%s" aria-label="Code of %s">Code</a></li>' % (
                        e(form), go, GITHUB, path, e(label)))
                parts.append('<ul class="forms %s">%s</ul>' % (key, "".join(lines)))
            cards.append('<article class="card"><h3>%s</h3><p>%s</p><p class="scene">%s</p>%s</article>' % (
                e(forms[0]["name"]), e(idea(COURSES[1][2] + "/" + forms[0]["path"])), e(forms[0]["example"]), "".join(parts)))
        cards.append("</div></section>")
    intro, ideas = start()
    begin = []
    for key, language, folder in COURSES:
        page = folder + "/START-HERE.html"
        if (ROOT / page).exists():
            begin.append('<a href="%s">Start here, for %s</a>' % (page, language))
    learn = '<p>%s</p><ul>%s</ul><p>%s</p>' % (e(intro), "".join("<li>%s</li>" % e(i) for i in ideas), " · ".join(begin))
    values = {"__COUNT__": str(count), "__WATCH__": str(watch), "__GITHUB__": GITHUB, "__CHIPS__": "".join(chips), "__LEARN__": learn,
              "__LANGUAGES__": "".join('<button data-lang="%s">%s</button>' % (k, l) for k, l, _ in COURSES), "__CARDS__": "\n".join(cards)}
    page = (pathlib.Path(__file__).parent / "template.html").read_text()
    for key, value in values.items():
        page = page.replace(key, value)
    return page, courses, count


def main():
    page, courses, count = build()
    problems, total = [], 0
    shapes = {}
    for key, _, folder in COURSES:
        listed = {r["path"] for _, rows in courses[key] for r in rows}
        there = {str(p.parent.relative_to(ROOT / folder)) for p in (ROOT / folder).glob("*/[0-9][0-9]-*/README.md")}
        problems += ["not in %s/index.md: %s" % (folder, p) for p in sorted(there - listed)]
        problems += ["in %s/index.md, but there is no such project: %s" % (folder, p) for p in sorted(listed - there)]
        problems += ["no animation: %s/%s" % (folder, p) for p in sorted(listed) if not (ROOT / folder / p / "docs/animation.html").exists()]
        shapes[folder] = listed
        total += len(listed)
    for folder, listed in shapes.items():
        problems += ["only in %s, not in every course: %s" % (folder, p) for p in sorted(listed - set.intersection(*shapes.values()))]
    problems += ["a link of the front page leads nowhere: " + h for h in sorted(set(re.findall(r'href="([^"#:]+)"', page))) if not (ROOT / h).exists()]
    out = ROOT / "index.html"
    if sys.argv[1:] == ["check"]:
        if not out.exists() or out.read_text() != page:
            problems.append("index.html is old: run python3 tools/sitekit/site.py")
    else:
        out.write_text(page)
    print("\n".join(problems) or "%d structures, %d projects, all listed" % (count, total))
    sys.exit(1 if problems else 0)


if __name__ == "__main__":
    main()

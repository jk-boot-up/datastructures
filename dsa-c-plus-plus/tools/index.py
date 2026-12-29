"""Writes index.md: every project of the C++ course in learning order, and whether it is done.

    python3 tools/index.py
"""

from pathlib import Path

import catalogue

ROOT = Path(__file__).resolve().parents[1]


def build():
    rows = [(c, s, t, ex, all((ROOT / c / catalogue.folder(c, s) / f).exists() for f in ("src", "README.md", "docs/animation.html")))
            for c, s, t, ex in catalogue.all_entries()]
    ready = sum(r[4] for r in rows)
    out = ["# Data Structures in C++ \u2014 Course Index", "",
           "Every classic data structure as its own C++20 project with a Makefile, built from scratch. The rules every "
           "project follows are in [PLAN.md](PLAN.md).", "",
           "**%d of %d projects are done.** Each has its code and tests, a written story with pictures, and a narrated animation." % (ready, len(rows))]
    for cat, name in catalogue.CATEGORIES:
        out += ["", "## %s" % name, "", "| Project | Worked example | Status |", "| --- | --- | --- |"]
        for c, s, t, ex, there in (r for r in rows if r[0] == cat):
            path = "%s/%s" % (c, catalogue.folder(c, s))
            label = "[%s](%s/README.md)" % (t, path) if there else t
            out.append("| %s | %s | %s |" % (label, ex, "done · [explained](%s/docs/%s-explained.md) · [animation](%s/docs/animation.html)" % (path, path.split("/")[1][3:], path) if there else "planned"))
    (ROOT / "index.md").write_text("\n".join(out) + "\n")
    return ready, len(rows)


if __name__ == "__main__":
    print("%d of %d done" % build())

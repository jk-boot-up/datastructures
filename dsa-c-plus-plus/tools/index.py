"""Writes index.md: every project of the C++ course in learning order, and whether its code is there yet.

    python3 tools/index.py
"""

from pathlib import Path

import catalogue

ROOT = Path(__file__).resolve().parents[1]


def build():
    rows = [(c, s, t, ex, (ROOT / c / catalogue.folder(c, s) / "src").exists())
            for c, s, t, ex in catalogue.all_entries()]
    ready = sum(r[4] for r in rows)
    out = ["# Data Structures in C++ \u2014 Course Index", "",
           "Every classic data structure as its own C++20 project with a Makefile, built from scratch. The rules every "
           "project follows are in [PLAN.md](PLAN.md).", "",
           "**Code ready for %d of %d projects.** Each has a narrated animation; documents and videos come later." % (ready, len(rows))]
    for cat, name in catalogue.CATEGORIES:
        out += ["", "## %s" % name, "", "| Project | Worked example | Status |", "| --- | --- | --- |"]
        for c, s, t, ex, there in (r for r in rows if r[0] == cat):
            path = "%s/%s" % (c, catalogue.folder(c, s))
            label = "[%s](%s/%s/src)" % (t, c, catalogue.folder(c, s)) if there else t
            out.append("| %s | %s | %s |" % (label, ex, "code ready" + (" · [animation](%s/docs/animation.html)" % path if (ROOT / path / "docs/animation.html").exists() else "") if there else "planned"))
    (ROOT / "index.md").write_text("\n".join(out) + "\n")
    return ready, len(rows)


if __name__ == "__main__":
    print("code ready for %d of %d" % build())

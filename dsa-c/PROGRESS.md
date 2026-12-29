# Progress — resume here

Working notes for continuing the C course across sessions. The plan and every standing rule are in
[PLAN.md](PLAN.md); the live status per project is in [index.md](index.md)
(`tools/dskit/dskit.sh index`).

## How to build

```bash
cd /Users/jk/gitbase/datastructures/dsa-c
tools/dskit/dskit.sh next                     # the next catalogue entry with no project yet
tools/dskit/dskit.sh scaffold <slug> <module>  # Makefile, src/, tests/ (check harness), video/
tools/dskit/dskit.sh build <slug>             # docs, make test + make run, thumbnail, video, animation, index
```

Per project: write `src/<module>.[ch]` (pure textbook code), `src/demo.c` (a `main` that prints the
story with `printf`), `tests/test_<module>.c` (`void run_tests(void)` with `RUN(...)` and
`CHECK...`), then record the golden output with `make build/demo && ./build/demo >
tests/expected-output.txt` (use `ulimit -s 8192` first for recursive projects), and write
`ds.toml`. A project is **done** when `docs/youtube.md` exists.

## The standard

- No instrumentation in the structure's code; the demo works counts out from return values, from
  counting comparison functions (generic versions), or from the formula, and says which.
- Recursive demos show a real stack overflow in a child process (`fork`, `waitpid`), because C
  cannot catch one; the Makefile runs everything with `ulimit -s 8192` and `-O0`.
- Generic versions: a byte block with `elem_size`, `memcpy`, and `CompareFn` / `PrintFn` function
  pointers, as `qsort` and `bsearch` do it.
- Textbook snake_case names without prefixes; status codes (`STATUS_OVERFLOW`, ...), never printing
  from the structure except in `traverse`/`display`.

## Status

The code, tests, narrated animations and documents of all 156 projects are ready, in the Java, C++ and C courses
together. [index.md](index.md) shows what each project has. Seven array projects have a hand-written `ds.toml` with more
documents and a video. The documents of all others are made by `tools/animkit/animkit.sh guides <slug>` at the top of the
repository, from the comments in the code, the story of the animation and what the demo prints.

Every project also has a narrated animation, `docs/animation.html`, with an audio switch and light, medium and dark
themes. They are made for all three courses at once by `tools/animkit` at the top of the repository:
`tools/animkit/animkit.sh build <slug>` writes the pages and the voice, `pages` only the pages, and `check` looks at
every page. The words and pictures of a structure are in `tools/animkit/stories/<slug>.py`. The voice clips are not committed;
`build` makes them again.

HTML: every .md has a themed (Light / Dim / Dark) .html twin; `tools/dskit/dskit.sh html-all` regenerates them all.

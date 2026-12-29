# Progress — resume here

Working notes for continuing the course across sessions. The plan and every standing rule are in
[PLAN.md](PLAN.md); the live status per project is in [index.md](index.md) (`tools/dskit/dskit.sh index`).

## How to build

```bash
cd /Users/jk/gitbase/datastructures/dsa-gradle-java
tools/dskit/dskit.sh next                 # the next catalogue entry with no project yet
tools/dskit/dskit.sh scaffold <slug> <package> <MainClass>
tools/dskit/dskit.sh build <slug>         # docs, tests, thumbnail, video, animation, index
```

Write the Java (iterative class + recursive class + demo + contract tests) and `ds.toml` first, then
`build`. A project is **done** when `docs/youtube.md` exists.

## The standard every project must meet (the "v2" standard)

- C-style, hand-written: no `java.util` in main code; demo output via `Lines` (StringBuilder).
- Textbook names: `Node` with `data`/`next`/`prev`, `head`/`tail`, `top`, `front`/`rear`; operations
  named as in CS&E books (`insertAtBeginning`, `deleteByKey`, `push`, `enqueue`, `linearSearch`...).
- Separate projects per version (catalogue.versions): v1 iterative and non-generic, then recursive,
  generic, and generic recursive. Each is self-contained (no shared code between them).
  Recursive projects show recursion depth and a real `StackOverflowError`.
- `ds.toml`: `[[operation]]` with `time` (best / average / worst), `space`, `recursive_space`,
  `counted`; `[[recursion]]` pairs (`iterative = "Class#method"`, `recursive = "Class#method"`, `note`);
  `[compare]` table (`columns`, `rows`); `pros`, `cons`.
- Plain projects use one concrete type; a generic version follows each applicable one.
- One connected story, never numbered acts or demos; `[[case]]` entries give each operation's best,
  average and worst case in time and space, and the video discusses them.
- Narration: amy-slow voice, textbook terms ("node", "next pointer", not "box"/"arrow"), no
  gendered pronouns for named people, outro never names the next video.

## Status

Work follows `tools/dskit/dskit.sh next`, which walks the catalogue structure by structure, v1 first.

Folders are `<category>/<number>-<slug>-v<version>`: v1 loops, v2 recursive, v3 generic, v4 both.

| Project | State |
| --- | --- |
| static-array-v1 | rebuilt: one connected story, best/average/worst cases; waiting for the user's review |
| the other arrays and linked lists that have documents | documents, animations and videos tell one connected story |
| everything else | code, tests, narrated animation and documents are ready, in the Java, C++ and C courses together: [index.md](index.md) shows what each project has. The documents (README.md, the explained story and its pictures) are made by `tools/animkit/animkit.sh guides <slug>` at the top of the repository. For a video, first write a `ds.toml` from `tools/dskit/dskit/ds_template.toml` |

Every project also has a narrated animation, `docs/animation.html`, with an audio switch and light, medium and dark
themes. They are made for all three courses at once by `tools/animkit` at the top of the repository:
`tools/animkit/animkit.sh build <slug>` writes the pages and the voice, `pages` only the pages, and `check` looks at
every page. The words and pictures of a structure are in `tools/animkit/stories/<slug>.py`. The voice clips are not committed;
`build` makes them again.

Every video rendered before 27 December 2026 may show its drawn pictures blank (title and caption only):
the slide renderer read the SVG's `height:auto` as zero. That is fixed in `videokit/slides/kinds.py`,
which now stops on a blank picture, so each older video needs a rebuild before it is published.

Tool changes made along the way (already in `tools/dskit`): `[[listing]]` `method` accepts
`Class#a,b` and shows every overload of each name (so recursive helpers appear); `[[operation]]`
with `recursive_space` adds a call-stack column; stack pictures size their label; diagram boxes and
columns widen to fit their text; `group` pictures stack vertically when too wide; `linked` pictures
take `cut = [i]` (no link after node i) and `back = [i]` (the link after node i points left). Projects built before the diagram change (dynamic-array, the
linked lists, skip-list, stack) get the new layout on their next `build`.

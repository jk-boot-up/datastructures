# Progress — resume here

Working notes for continuing the course across sessions. The plan and every standing rule are in
[PLAN.md](PLAN.md); the live status per project is in [index.md](index.md) (`tools/dskit/dskit.sh index`).

## How to build

```bash
cd /Users/jk/gitbase/datastructures/gradle-java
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
| static-array-v2, -v3, -v4 | built, renamed; still in numbered acts, still needs the best/average/worst discussion |
| dynamic-array-v1 to -v4 | the same |
| singly-linked-list-v1 to -v4, doubly-linked-list-v1 to -v4 | the same |
| circular-linked-list-v1, -v2 | the same |
| circular-linked-list-v3, -v4 | not started |
| skip-list-v1 | textbook names applied (key/value/forward/update); needs a new ds.toml and rebuild; then its versions |
| stack-v1 | generic `ArrayStack<E>` code; needs a plain `String` stack with `top = -1`, a new ds.toml and rebuild; then `stack-v2` (generic) |
| everything from `queue-v1` onwards | not started |

Every video rendered before 27 December 2026 may show its drawn pictures blank (title and caption only):
the slide renderer read the SVG's `height:auto` as zero. That is fixed in `videokit/slides/kinds.py`,
which now stops on a blank picture, so each older video needs a rebuild before it is published.

Tool changes made along the way (already in `tools/dskit`): `[[listing]]` `method` accepts
`Class#a,b` and shows every overload of each name (so recursive helpers appear); `[[operation]]`
with `recursive_space` adds a call-stack column; stack pictures size their label; diagram boxes and
columns widen to fit their text; `group` pictures stack vertically when too wide; `linked` pictures
take `cut = [i]` (no link after node i) and `back = [i]` (the link after node i points left). Projects built before the diagram change (dynamic-array, the
linked lists, skip-list, stack) get the new layout on their next `build`.

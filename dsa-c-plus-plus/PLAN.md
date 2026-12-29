# Data Structures in C++ — Plan

The C++ edition of the Java course in `../dsa-gradle-java`: the same structures in the same learning order, the
same worked examples, and the same versions. [index.md](index.md) lists every project.

## What each project contains

Each project is `<category>/<number>-<structure>-v<version>/` and stands alone.

| Part | What it is |
| --- | --- |
| `src/<structure>.hpp` | The data structure, built by hand: raw arrays, and nodes made with `new` and freed with `delete` |
| `src/demo.cpp` | One real-world story from start to finish, ending with the best, average and worst case |
| `src/costs.*`, `src/child.*` | Demo helpers: sum up measured costs; run a call-stack overflow in a child process |
| `tests/` | The tests, on a small hand-written harness, and `expected-output.txt`, the demo's exact output |
| `Makefile` | `make run` and `make test` |

## Versions

v1 uses loops and one concrete type; v2 writes the same operations recursively; v3 is a class template that
holds any type; v4 is both. A structure without a recursive or a generic version has fewer, and a structure
with a single version has no suffix.

## Rules

- C++20, compiled with `-Wall -Wextra -Wpedantic -Werror -O0 -g`. Nothing to install beyond a compiler.
- No standard containers inside a structure. `std::string` is used for text, and the tests may use the standard
  library to check answers against.
- Every structure frees what it allocates and cannot be copied by accident (its copy operations are deleted).
- No counting code inside a structure: the demo works its numbers out from what the operations return.
- Errors are exceptions: `std::underflow_error`, `std::overflow_error`, `std::out_of_range`.
- One connected story, never numbered demos, and no version numbers in anything the demo prints.
- Every demo discusses the best, average and worst case in time, and the space used.
- Commits carry no co-author trailer and no assistant attribution.

## Status

The code, tests, narrated animations and documents of all 156 projects are ready. Videos are made only when asked for.

Every project also has a narrated animation, `docs/animation.html`, with an audio switch and light, medium and dark
themes. They are made for all three courses at once by `tools/animkit` at the top of the repository:
`tools/animkit/animkit.sh build <slug>` writes the pages and the voice, `pages` only the pages, and `check` looks at
every page. The words and pictures of a structure are in `tools/animkit/stories/<slug>.py`. The voice clips are not committed;
`build` makes them again.

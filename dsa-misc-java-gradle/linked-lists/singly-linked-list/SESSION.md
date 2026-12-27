# SESSION.md — build log and resume notes

This file exists so that work on this project can be **stopped at any point and
picked up later** — by you, by a colleague, or by an assistant in a fresh
session with no memory of what came before. It records what the project is
meant to contain, what has been finished, what has not, and the exact commands
needed to rebuild anything that is missing.

If you are resuming: read **§3 Status board** first, then **§5 How to rebuild
each artefact**.

---

## 1. What this project is

A from-scratch, **generic singly linked list** (`SinglyLinkedList<T>`) built as
a teaching project: Java 21, Gradle (Kotlin DSL), JUnit 5, Lombok. Unlike its
siblings in `dsa-misc-java-gradle/linked-lists/`, which each focus on one interview
problem (`linkedlist-find-middle`, `linkedlist-reverse-generic`,
`linkedlist-reverse-between`), this project is about the **data structure as a
whole**: every standard operation, each one documented, diagrammed, animated
and tested.

It replaces an older `singly-linked-list/` folder that lived at this same path
(package `com.jk.dsa.linkedlists.single.reverse`, Groovy Gradle, Docker files,
committed `.idea/` and build output). That folder was deleted deliberately on
2026-08-18 at the request of the repository owner — "delete existing singly
linked list and start afresh". It is still recoverable from git history if
anything there is ever wanted: `git log -- dsa-java-gradle/linked-lists/singly-linked-list` (the folder's name before it was renamed),
last content commit `13c11a7`.

## 2. Required deliverables

These came directly from the request that started the project, and are the
definition of "done":

1. `PREREQUISITES.md` — what to install and what Java to know first.
2. `PROBLEM.md` — the problem statement, with no solution in it.
3. `README.md` — the full write-up, including
   **Mermaid diagrams** for the operations,
   **time and space complexity** for every operation, and
   **advantages and disadvantages** of a linked list versus `ArrayList`/array.
4. `docs/animation.html` — an interactive animation of the operations, which
   must **also** carry the complexity details and the advantages/disadvantages
   comparison.
5. A narrated **audio/video file suitable for YouTube upload**, which must
   **never mention code line numbers**, spoken or written.
6. This session document.

Style reference for all of the above:
`dsa-java-maven/linkedlists/linkedlist-reverse-generic` (Maven twin) and
`dsa-misc-java-gradle/linked-lists/linkedlist-find-middle` (Gradle twin — same
build file layout, same package `org.jk.dsa.learning`).

## 3. Status board

Update this table as you go. `—` means not started.

| # | Deliverable | Status |
|---|-------------|--------|
| 1 | Gradle scaffolding (wrapper, `build.gradle.kts`, `settings.gradle.kts`, `lombok.config`, `.gitignore`) | done |
| 2 | `src/main/java/org/jk/dsa/learning/Node.java` | done |
| 3 | `src/main/java/org/jk/dsa/learning/SinglyLinkedList.java` | done — 30 public methods, compiles clean |
| 4 | `src/main/java/org/jk/dsa/learning/Main.java` | done — 8 demo sections, verified with `./gradlew demo` |
| 5 | `src/test/java/org/jk/dsa/learning/SinglyLinkedListTest.java` | done — 81 tests, all green |
| 6 | `PROBLEM.md` | done — spec only, no solution |
| 7 | `PREREQUISITES.md` | done |
| 8 | `README.md` | done — Mermaid diagrams, full complexity table, ArrayList comparison |
| 9 | `docs/animation.html` | done — 14 operations, complexity panel, comparison panel, no line numbers outside the gutter |
| 10 | `videos/…mp4` + `.txt` description | done — 17:04, 1080p30 H.264/AAC, −14.0 LUFS measured, −1.65 dBTP |

All ten are finished. Anything below this line is reference material for
changing them, not outstanding work.

## 4. Decisions already made (do not re-litigate)

- **Package** `org.jk.dsa.learning`, class names `Node`, `SinglyLinkedList`,
  `Main` — identical to the sibling projects so the three can be read side by
  side.
- **`Node` is package-private** and holds `value` + `next`. It uses Lombok's
  `@AllArgsConstructor` and `@ToString(of = "value")`; excluding `next` from
  `toString` is deliberate, because printing it would walk the whole chain.
- **The list caches `size` and a `tail` pointer.** This makes `size()` and
  `addLast` O(1). Wherever that cache changes the complexity story, the
  documentation says so explicitly rather than quietly benefiting from it.
- **`null` elements are allowed**, and comparisons use `Objects.equals`.
- **Not thread-safe, and does not implement `java.util.List`.** It is written
  to be read.
- **No `.srt` subtitle file** ships with the video, and no numbered chapters
  appear in the narration, on the slides, in the video description or in the
  README — plain section titles only.

## 5. How to rebuild each artefact

```bash
cd dsa-misc-java-gradle/linked-lists/singly-linked-list

./gradlew demo          # run the console demo in Main.java
./gradlew test          # run the JUnit 5 suite
./gradlew build         # compile + test + jar
./gradlew showGenerated # javap dump of what Lombok generated
```

Open `docs/animation.html` directly in a browser — it is a single file with no
build step and no dependencies.

The video is produced by a scratch pipeline that is **not** committed with the
project — it lives in the repository's top-level `vidbuild/sll/` working area:

```bash
cd vidbuild/sll
python3 build.py frames    # render 95 stills: slides + animation captures
python3 build.py audio     # speak every line with macOS `say -v Samantha`
python3 build.py mux       # assemble, normalise, encode, write the description
python3 build.py all       # all three in order (about five minutes)
```

- `scenes.py` is the script: one entry per still, each carrying its narration.
  Section boundaries are plain tuples, and the timestamp list in the description
  file is derived from them, so cutting or adding a scene needs no renumbering.
- `slides.py` holds the slide templates, styled to match `docs/animation.html`
  so the deck and the screenshots read as one piece.
- Animation frames are captured straight from the shipped `docs/animation.html`
  via its `#operation:step` deep links — **no patched capture copy is needed**,
  because that file never prints a line number outside its own code gutter.
- Captures use the `chrome-headless-shell` binary that Puppeteer downloaded into
  `~/.cache/puppeteer`. Note that headless screenshots only paint the first
  viewport, so a frame must be something that fits in 1920×1080 unscrolled.
- Final encode: 1920×1080, 30 fps, H.264 High / yuv420p / CRF 19, AAC 192 kbps
  48 kHz stereo, `+faststart`, audio two-pass `loudnorm` to −14 LUFS / −1.5 dBTP.

## 6. Traps worth knowing before you edit

- **Lombok needs both dependency lines.** `compileOnly` alone compiles but
  generates nothing, and the errors it produces ("cannot find symbol") point
  nowhere near the real cause. The `annotationProcessor` line is the one that
  switches generation on, and both lines have to be repeated for tests.
- **`removeLast` is the honest weak spot** of a singly linked list: no node has
  a back-pointer, so the tail cache tells you where the end *is* but not what
  comes before it. It is O(n) and the documentation should keep saying so.
- **When capturing the animation for video**, never let a line number reach the
  screen outside the code listing's own gutter. This animation was authored
  with that rule in mind, so no capture-time patching should be necessary —
  keep it that way if you edit the animation.

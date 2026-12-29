# Specification: the data structures courses

What every project in this repository has to be. It applies to all three courses, and to every new project.
Each course's `PLAN.md` adds the details of its own language.

## 1. The courses

| Folder | Language | Build |
| --- | --- | --- |
| `dsa-gradle-java/` | Java | Gradle |
| `dsa-c-plus-plus/` | C++ | Makefile |
| `dsa-c/` | C | Makefile |

- The three courses have the same 54 data structures, in 156 projects each, with the same worked examples and in the same order.
- `dsa-misc-java-gradle/` and `dsa-java-maven/` hold older, separate Java projects. They are not part of the three courses, but
  rules 3 and 5 hold for them too.
- Tools and libraries are pinned to stable releases close to the latest.

## 2. Folders and names

- Arrays and linked lists are separate categories. The others are stacks and queues, hashing, trees, heaps, graphs, strings,
  probabilistic and specialised.
- Projects are numbered inside their category, in the order that makes sense to a learner: `arrays/01-static-array-v1`.
- Several forms of one structure get a suffix, in this order: `-v1` loops with one type, `-v2` recursive, `-v3` any type,
  `-v4` any type and recursive. A structure has only the forms that make sense for it, and one with a single form has no suffix.
- Every project stands alone. It shares no code with another one.

## 3. One connected story

- Each project follows one example from the real world, from start to finish. Each solution leads to the next problem.
- **Nothing is numbered.** There is no "1st demo", "2nd demo", "3rd demo", no "demo one", and no acts or parts: not in code or
  comments, printed output, documents, diagrams, animations, narration, slides, video chapters or file names. A section has a
  title that says what happens in it.
- No version numbers in anything printed, shown or spoken: neither of a tool or language, nor a project's own `-v1`.
- The wording is simple. A beginner understands it the first time, and a new word is explained where it first appears.

## 4. Best, average and worst case

Every project discusses the best, average and worst case of its operations, in **time and in space**, and says when each one
happens. The numbers are counted or worked out by the demo, not only claimed. A recursive project also shows how deep the
calls go, and what happens when the call stack is full.

## 5. Code

- The structure is written by hand, without the ready-made collections of the language.
- Names are the ones used in textbooks.
- Every project has the structure, a demo that tells the story, and tests for all operations and edge cases. What the demo
  prints is tested too.
- C and C++ projects free everything they take, and compile without warnings.
- Code comes first, then the animation and the documents. A video is made only when it is asked for.

## 6. Animations

- Every project in all three languages has a narrated animation, `docs/animation.html`, that draws the real structure step by step.
- **Every** animation has a switch that turns the audio on and off.
- Every animation has at least the themes light, medium and dark.
- The narration tells the same connected story as the demo, and the output it shows is what the demo really prints.
- `tools/animkit` makes all pages from one story for each structure, and `tools/animkit/animkit.sh check` tests every page
  for the switch and the themes.

## 7. Videos

- A video tells the same connected story, and discusses the best, average and worst case.
- Videos live in `video/`, next to `docs/` and not inside it.
- A video is made only when it is asked for.

## 8. Way of working

- When a project is up for review, it is finished completely first, one project at a time.
- The machine has little memory: small heaps, and few things at the same time.
- All tests pass before anything is committed. Rendered audio and video are not committed.
- Commits and pushes go to `main` when they are asked for. They carry no mention of AI, and no co-author line.

## 9. When a project is finished

1. Its code, demo and tests exist and pass, without warnings.
2. The demo tells one connected story, with nothing numbered and no version numbers.
3. Best, average and worst case are there, in time and in space.
4. Its animation has a voice for every step, the audio switch and the three themes.
5. The index of its course links to it, and no link is broken.

## 10. Where things stand

| | Java | C++ | C |
| --- | --- | --- | --- |
| Code, demo and tests | 156 of 156 | 156 of 156 | 156 of 156 |
| Narrated animation | 156 of 156 | 156 of 156 | 156 of 156 |
| Written documents | 156 of 156 | 156 of 156 | 156 of 156 |
| Rendered videos | 19 | none | 7 |

Every project has a `README.md` (what the structure is, its operations with their best, average and worst case, its code and
files) and an explained story with a picture for each step. For 26 projects, the ones with a video, these are written by hand
in `ds.toml`, with a cheat sheet, exercises and a session guide. For all others they are made by
`tools/animkit/animkit.sh guides`, from the comments in the code, the story of the animation and what the demo prints.

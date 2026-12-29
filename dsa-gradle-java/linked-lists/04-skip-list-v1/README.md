# Skip List

**A skip list adds express levels on top of a sorted linked list, chosen by tossing coins, so a search rides the express as far as it can and then changes down: about log2(n) steps instead of n, on average.**

![level 1 calls at every station; each level above skips more of them](docs/images/structure.png)

*level 1 calls at every station; each level above skips more of them*

A **skip list** is a sorted linked list with express lanes. Every value sits on the bottom level, in order, exactly as in a sorted linked list. Some values also stand on level 2, which skips over the ones in between; fewer stand on level 3, and so on. A search starts on the highest level, goes as far as it can without passing the value it wants, then drops down a level and carries on. Which values get the higher levels is decided by tossing a coin, so on average each level has half the values of the one below, and a search takes about log2(n) steps instead of n. It is built by hand here, as in C: each node is a key, a value, and an array of forward pointers, one per level.

> New to data structures? Read [Start here](../../START-HERE.md) first: it explains memory, references and counting steps in ten minutes.

## The versions of this project

The same structure is built more than once, and each version changes one idea. Take them in order.

| Version | What is new in it |
| --- | --- |
| **`skip-list-v1`** (this one) | Start here: plain loops and one simple element type |
| `skip-list-v2` | The same operations, written recursively |
| `skip-list-v3` | The same structure with type parameters: any type of object |
| `skip-list-v4` | Generic and recursive: any type of object, operations written recursively |

## The everyday idea

Think of a railway line with two kinds of train. The stopping train calls at every station; the express calls only at a few big ones. To get to a small station near the end of the line, you ride the express as far as it goes without overshooting, then change to the stopping train for the last few stops. A skip list has several express services, each skipping more stations than the one below, and a search changes down, level by level, until it arrives.

## The worked example: A train line with stopping and express services

A railway line has sixteen stations, from Ashford at kilometre 3 to Pinner at kilometre 71, kept in order of distance. Passengers ask for stations by kilometre marker. The demo first runs a stopping service only, then adds express levels, finds Marden at kilometre 57, adds a new station, Quarry, and removes Hailey, then shows what an unlucky coin does, and measures a line of a thousand stations.

## Why it exists

A sorted array can be searched quickly by halving, but inserting into it moves everything after the new value. A sorted linked list inserts cheaply, but cannot be halved: there is no middle to jump to, so finding a value means walking from the start, thirteen steps to reach the thirteenth station and five hundred on average in a list of a thousand. A skip list keeps the linked list's cheap inserts and adds extra forward pointers that make searching about as fast as halving: under ten steps on average for a thousand.

## New words

| Word | What it means here |
| --- | --- |
| **level** | One lane of pointers. Level 1 links every station; each higher level links only some, skipping the rest. |
| **height** | How many levels a station stands on: how many forward pointers its node has. |
| **head** | A dummy station at the start that stands on every level, so every search has somewhere to begin. |
| **coin toss** | How a new station's height is chosen: one level, plus one more for every head in a row. |
| **step** | Following one pointer, on any level. The demo counts them. |
| **expected (on average)** | What happens averaged over the coin tosses. A skip list is fast on average, not in every case. |

## The story the demo tells

Run the demo and it follows the example from start to finish, printing the real numbers that the tests check:

```bash
./gradlew run
```

| What happens | What it shows |
| --- | --- |
| A train that stops everywhere | Thirteen steps to Marden |
| Express lines above it | Each level skips about half of the one below |
| A coin decides | About two pointers for each station |
| Ride the express, then change | Hailey, Lydd, Marden: three steps |
| A station that is not there | Norley is too far, so there is none |
| A station opens | Two pointers set, and nothing moves |
| A station closes | One pointer on each of its four lines |
| An unlucky coin | One line, and no express |
| What a search costs | O(log n) on average |
| The memory it needs | About two pointers for each station |

The whole story is drawn step by step in [the explained walkthrough](docs/skip-list-v1-explained.md) and in [the animation](docs/animation.html).

## The operations, and what they cost

Time is given for the best, average and worst case in Big-O notation (START-HERE.md explains it by counting steps); the last column counts the steps on the worked example, so every formula can be checked against a real number.

| Operation | What it does | Time: best / average / worst | Extra space | Steps, counted on the example |
| --- | --- | --- | --- | --- |
| Search | Ride each level as far as possible without passing, then drop a level | O(log n) expected | O(1) | 3 steps for Marden (13 on the stopping line); 9.7 on average at 1,000 stations |
| Insert | Search for the spot, toss coins for the height, link in on each level | O(log n) expected | O(1) | The search, plus 2 pointers per level |
| Remove | Search for it, then unlink it from every level it stands on | O(log n) expected | O(1) | The search, plus 1 pointer per level: 4 for Hailey |
| Walk in order | Follow the level 1 pointers from the head | O(n), linear | O(1) | One step per station |
| Worst case (unlucky coins) | Every station stays on level 1: a plain sorted list | O(n) | O(1) | 13 steps for Marden again |

Extra space is the memory an operation needs besides the structure itself. A loop needs a fixed amount, O(1); a recursive operation needs one call-stack frame for every call still waiting, so its extra space is the depth of the recursion.

## The code

```
src/main/java/com/jk/explore/skiplist/
├── Coin.java          A coin to toss when deciding how many levels a new node is on: heads, one level more; tails, stop
├── Costs.java         Sums up costs the demo has measured, and prints numbers the same way on every machine
├── Lines.java         The demo's printed lines, kept in one {@code StringBuilder} so the tests can check them
├── Node.java          A node: a key, its value, and one forward pointer for each level the node is on
├── SkipList.java      A skip list: a sorted linked list with extra levels of forward pointers that skip over many nodes
├── SkipListDemo.java  Follows a train line whose express trains skip most stations, and what that does for a search
└── StepCounter.java   Counts what a skip list operation costs, so the demo prints real numbers instead of claims
```

## Test

```bash
./gradlew test
```

16 tests in `DemoRunsTest`, `SkipListTest`. Every number the demo prints is asserted, and nothing depends on the clock, so every run gives the same result.

## Common mistakes

| The mistake | What goes wrong | The fix |
| --- | --- | --- |
| Forgetting to record the last station before the target on every level | Insert links the new station in on level 1 but not on the express levels, or links it in the wrong place. | Keep a `before` array: while searching, store the last station visited on each level, then link in on each. |
| Linking the pointers in the wrong order | As in any linked list, pointing the station before at the new one first loses the rest of that level. | On each level, first `box.next[l] = before[l].next[l]`, then `before[l].next[l] = box`. |
| Using the same random generator without a seed in tests | The heights change every run, so step counts change and tests fail at random. | Seed the coin in tests and demos, as `Coin.seeded(2026)` does. |
| Letting the height grow without limit | A long run of heads makes a very tall station and a head with thousands of levels. | Cap the height (`MAX_LEVEL`), about log2 of the largest size you expect. |

## Try it yourself

1. **Easy.** With the regular line of four levels, which stations does a search for Kelby (km 48) visit, and how many steps does it take?
2. **Medium.** Add `String firstAtOrAfter(int km)`, which returns the name of the first station at or beyond `km` (or null). Why does it need hardly any new code?
3. **Harder.** Each station is on level 2 with probability 1/2, level 3 with 1/4, and so on. Show that the expected total number of pointers is about 2n, and explain why a search visits about 2 stations per level.

The answers are in [docs/exercises.md](docs/exercises.md), below the questions, so they are not given away.

## When to use it

- You need values kept in order, with fast search, insert and delete, and simple code.
- You want ordered data that many threads can change at once (the JDK's concurrent skip lists).
- You want the speed of a balanced tree without writing rotations.

## When not to

- You need a guaranteed worst case: a skip list is fast on average, and bad luck makes it slow.
- Memory is tight: the extra forward pointers cost about one extra pointer per value.
- The data never changes: a sorted array searched by halving is smaller and just as fast.

## Where you have already met this

- Stopping and express trains; lifts that serve only some floors; skimming a book by chapter, then page, then line.
- `java.util.concurrent.ConcurrentSkipListMap` and `ConcurrentSkipListSet`.
- Redis sorted sets use a skip list inside.

## Technologies and versions

| Technology | Version | Used for |
| --- | --- | --- |
| Java | 25 | the code (toolchain set in `build.gradle`; Gradle fetches JDK 25 if it is missing) |
| Gradle | 9.8.0 (wrapper) | build and run, nothing to install |
| JUnit | 6.1.3 | the tests |
| videokit | course tool | the narrated video and animation: Piper `en_US-amy-medium`, speed 0.8, longer pauses (the `amy-slow` voice) |

## Learning material

| Document | What it is for |
| --- | --- |
| [Start here](../../START-HERE.md) | the ideas every project relies on |
| [Problem statement](docs/problem-statement.md) | the situation and what the project must show |
| [Prerequisites](docs/prerequisites.md) | what you need to know first |
| [Skip List, explained](docs/skip-list-v1-explained.md) | the whole story, picture by picture |
| [Animated walkthrough](docs/animation.html) | the structure changing step by step, narrated |
| [Cheat sheet](docs/cheat-sheet.md) | the whole structure on one page |
| [Exercises and answers](docs/exercises.md) | practice, easy to harder |
| [Session guide](docs/session.md) | a one-hour lesson |
| [Specification](docs/spec.md) | what this project must be true of |

### How the pieces fit

The skip list keeps a head on every level; each station node has one forward pointer per level it stands on; a coin decides heights.

![Skip List: the pieces](docs/images/architecture-diagram.png)

### The classes

`SkipList` and its nested `Node`; `Coin` for heights; `StepCounter` for steps and pointers; `Lines` for the demo's output.

![Skip List: the classes](docs/images/class-diagram.png)

### How the data moves

Ride the current level while the next station is before the target; when it would overshoot, drop a level.

![Skip List: one search](docs/images/data-flow-diagram.png)

### Who calls whom, in order

Three steps on the regular line: level 4, level 3, then level 1.

![Skip List: find(57)](docs/images/sequence-diagram.png)

### Video

`video/skip-list-v1-explained.mp4` (with `.m4a` audio and `.srt` subtitles) is built by `video/build_video.sh`. Rendered media is not committed.

## Where this sits

Part of the [data structures course](../../index.md), in *linked-lists*.

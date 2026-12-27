# Prerequisites — what to know before you start

This project is written for someone who has finished a first Java course and has
never built a data structure by hand. It does **not** assume you know what a
linked list is, what a pointer is, what Gradle is, or what Big-O notation means:
all four are explained in [`README.md`](README.md) as they come up.

What it does assume is on this page. Work through it once — twenty minutes — and
the rest of the project will read easily.

---

## Table of contents

1. [Software you must install](#1-software-you-must-install)
2. [Verify your setup in three commands](#2-verify-your-setup-in-three-commands)
3. [The one idea that matters most: references](#3-the-one-idea-that-matters-most-references)
4. [Java checklist](#4-java-checklist)
5. [Big-O in five minutes](#5-big-o-in-five-minutes)
6. [Command-line basics](#6-command-line-basics)
7. [What you do NOT need to know](#7-what-you-do-not-need-to-know)
8. [Self-check quiz](#8-self-check-quiz)
9. [Suggested learning path](#9-suggested-learning-path)

---

## 1. Software you must install

| What | Version | Why | How to check |
|---|---|---|---|
| **JDK** | 21 or newer | The code uses Java 21 language features and the build asks for a Java 21 toolchain | `java -version` |
| **A terminal** | any | Everything here is driven from the command line | you are probably looking at one |
| **Git** | any recent | Only to clone the repository | `git --version` |
| **An IDE** | optional | IntelliJ IDEA Community, VS Code with the Java extension pack, or Eclipse | — |

**You do not need to install Gradle.** The project ships a *wrapper* —
`gradlew` on macOS and Linux, `gradlew.bat` on Windows — which downloads the
exact Gradle version this project was built against, the first time you run it.
That is why every command in this project starts with `./gradlew` and never with
a bare `gradle`.

If you are using an IDE and Lombok, install the **Lombok plugin** for it. Gradle
will build the project happily without the plugin, but your editor will underline
`getTitle()` in red and claim the method does not exist, because Lombok generates
it during compilation and the editor has not been told.

### Installing a JDK

- **macOS**: `brew install openjdk@21`, or download from [Adoptium](https://adoptium.net/).
- **Windows**: download the Adoptium MSI and let it set `JAVA_HOME` for you.
- **Linux**: `sudo apt install openjdk-21-jdk` or your distribution's equivalent.

## 2. Verify your setup in three commands

Run these from the project folder,
`dsa-misc-java-gradle/linked-lists/singly-linked-list`:

```bash
# 1. Do I have a JDK 21 or newer?
java -version
#    expect something containing:  openjdk version "21..."  (or 22, 23, ...)

# 2. Can the wrapper build the project?
./gradlew build
#    expect:  BUILD SUCCESSFUL
#    the first run downloads Gradle and JUnit, so give it a minute

# 3. Does the demo run?
./gradlew demo
#    expect the output to start with:
#      Building a list
#      new SinglyLinkedList<>()  : []   size=0
```

If all three worked, you are ready. If the first one printed a version below 21,
the toolchain block in `build.gradle.kts` will still ask Gradle to fetch a
suitable JDK for the build — but the mismatch is worth fixing anyway.

On Windows, replace `./gradlew` with `gradlew.bat` everywhere in this project.

## 3. The one idea that matters most: references

Everything in this project rests on a single Java fact. Get it wrong and linked
lists will feel like magic; get it right and they become obvious.

**A variable of a class type does not hold the object. It holds a reference to
the object** — an arrow pointing at where the object lives.

```java
Book a = new Book("Dune", 412);
Book b = a;              // b now points at the SAME book, not a copy
b.setPages(500);
System.out.println(a.getPages());   // 500 -- there is only one book
```

Two consequences run through this whole project:

**Assigning a reference moves the arrow, it does not move the object.**

```java
node = node.next;    // "stop looking at this box, look at the next one instead"
```

Nothing is copied, nothing is created. That single statement is how every walk
through a linked list is made, and it is why walking a list of a million
elements allocates no memory at all.

**Two references can point at the same object, and an object with no references
left pointing at it is quietly collected.**

```java
head = head.next;    // the old first node is now unreachable -- it is garbage
```

That is the whole of `removeFirst`. We never "delete" a node; we stop being able
to reach it, and the garbage collector does the rest.

### Prove it to yourself, in two minutes

```java
public class RefDemo {
    static class Box { int n; Box next; }

    public static void main(String[] args) {
        Box first  = new Box(); first.n  = 1;
        Box second = new Box(); second.n = 2;
        first.next = second;              // draw an arrow from first to second

        Box cursor = first;
        while (cursor != null) {
            System.out.println(cursor.n);
            cursor = cursor.next;         // follow the arrow
        }

        first.next = null;                // cut the chain
        System.out.println(second.n);     // second is still alive: we still hold it
    }
}
```

If you can predict that output before running it — `1`, `2`, `2` — you have
everything you need.

## 4. Java checklist

### Must know

- **Classes, objects, fields, methods, constructors.** You should be able to
  write a small class with two fields and a constructor without looking it up.
- **`null`**, and what a `NullPointerException` means.
- **`if`, `while`, `for`**, and the enhanced for-loop `for (String s : things)`.
- **Reading a stack trace**: which line threw, and what type of exception.
- **Static vs instance methods**, well enough to know why `SinglyLinkedList.of(...)`
  is called on the class and `list.addFirst(...)` on an object.

### Nice to have — the README explains these as it goes

- **Generics** (`List<String>`, `<T>`). Section 3 of the README teaches the part
  you need, from scratch.
- **Interfaces**, particularly `Iterable` and `Iterator`, which is what makes the
  enhanced for-loop work on our own class.
- **Anonymous inner classes** — one appears, in `iterator()`.
- **Lambdas** (`n -> n % 2 == 0`) — one appears, in `removeIf`.
- **JUnit 5**: `@Test`, `assertEquals`, `assertThrows`. The test file is written
  to be readable even if you have never seen it, and README section "How to run
  the tests" walks through one.
- **Annotations**, only to the extent of "an annotation can make the compiler
  generate code for you" — that is Lombok.

You do not need to have used any of these before. You do need to be comfortable
enough with the first list that unfamiliar syntax is the only thing slowing you
down.

## 5. Big-O in five minutes

Big-O answers one question: **when the data gets bigger, how much slower does
this get?** It ignores constants and hardware, because those change and the
shape of the growth does not.

| Notation | Name | Means | Example from this project |
|---|---|---|---|
| O(1) | constant | the size of the list does not matter at all | `addFirst`, `size()` |
| O(i) | linear in the index | proportional to how far in you reach | `get(i)`, `insertAt(i)` |
| O(n) | linear | proportional to the number of elements | `indexOf`, `reverse`, `removeLast` |
| O(n²) | quadratic | doubling the data quadruples the work | calling `get(i)` in a loop over the list |

Two rules cover almost everything here:

1. **A loop over the list is O(n).** Two loops one after the other are still
   O(n) — O(2n) is written O(n), because constants are dropped.
2. **A loop inside a loop over the list is O(n²).** This is the one that bites:
   `for (int i = 0; i < list.size(); i++) list.get(i);` looks like one loop, but
   `get` walks from the head every time, so it is secretly two.

The same notation is used for **space**: O(1) extra space means the memory you
use does not grow with the list. Reversing this list in place is O(1) space —
three reference variables, whether the list holds ten elements or ten million.
Reversing it by copying into a new list is O(n) space.

If you can say why `addFirst` is O(1) and `removeLast` is O(n) on a singly
linked list, you are ahead of where this project needs you to be.

## 6. Command-line basics

You need four things.

```bash
cd path/to/folder      # move into a folder
ls        (dir)        # list what is here
./gradlew <task>       # run a Gradle task (gradlew.bat <task> on Windows)
Ctrl-C                 # stop a running program
```

The tasks this project uses:

| Command | What it does |
|---|---|
| `./gradlew demo` | runs the console demo in `Main.java` |
| `./gradlew test` | runs the 81 JUnit tests |
| `./gradlew build` | compiles, tests and packages |
| `./gradlew showGenerated` | prints the methods Lombok generated |
| `./gradlew tasks` | lists everything you can run |
| `./gradlew clean` | deletes `build/`, forcing a fresh build |

If `./gradlew` reports "permission denied", the file lost its executable bit —
`chmod +x gradlew` fixes it.

## 7. What you do NOT need to know

Genuinely not required, and not used here:

- Any build tool other than the wrapper that ships with the project.
- Maven, Docker, Spring, or any framework.
- Threads, concurrency or synchronisation — this list is deliberately
  single-threaded.
- Streams, `Optional`, records, sealed types, or pattern matching beyond one
  `instanceof` with a binding in `equals`.
- Recursion. The whole implementation is iterative on purpose; recursion is
  mentioned only as a trade-off.
- Any prior knowledge of linked lists, pointers, or data structures in general.

## 8. Self-check quiz

Answer these before starting. If two or more are uncomfortable, spend an hour on
that topic first — it will save you three.

1. What does `b = a;` do when `a` is an object reference: copy the object, or
   copy the arrow?
2. What is printed by `Box x = new Box(); Box y = x; y.n = 5; System.out.println(x.n);`?
3. What happens if you call a method on a `null` reference?
4. What is the difference between `while (cursor != null)` and
   `while (cursor.next != null)` — where does each stop?
5. Why is `for (String s : list)` preferable to
   `for (int i = 0; i < list.size(); i++)` when the list is a linked list?
6. In `SinglyLinkedList<String>`, what is `String` doing?
7. If an operation is O(1), does that mean it is fast?
   (No — it means its cost does not grow with the data. A slow constant is still
   constant.)
8. What makes an object eligible for garbage collection?

<details>
<summary>Answers</summary>

1. Copies the arrow. Both variables then point at one object.
2. `5`. There is only one `Box`.
3. `NullPointerException` at that line.
4. The first stops *past* the last node, with `cursor == null`. The second stops
   *on* the last node. Removing the last element needs the second; visiting every
   element needs the first.
5. `get(i)` restarts the walk from the head each time, making the loop O(n²); the
   iterator keeps its place and the loop stays O(n).
6. It is the generic type argument — it fixes `T` to `String` for that list, so
   the compiler rejects anything else going in and no cast is needed coming out.
7. No. See above.
8. Nothing reachable from a live part of the program refers to it any more.
</details>

## 9. Suggested learning path

1. Read [`PROBLEM.md`](PROBLEM.md) and **attempt the implementation yourself**.
   Even a half-finished attempt makes the rest land far harder.
2. Run `./gradlew demo` and read the output next to `Main.java`.
3. Open [`docs/animation.html`](docs/animation.html) in a browser and step
   through each operation until the pointer movements are boring.
4. Read [`README.md`](README.md) start to finish, with the source file open
   beside it.
5. Run `./gradlew test`, then deliberately break something in
   `SinglyLinkedList.java` — for instance, stop updating the last-node reference
   in `removeAt` — and watch which tests catch you.
6. Do the exercises at the end of the README, and then the follow-up problems at
   the end of `PROBLEM.md`.

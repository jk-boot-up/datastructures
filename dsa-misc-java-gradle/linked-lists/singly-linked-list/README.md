# A generic singly linked list in Java 21 — every operation, explained

A complete, from-scratch **singly linked list** (`SinglyLinkedList<T>`) built as
a teaching project: Java 21, Gradle, JUnit 5, Lombok. Every operation is
implemented, diagrammed, animated, tested and costed.

```mermaid
flowchart LR
    head(("head")) --> A
    A["A | next"] --> B["B | next"]
    B --> C["C | next"]
    C --> D["D | null"]
    D --> NULL(("null"))
    tail(("tail")) --> D
```

Its sibling projects in this repository each take one interview problem and go
deep on it. This one goes wide: it is about the **structure itself** — what a
linked list is, what each operation costs, why those costs are what they are,
and when you should reach for one instead of an `ArrayList`.

| Want to… | Go to |
|---|---|
| **try it yourself first** | [`PROBLEM.md`](PROBLEM.md) — the spec, with no solution in it |
| check you are ready | [`PREREQUISITES.md`](PREREQUISITES.md) |
| **watch the pointers move** | [`docs/animation.html`](docs/animation.html) — open it in a browser |
| **be talked through it** | the explainer video in [`videos/`](videos) |
| run the code | `./gradlew demo` |
| run the tests | `./gradlew test` (81 tests) |
| resume interrupted work | [`SESSION.md`](SESSION.md) |

---

## Table of contents

1. [Project layout](#1-project-layout)
2. [What is a singly linked list?](#2-what-is-a-singly-linked-list)
3. [Why generics?](#3-why-generics)
4. [Linked list vs `ArrayList` vs array — advantages and disadvantages](#4-linked-list-vs-arraylist-vs-array--advantages-and-disadvantages)
5. [Every operation, explained with diagrams](#5-every-operation-explained-with-diagrams)
6. [The classic algorithms](#6-the-classic-algorithms)
7. [Complexity summary](#7-complexity-summary)
8. [Watch it move: `docs/animation.html`](#8-watch-it-move-docsanimationhtml)
9. [Prefer to be talked through it? Watch the video](#9-prefer-to-be-talked-through-it-watch-the-video)
10. [How Gradle works](#10-how-gradle-works)
11. [How to run the demo](#11-how-to-run-the-demo)
12. [How to run the tests](#12-how-to-run-the-tests)
13. [How to debug the code](#13-how-to-debug-the-code)
14. [Exercises](#14-exercises)
15. [Troubleshooting](#15-troubleshooting)

---

## 1. Project layout

```
singly-linked-list/
├── PROBLEM.md                the spec to attempt before reading anything else
├── PREREQUISITES.md          what to install, what Java to know first
├── README.md                 this file
├── SESSION.md                build log and resume notes
├── build.gradle.kts          the Gradle build, commented line by line
├── settings.gradle.kts       names the project
├── lombok.config             Lombok settings
├── gradlew, gradlew.bat      the Gradle wrapper -- do not install Gradle
├── gradle/wrapper/           the wrapper's own files
├── docs/
│   ├── animation.html        interactive animation of every operation
│   └── video-spec.md         what the teaching video must be
├── videos/                   the video and everything that builds it
│   ├── build_video.sh        builds the narrated walkthrough, one command
│   ├── scenes.py             every slide and the narration spoken over it
│   ├── make_slides.py        renders the slides
│   ├── capture_animation.mjs screenshots the animation running
│   ├── make_subtitles.py     writes the captions
│   ├── narration.md          the full script, for review
│   └── README.md             how to rebuild and how to publish
└── src/
    ├── main/java/org/jk/dsa/learning/
    │   ├── Node.java              one box: a value and one arrow
    │   ├── SinglyLinkedList.java  the structure and all its operations
    │   └── Main.java              console demo of everything
    └── test/java/org/jk/dsa/learning/
        └── SinglyLinkedListTest.java   81 JUnit 5 tests
```

Three source files, and only one of them is interesting. Read
[`Node.java`](src/main/java/org/jk/dsa/learning/Node.java) first — it is
seventy lines and most of them are comments — then
[`SinglyLinkedList.java`](src/main/java/org/jk/dsa/learning/SinglyLinkedList.java).

---

## 2. What is a singly linked list?

An **array** stores its elements next to each other in one block of memory. That
is why it can jump straight to element 7: the machine multiplies 7 by the size of
an element, adds it to the start address, and it is there. One calculation, no
searching.

A **linked list** does not do that. Each element sits in its own small object
called a **node**, allocated wherever the heap happened to have room, and every
node holds an arrow — a reference — to the node after it. The list itself
remembers only where the chain starts. The only way to reach element 7 is to
start at the front and follow six arrows.

```mermaid
flowchart TB
    subgraph ARRAY["ArrayList: one block, positions are arithmetic"]
        direction LR
        a0["A"] --- a1["B"] --- a2["C"] --- a3["D"] --- a4["·"] --- a5["·"]
    end
    subgraph LINKED["Linked list: scattered boxes, positions are a walk"]
        direction LR
        h(("head")) --> n0["A"] --> n1["B"] --> n2["C"] --> n3["D"] --> z(("null"))
    end
```

Each node is [`Node.java`](src/main/java/org/jk/dsa/learning/Node.java), and it
holds exactly two things:

- `value` — the data,
- `next` — the arrow to the following node, or `null` if this is the last one.

**Singly** linked means that is *all* it holds. There is no arrow back to the
previous node. You can always move forward; you can never move back. To learn
what comes before a node, you must start again at the head and walk until you
are standing next to it. Half of what follows in this README is a consequence of
that one missing arrow.

The list object itself remembers three things:

| Field | Why it exists | What it costs |
|---|---|---|
| `head` | the entrance to the chain; without it the whole list is unreachable | nothing — it is the definition |
| `tail` | lets `addLast` and `last()` be O(1) instead of O(n) | one more field to keep correct in *every* method that can change the end of the list |
| `size` | lets `size()` be O(1) instead of counting nodes | one more field to keep correct in every method that adds or removes |

> Both `tail` and `size` are **conveniences**, not part of the textbook
> definition of the structure. They are worth having, and they are also the two
> most common sources of bugs in a hand-written list: every time you relink the
> chain you have to ask "did the end move?" and "did the count change?". The
> test suite is full of assertions that exist purely to catch a stale `tail` —
> look for the tests that remove an element and then append one.

### How the list changes shape

```mermaid
flowchart LR
    subgraph S0["empty"]
        h0(("head")) --> z0(("null"))
    end
    subgraph S1["after addLast(A)"]
        h1(("head")) --> A1["A"] --> z1(("null"))
    end
    subgraph S2["after addLast(B)"]
        h2(("head")) --> A2["A"] --> B2["B"] --> z2(("null"))
    end
    subgraph S3["after addFirst(Z)"]
        h3(("head")) --> Z3["Z"] --> A3["A"] --> B3["B"] --> z3(("null"))
    end
    S0 --> S1 --> S2 --> S3
```

Notice what never happens in that sequence: **nothing moves**. No element is
copied, no block is resized, no memory is reallocated. Adding to a linked list
creates one node and rewrites one or two arrows, and the elements that were
already there are not touched at all. That is the property you are buying.

---

## 3. Why generics?

The class is declared:

```java
public class SinglyLinkedList<T> implements Iterable<T>
```

`<T>` is a **type parameter** — a placeholder you fill in when you create a
list. One class then serves every element type:

```java
SinglyLinkedList<String>  names   = new SinglyLinkedList<>();
SinglyLinkedList<Integer> numbers = new SinglyLinkedList<>();
SinglyLinkedList<Book>    shelf   = new SinglyLinkedList<>();
```

Two things follow, and both are the point:

**The compiler rejects the wrong type going in.**

```java
names.addLast("Asha");   // fine
names.addLast(42);       // does not compile -- caught before the program runs
```

**The value comes back already typed, with no cast.**

```java
String  n = names.get(0);      // no cast, cannot fail
int len   = names.first().length();
```

Without generics the list would store `Object`, every read would need
`(String) list.get(0)`, and a mistake would surface as a `ClassCastException` at
run time in front of a user rather than as a red squiggle in your editor.

One honest limitation, visible in `toArray()`: Java **erases** type parameters
at compile time, so at run time this class genuinely does not know what `T` was.
That is why `toArray()` returns `Object[]` and not `T[]` — you cannot create an
array of a type you do not know. It is a limitation of Java generics, not of
linked lists.

---

## 4. Linked list vs `ArrayList` vs array — advantages and disadvantages

This is the section to remember. Everything else in this README is detail.

### The one-sentence version

An `ArrayList` is fast to *read* and slow to *reshape*; a linked list is the
opposite.

### Side by side

| | Singly linked list | `ArrayList` | Plain array |
|---|---|---|---|
| Memory layout | scattered nodes, joined by references | one contiguous block | one contiguous block |
| Access by index | **O(n)** — walk from the head | **O(1)** | **O(1)** |
| Insert / remove at the front | **O(1)** | O(n) — shift everything right | O(n), and only if there is room |
| Insert / remove at the back | O(1) add, **O(n) remove** | **amortised O(1)** | O(1) if there is room |
| Insert / remove in the middle | O(n) to find, then **O(1)** to relink | O(n) to find *and* O(n) to shift | O(n) |
| Insert / remove at a cursor you already hold | **O(1)** | O(n) | O(n) |
| Growing | never resizes, never copies | occasionally doubles and copies everything | fixed size — you allocate a new one |
| Memory per element | element + one reference + object header | element + slack in the array | element only |
| Cache friendliness | **poor** — each hop may be a cache miss | **excellent** — the prefetcher wins | **excellent** |
| Worst-case pause | none; every add is genuinely O(1) | the resize copy | the manual re-allocation |
| Split / join / splice | **O(1)** — rewrite one arrow | O(n) | O(n) |

### Advantages of a linked list

1. **Insertion and deletion at the front are O(1)** — no shifting, ever. An
   `ArrayList` has to move every element one slot to make room at index 0.
2. **Insertion and deletion anywhere are O(1) once you are standing there.**
   If you already hold a reference into the sequence (the classic case: you are
   iterating and want to drop the current element), a linked list rewrites one
   arrow. An array-backed list moves everything after that point.
3. **No resizing, and no copy pauses.** An `ArrayList` grows by allocating a
   bigger array and copying the whole thing across. Averaged out that is cheap,
   but the individual operation that triggers it is O(n). A linked list has no
   equivalent — every add costs the same as every other add, which matters when
   you care about worst case rather than average.
4. **It uses exactly the memory it needs**, allocated one node at a time. An
   `ArrayList` carries slack, and needs a *contiguous* block, which can fail on
   a fragmented heap even when plenty of total memory is free.
5. **Splicing is free.** Joining two lists, or cutting one in half at a known
   node, is a single assignment. Doing that to an array means copying.
6. **It is the natural shape for a stack or a queue.** `addFirst` +
   `removeFirst` is a stack; `addLast` + `removeFirst` is a queue. Both are O(1)
   with no ceremony.
7. **It is the substrate for other structures.** Hash-table buckets, adjacency
   lists, free lists in allocators, and the undo chains in editors are all
   linked lists underneath.

### Disadvantages of a linked list

1. **No random access.** `get(i)` is O(i). This is not a small constant factor —
   it is a different growth class, and it is why the demo's index-reading loop
   is hundreds of times slower than the `ArrayList` version.
2. **Cache behaviour is bad, and it is worse than the Big-O suggests.** Array
   elements sit together, so reading one pulls the next few into cache for free.
   Nodes are scattered, so each hop can be a fresh trip to main memory. In
   practice an `ArrayList` frequently wins even at operations where the linked
   list has the better complexity, simply because n has to get large before O(1)
   pointer chasing beats O(n) contiguous scanning.
3. **Memory overhead per element.** Every element carries a reference plus an
   object header — commonly 16–24 extra bytes per element on a 64-bit JVM. For a
   million `Integer`s that overhead can exceed the payload.
4. **`removeLast` is O(n)** on a *singly* linked list, because no node knows its
   predecessor. Knowing where the end is does not help.
5. **Backwards iteration is impossible** without reversing the list or building
   a separate structure.
6. **More code, more bugs.** Every relink has to keep the head, the last node
   and the count consistent. An `ArrayList` has none of those invariants to get
   wrong.
7. **It is rarely the right default.** In real Java code, `ArrayList` is correct
   the overwhelming majority of the time, and `ArrayDeque` beats a linked list
   for queue and stack duty too. Learn linked lists because they teach pointers,
   because half of algorithmic interviewing is built on them, and because they
   are the internals of things you *will* use — not because you should reach for
   one by default.

### So when should you actually use one?

| Situation | Use |
|---|---|
| Mostly reading by index | `ArrayList` |
| Mostly appending, sometimes reading | `ArrayList` |
| Queue or stack | `ArrayDeque` |
| Constant insert/remove at the front, no indexing | linked list |
| You hold a cursor into the sequence and edit there | linked list |
| Frequent splicing, splitting or joining of sequences | linked list |
| Hard real-time: no operation may ever pause for a resize | linked list |
| You need to teach or learn pointers | linked list, without question |

The demo measures the two extremes rather than asserting them. On a recent
laptop, inserting 60,000 items at the front took about **2 ms** for this list
and about **160 ms** for an `ArrayList` — while reading the first 20,000 items
by index took about **1 ms** for the `ArrayList` and about **357 ms** for this
list. Run `./gradlew demo` and see what your machine says.

---

## 5. Every operation, explained with diagrams

In every diagram below, a dashed arrow is one that has just been written.

### 5.1 `addFirst(value)` — O(1) time, O(1) space

Make a node, point it at the old head, call it the new head. If the list was
empty, the new node is the tail as well.

```mermaid
flowchart LR
    head(("head")) -.->|"2. head = fresh"| NEW["X (new)"]
    NEW -.->|"1. fresh.next = head"| A["A"]
    A --> B["B"] --> z(("null"))
```

No walking, no shifting. This is the operation a linked list wins outright.

### 5.2 `addLast(value)` — O(1) time, O(1) space

Because the last node is cached, appending needs no walk.

```mermaid
flowchart LR
    h(("head")) --> A["A"] --> B["B"]
    B -.->|"1. tail.next = fresh"| NEW["X (new)"]
    NEW --> z(("null"))
    tail(("tail")) -.->|"2. tail = fresh"| NEW
```

Without that cached reference this would be an O(n) walk to find the end — which
is exactly what the textbook version of the structure has to do.

### 5.3 `insertAt(index, value)` — O(index) time, O(1) space

Walk to the node *before* the target slot, then rewrite two arrows. Index `0`
delegates to `addFirst`; index `size` delegates to `addLast`.

```mermaid
flowchart LR
    P["previous<br/>(at index-1)"] -.->|"2. previous.next = fresh"| NEW["X (new)"]
    NEW -.->|"1. fresh.next = previous.next"| Q["old next<br/>(at index)"]
    Q --> R["..."]
```

The relinking is two assignments — O(1). All the cost is in *finding* the
previous node, and no cleverness avoids that walk. Note the order: point the new
node at the rest of the chain *before* you redirect the previous node, or you
lose the tail of the list.

### 5.4 `get(index)` / `set(index, value)` — O(index) time, O(1) space

There is no random access. A cursor starts at the head and follows `index`
arrows.

```mermaid
flowchart LR
    h(("head")) --> A["A<br/>i=0"] --> B["B<br/>i=1"] --> C["C<br/>i=2 ← stop"] --> D["D<br/>i=3"]
```

This is the single biggest practical difference from an `ArrayList`, and it is
the reason this loop is a trap:

```java
for (int i = 0; i < list.size(); i++) {   // O(n^2) in total
    System.out.println(list.get(i));      // each get() restarts at the head
}

for (String value : list) {               // O(n) in total
    System.out.println(value);            // the iterator keeps its place
}
```

Both print the same thing. On a list of 100,000 elements one of them finishes
instantly and the other does not finish at all.

### 5.5 `indexOf` / `lastIndexOf` / `contains` — O(n) time, O(1) space

A linear scan from the head, comparing with `Objects.equals(a, b)` rather than
`a.equals(b)` so that `null` elements do not throw.

`indexOf` can stop at the first match. `lastIndexOf` cannot: to search backwards
you would need backward arrows, so instead it scans the whole list and remembers
the most recent hit. Same complexity class, but it never exits early.

### 5.6 `removeFirst()` — O(1) time, O(1) space

Move the head one node along. The old first node is now unreachable, and the
garbage collector takes it from there — we never "delete" anything.

```mermaid
flowchart LR
    OLD["A (dropped)"] -.-> B
    head(("head")) -.->|"head = head.next"| B["B"]
    B --> C["C"] --> z(("null"))
```

If that was the only node, the tail reference has to be cleared too — miss that
and the next append attaches to a node that is no longer part of the list.

### 5.7 `removeLast()` — O(n) time, O(1) space

The operation a singly linked list is bad at, and it is worth being precise
about why. We know *where* the last node is. What we need is the node
**before** it, and no node carries a backward arrow — so we walk from the head
looking for the node whose `next` is the tail.

```mermaid
flowchart LR
    h(("head")) --> A["A"] --> B["B"] --> C["C ← walk stops here"] --> D["D (dropped)"]
    C -.->|"cursor.next = null"| z(("null"))
    tail(("tail")) -.->|"tail = cursor"| C
```

A **doubly** linked list stores that backward arrow in every node and does this
in O(1). That is the main thing the extra pointer per node buys, and the main
reason `java.util.LinkedList` is doubly linked.

### 5.8 `removeAt(index)` / `remove(value)` — O(index) / O(n)

Both come down to the same move: find the node before the victim, and point it
past the victim.

```mermaid
flowchart LR
    P["previous"] -.->|"previous.next = removed.next"| Q["next"]
    P --> R["removed (dropped)"]
    R --> Q
```

`removeAt(0)` delegates to `removeFirst`, because the head has no predecessor.
If the victim was the last node, the tail reference has to follow it back.

### 5.9 `removeIf(predicate)` — O(n) time, O(1) space

One pass, carrying a cursor on the node *behind* the one being examined — the
standard "previous/current" idiom for editing a singly linked list in place.

```mermaid
flowchart LR
    prev["previous<br/>(last kept node)"] --> cur["current<br/>(under test)"] --> nxt["next<br/>(saved first)"]
```

Three things must be handled and each has a test: dropping the *first* node (no
previous exists), dropping the *last* node (the tail must move back), and
dropping *every* node (both ends must end up empty). Note the alternative —
calling `remove(value)` in a loop — would be O(n²), because each call restarts
the search from the head.

### 5.10 `clear()` — O(1) time, O(1) space

Drop the head and the tail, reset the count. Nothing references the first node
any more, so the entire chain becomes garbage in one go. There is no array to
null out element by element.

### 5.11 `iterator`, `toList`, `toArray`, `toString`, `equals`, `hashCode`

`iterator()` returns a small object holding one cursor; that is what makes the
enhanced `for` loop work on our own class, and it is why iterating is O(n) in
total rather than O(n²).

`toList()` and `toArray()` copy into a new structure — O(n) time and O(n) space,
and the copy is independent of the list.

`toString()` renders `[A -> B -> C]`, and `[]` when empty.

`equals`/`hashCode` treat two lists as equal when they hold equal elements **in
the same order**, and the hash is computed the same way `java.util.List` defines
it, so the two agree.

---

## 6. The classic algorithms

These four are why linked lists are an interview staple. All of them run in
**O(n) time and O(1) extra memory**, and all of them work by holding two cursors
instead of one.

### 6.1 `reverse()` — in place, O(n) time, O(1) space

Three cursors walk the list once, and each node's arrow is turned around as it
is passed. The critical detail: **save `next` before flipping the arrow**,
because flipping it destroys the only route to the rest of the list.

```mermaid
flowchart TB
    subgraph B0["start"]
        direction LR
        p0(("previous<br/>null")) ~~~ a0["A"] --> b0["B"] --> c0["C"] --> z0(("null"))
    end
    subgraph B1["after one step"]
        direction LR
        a1["A"] --> n1(("null"))
        b1["B"] --> c1["C"] --> z1(("null"))
        p1(("previous")) --> a1
        u1(("current")) --> b1
    end
    subgraph B2["after two steps"]
        direction LR
        b2["B"] --> a2["A"] --> n2(("null"))
        c2["C"] --> z2(("null"))
        p2(("previous")) --> b2
        u2(("current")) --> c2
    end
    subgraph B3["done"]
        direction LR
        h3(("head")) --> c3["C"] --> b3["B"] --> a3["A"] --> n3(("null"))
        t3(("tail")) --> a3
    end
    B0 --> B1 --> B2 --> B3
```

Traced out in full:

| Step | previous | current | action |
|---|---|---|---|
| 0 | `null` | A | — |
| 1 | A | B | save `next = B`, then `A.next = null` |
| 2 | B | C | save `next = C`, then `B.next = A` |
| 3 | C | `null` | save `next = null`, then `C.next = B` |
| end | — | — | `head = C`, `tail = A` |

No node is created or copied. Reversing an array means moving n *values*;
reversing a linked list means rewriting n *arrows* and swapping two fields.

`reversed()` is the non-destructive alternative: it builds a new list by
prepending each element, which costs O(n) space but leaves the original alone.

### 6.2 `findMiddle()` — the tortoise and the hare

Two cursors start at the head. `slow` takes one step per iteration, `fast` takes
two. When `fast` runs out of room to take two more steps, it has covered twice
the ground — so `slow` is standing on the middle.

```mermaid
flowchart LR
    A["A"] --> B["B"] --> C["C ← slow ends here"] --> D["D"] --> E["E ← fast ends here"]
```

| Step | slow | fast |
|---|---|---|
| start | A | A |
| 1 | B | C |
| 2 | C | E |
| — | `fast.next` is `null`: stop | answer is **C** |

For an even-length list there are two middles, and this returns the **second**
one — for `A, B, C, D` the answer is `C`. That is the usual convention; the
important thing is to know which one you chose.

Why not just read the cached count and walk half of it? Because that only works
when a count exists. Plenty of sequences cannot be measured for free — a network
stream, a file read a line at a time, an iterator that cannot be rewound. The
race needs no length at all, which is why the same trick underlies cycle
detection, palindrome checking and list reordering.

### 6.3 `nthFromEnd(n)` — two cursors, held apart

Same idea, different spacing. Send one cursor `n` steps ahead, then move both at
the same pace. When the leader falls off the end, the follower is exactly `n`
from it.

```mermaid
flowchart LR
    A["A"] --> B["B"] --> C["C"] --> D["D ← follower"] --> E["E"] --> z(("null ← leader"))
```

That diagram is `nthFromEnd(2)` on a five-element list: the leader started two
ahead, and both moved together until the leader ran out. One pass, no length
arithmetic, no second traversal.

### 6.4 `hasCycle()` — Floyd's algorithm

The same two speeds, asking a different question. If the chain loops, the fast
cursor keeps lapping the slow one inside the loop and they must eventually land
on the same node. If it does not loop, the fast cursor simply falls off the end.

```mermaid
flowchart LR
    h(("head")) --> A["A"] --> B["B"] --> C["C"] --> D["D"]
    D -->|"tail.next = B"| B
```

Nothing in this class's public API can build that picture — the only way to make
one is a package-private hook that exists purely so this method can be
demonstrated and tested. The check is still worth having, because a hand-built
or corrupted chain can loop, and on a cyclic list both `toString()` and the
iterator run forever.

The obvious alternative — remembering every node you have visited in a
`HashSet` — is also O(n) time but **O(n) space**. Floyd's needs two variables.

---

## 7. Complexity summary

`n` is the number of elements, `i` an index, `k` the size of a bulk argument.
"Space" means *extra* memory beyond the list itself.

| Operation | Time | Space | Why |
|---|---|---|---|
| `size`, `isEmpty` | O(1) | O(1) | the count is cached |
| `first` | O(1) | O(1) | the head is right there |
| `last` | O(1) | O(1) | only because the last node is cached |
| `get(i)`, `set(i)` | O(i) | O(1) | no random access — follow `i` arrows |
| `indexOf`, `contains` | O(n) | O(1) | linear scan, can stop early |
| `lastIndexOf` | O(n) | O(1) | linear scan, can **not** stop early |
| `addFirst` | O(1) | O(1) | one node, two assignments |
| `addLast`, `add` | O(1) | O(1) | only because the last node is cached |
| `insertAt(i)` | O(i) | O(1) | walk to `i-1`, then relink |
| `addAll(k)` | O(k) | O(k) | k appends, k new nodes |
| `removeFirst` | O(1) | O(1) | move the head along |
| `removeLast` | **O(n)** | O(1) | no backward arrow: the predecessor must be re-found |
| `removeAt(i)` | O(i) | O(1) | walk to `i-1`, then relink |
| `remove(value)` | O(n) | O(1) | find, then relink |
| `removeIf` | O(n) | O(1) | one pass with a previous/current pair |
| `clear` | O(1) | O(1) | drop the references, let the GC work |
| `reverse` | O(n) | O(1) | in place: n arrows rewritten |
| `reversed` | O(n) | O(n) | builds a second list |
| `findMiddle` | O(n) | O(1) | one pass, ~1.5n node visits |
| `nthFromEnd` | O(n) | O(1) | one pass, two cursors |
| `hasCycle` | O(n) | O(1) | two cursors; the `HashSet` alternative is O(n) space |
| `iterator` | O(1) create, O(n) full walk | O(1) | one cursor |
| `toString` | O(n) | O(n) | builds a string |
| `toList`, `toArray` | O(n) | O(n) | builds a copy |
| `equals`, `hashCode` | O(n) | O(1) | one pass |

### What the notation is hiding

Big-O describes **growth**, not speed. Two things it deliberately ignores are
worth naming, because both matter in practice:

- **Constants.** `findMiddle` visits about 1.5n nodes and a count-then-walk
  version visits about 2n. Both are O(n). The first is still meaningfully
  cheaper.
- **Memory locality.** Every row above assumes one node hop costs the same as
  one array step. It does not — the array step is often an order of magnitude
  cheaper, because the hardware prefetches contiguous memory and cannot predict
  a pointer chase. This is why an `ArrayList` beats a linked list at real
  workloads far more often than the table suggests.

### How the costs grow

| n | `addFirst` | `get(n/2)` | `removeLast` |
|---|---|---|---|
| 10 | 1 step | 5 hops | 9 hops |
| 1,000 | 1 step | 500 hops | 999 hops |
| 1,000,000 | 1 step | 500,000 hops | 999,999 hops |

The left column is the promise of a linked list. The right two are the price.

---

## 8. Watch it move: `docs/animation.html`

Open [`docs/animation.html`](docs/animation.html) in any browser — no server, no
build step, no dependencies. Pick an operation from the sidebar and step through
it. For each step you get:

- the chain drawn as boxes and arrows, with the cursors labelled and the node
  being touched highlighted,
- the matching statement of the real implementation highlighted in a code panel,
- a plain-English note on what just happened and why,
- the time and space complexity of the operation on screen throughout.

It also carries the complexity table and the advantages/disadvantages comparison
from this README, so it stands alone as a revision aid.

There is a **Narration** button next to the playback controls. It is off until
you press it — the page never makes a sound on its own — and when it is on, each
step's note is read aloud by the browser's own speech synthesiser. Nothing is
downloaded for it, so it works offline, and switching it off silences it
immediately. Pair it with **Play** and the animation talks you through the
operation while it runs.

Suggested order: `addFirst`, `addLast`, `insertAt`, `removeFirst`, `removeLast`
(watch the walk), `removeIf`, then `reverse` — which is the one worth stepping
through several times.

---

## 9. Prefer to be talked through it? Watch the video

[`videos/singly-linked-list-explained.mp4`](videos/singly-linked-list-explained.mp4)
is a narrated walkthrough of this project, built from the same animation. It
assumes no prior knowledge: it opens with what a linked list *is* and how it
differs from an array, then works through the operations, the two-pointer
algorithms, and the comparison with `ArrayList`.

About twenty-four and a half minutes, 1080p, no prior knowledge assumed. The
last third is a guided tour of [`docs/animation.html`](docs/animation.html)
running live.

| Time | Section |
|---|---|
| 00:00 | What a linked list is |
| 01:33 | The one fact everything follows from |
| 02:23 | Against the array you already know |
| 03:24 | The node and the list, in code |
| 04:50 | Adding at the front |
| 06:24 | Adding at the back, and the tail cache |
| 07:10 | Reading by position means walking |
| 08:11 | Removing from the front |
| 08:52 | Removing from the back, and why it costs |
| 10:00 | Editing in place: previous and current |
| 11:02 | Reversing in place |
| 13:13 | Two cursors at different speeds |
| 14:15 | Nth from the end, and cycle detection |
| 15:32 | What everything costs |
| 16:39 | Why the class is generic |
| 17:26 | Running it |
| 18:10 | Measured against `ArrayList` |
| 19:01 | The animation, running |
| 22:54 | Go and break it |
| 23:26 | Three sentences to keep |

The script, the slides and the pipeline that builds all of this live in
[`videos/`](videos); what the video has to be is specified in
[`docs/video-spec.md`](docs/video-spec.md), and
[`videos/README.md`](videos/README.md) carries a ready-made video description.

The media files are deliberately **not committed** — `.gitignore` excludes the
`.mp4`, `.m4a`, `.srt` and `poster.png` — so a fresh clone will have the build
scripts but not the video. Run `videos/build_video.sh` to produce it.

---

## 10. How Gradle works

### 10.1 What Gradle is

Gradle is a **build tool**. It automates the boring steps: find the sources,
download libraries, compile, run the tests, package a jar. You describe *what*
you want in `build.gradle.kts`; Gradle works out *how* and in what order.

### 10.2 The wrapper — why you do **not** install Gradle

The four files `gradlew`, `gradlew.bat` and `gradle/wrapper/*` are the
**wrapper**. The first time you run `./gradlew`, it downloads the exact Gradle
version this project expects and uses that. Everyone who builds the project
therefore builds it with the same Gradle, and nobody has to install anything.

Always run `./gradlew <task>`, never a bare `gradle <task>`.

### 10.3 Reading `build.gradle.kts`

| Block | What it does |
|---|---|
| `plugins { id("java") }` | teaches Gradle to compile Java and run JUnit |
| `plugins { id("application") }` | adds the `run` task that launches `Main` |
| `java { toolchain { ... } }` | demands Java 21, and fetches a JDK if yours is older |
| `application { mainClass.set(...) }` | which class has `main` |
| `repositories { mavenCentral() }` | where libraries are downloaded from |
| `dependencies { ... }` | Lombok and JUnit 5 |
| `tasks.test { useJUnitPlatform() }` | without this, Gradle looks for JUnit 4 and finds nothing |
| `tasks.register<Exec>("showGenerated")` | a helper that runs `javap` to show what Lombok wrote |
| `tasks.register("demo")` | a friendlier alias for `run` |

### 10.4 Tasks and the build lifecycle

```mermaid
flowchart LR
    compileJava --> classes --> jar --> assemble --> build
    classes --> compileTestJava --> testClasses --> test --> check --> build
```

Ask for `build` and Gradle works backwards through that graph, running only what
is needed. Useful entry points:

| Task | Does |
|---|---|
| `./gradlew classes` | compile the main sources |
| `./gradlew test` | compile and run the tests |
| `./gradlew build` | compile, test, and package |
| `./gradlew demo` | run `Main` |
| `./gradlew clean` | delete `build/` |
| `./gradlew tasks` | list everything available |

### 10.5 Where the output goes

```
build/
├── classes/java/main/      compiled .class files
├── classes/java/test/      compiled test classes
├── reports/tests/test/     an HTML test report -- open index.html
├── test-results/test/      the same results as XML
└── libs/                   the packaged jar
```

Nothing in `build/` is ever edited by hand, and it is not committed.

### 10.6 Incremental builds

Gradle remembers what it built and from what. Run `./gradlew build` twice and
the second run prints `UP-TO-DATE` for everything and finishes in under a
second. If you ever suspect the cache is lying to you, `./gradlew clean build`
settles it.

### 10.7 Lombok, and what annotation processing means

Lombok is an **annotation processor**: it runs *during compilation* and writes
boilerplate into the `.class` files. `@Getter` on a field means the compiled
class has a `getX()` method that appears nowhere in the source.

The build declares it twice, and both lines are needed:

```kotlin
compileOnly("org.projectlombok:lombok:$lombokVersion")        // needed to compile
annotationProcessor("org.projectlombok:lombok:$lombokVersion") // switches generation ON
```

Declaring only the first compiles but generates **nothing**, and the resulting
"cannot find symbol: method getTitle()" points nowhere near the real cause. The
same pair is repeated for the test sources.

To see what it actually wrote:

```bash
./gradlew showGenerated
```

If your IDE underlines Lombok-generated methods in red while Gradle builds
happily, install the Lombok plugin for your IDE — the compiler knows about them
and your editor does not.

Where Lombok is used here: `Node` gets its two-argument constructor and a
`toString` that prints only the value (printing `next` would walk the whole
chain), and `Main.Book` gets a constructor, getters and setters.

---

## 11. How to run the demo

```bash
# macOS / Linux
./gradlew demo

# Windows
gradlew.bat demo
```

The demo prints eight sections: building a list, reading from it, removing from
it, traversing and converting, the classic algorithms, a list of your own type,
a measured comparison against `ArrayList`, and the edge cases. Read it with
[`Main.java`](src/main/java/org/jk/dsa/learning/Main.java) open beside it.

The comparison section is the one to pay attention to — it times the two
workloads where the structures fail in opposite directions, on your machine
rather than in the abstract.

### Running the jar directly

```bash
./gradlew build
java -cp build/classes/java/main org.jk.dsa.learning.Main
```

---

## 12. How to run the tests

```bash
./gradlew test
```

81 tests, grouped by area. The build prints one line per test; the HTML report
at `build/reports/tests/test/index.html` is easier to read when something fails.

### Running just some tests

```bash
./gradlew test --tests '*Removing*'          # one nested group
./gradlew test --tests '*reverse*'           # anything about reversal
./gradlew test --tests '*.SinglyLinkedListTest'
./gradlew test --rerun-tasks                 # force a re-run
```

### How a test is written

```java
@Test
@DisplayName("removeLast returns the value and moves the tail back")
void removeLast() {
    SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");
    assertEquals("C", list.removeLast());
    assertEquals(List.of("A", "B"), list.toList());
    assertEquals("B", list.last());

    list.addLast("D");                                  // the real check
    assertEquals(List.of("A", "B", "D"), list.toList());
}
```

The last two lines are the interesting ones. Checking the contents after a
removal proves very little; appending afterwards is what proves the cached
last-node reference moved with it. Several tests in the suite are shaped that
way deliberately.

### Prove the tests actually test something

Break the implementation on purpose and watch what fails. For example, in
`removeAt`, delete the two lines that move the tail back when the last node is
removed, then run `./gradlew test`. Four or five tests should turn red, and each
message should point straight at the mistake. A test suite you have never seen
fail is a test suite you do not know the strength of.

---

## 13. How to debug the code

### 13.1 In IntelliJ IDEA

1. Open the `singly-linked-list` folder as a Gradle project.
2. Open `SinglyLinkedList.java` and click in the gutter next to the first
   statement of `reverse()` to set a breakpoint.
3. Open `Main.java`, right-click `main`, choose **Debug 'Main.main()'**.
4. When it stops, use **Step Over** (F8) and watch the *Variables* pane.

Add a **watch** on `previous`, `current` and `next` and step through the whole
loop once. Seeing the three references leapfrog each other is worth more than
any diagram, including the ones above.

### 13.2 In VS Code

Install the Extension Pack for Java, open the folder, click the **Run|Debug**
lens above `main`, and set breakpoints by clicking to the left of a line number.

### 13.3 Debugging a test instead

Debugging a single test is usually better than debugging the demo, because the
setup is three lines and the failure is precise. Right-click any test method and
choose **Debug**.

### 13.4 Poor-man's debugging

There is nothing wrong with a print statement in a loop:

```java
while (current != null) {
    System.out.println("previous=" + previous + " current=" + current);
    ...
}
```

Because `Node`'s `toString` prints only the value, that line is safe. Had it
printed `next` as well, it would print the entire rest of the chain on every
iteration — and loop forever on a cyclic list.

### 13.5 Reading a failing test

```
expected: <[A, B, D]> but was: <[A, B]>
    at SinglyLinkedListTest$Removing.removeLast(SinglyLinkedListTest.java:271)
```

Read it as: "after removing the last element and appending D, the D did not
arrive." Which means the append went somewhere that is no longer in the list.
Which means the cached last-node reference is stale. The failure message names
the invariant, not just the line.

---

## 14. Exercises

Roughly in order of difficulty. Each one has a natural test to write first.

1. **`middleIndex()`** — return the *index* the slow cursor lands on, not the
   value.
2. **`addAll(int index, Iterable)`** — bulk insert in the middle. What is the
   complexity, and can you avoid making it O(k·n)?
3. **`swap(int i, int j)`** — exchange two elements. Do it by moving values,
   then do it by relinking nodes, and compare the two.
4. **`rotate(int k)`** — move the first `k` elements to the end, in O(n) time
   and O(1) space.
5. **`removeDuplicates()`** — first assuming the list is sorted (O(n) time, O(1)
   space), then not assuming it. What does the unsorted version cost?
6. **`merge(SinglyLinkedList<T> other, Comparator<T>)`** — merge two sorted
   lists without creating a single new node.
7. **`sort(Comparator<T>)`** — merge sort. Splitting is O(1) once you know the
   middle, and merging needs no extra array. Why is quicksort a poor fit here?
8. **`isPalindrome()`** — O(n) time, O(1) space. Find the middle, reverse the
   second half, compare, then put it back.
9. **`cycleStart()`** — return the first node inside a loop, not just whether one
   exists.
10. **Make it doubly linked.** Add a `previous` field, fix everything that
    breaks, and re-derive the complexity table. Which rows changed? What did the
    extra reference per node cost in memory?
11. **Make `size()` O(n)** by deleting the cached count, and fix every method
    that depended on it. This is the fastest way to feel what the cache was
    buying.

---

## 15. Troubleshooting

| Symptom | Cause | Fix |
|---|---|---|
| `permission denied: ./gradlew` | the wrapper lost its executable bit | `chmod +x gradlew` |
| `Unsupported class file major version` | your JDK is older than the build expects | install JDK 21, or let the toolchain fetch one |
| First build hangs for a minute | Gradle and the dependencies are being downloaded | wait; later builds are seconds |
| IDE says `getTitle()` does not exist, but Gradle builds fine | Lombok plugin missing in the IDE | install the Lombok plugin and enable annotation processing |
| `cannot find symbol` for a Lombok method during the Gradle build | the `annotationProcessor` line is missing | both Lombok lines are required, per source set |
| Tests "pass" but nothing ran | `useJUnitPlatform()` missing, or a bad `--tests` filter | check the filter; run without `-q` so the per-test lines print |
| The program hangs while printing a list | the chain has a cycle | call `hasCycle()` before printing |
| `NullPointerException` in a comparison | `a.equals(b)` on a `null` element | use `Objects.equals(a, b)` |
| A loop over `get(i)` takes forever | it is O(n²) | iterate with an enhanced `for` loop |
| `./gradlew clean` then everything recompiles | that is what clean means | only use it when you suspect stale output |

---

## License / intent

This project exists to be read, run, broken and rebuilt. Copy it, change it,
and use it to teach someone else — that is the whole point of it.

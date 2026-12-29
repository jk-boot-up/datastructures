# Disjoint Set (Union-Find) in Java

**Islands get bridges, and we want to know at once: can I walk from this one to that one?**

![Disjoint Set (Union-Find)](docs/images/structure.svg)

Elements in groups that never overlap, for two questions: are these two in the same group, and make one group of these two.

Each element points at one above it, and the one at the top stands for the whole group. Two rules keep the way to the top short. When two groups are joined, the top of the smaller one goes below the top of the larger one. And after each search, all elements on the way point straight at the top.

## The example

Islands joined by bridges: are these two towns connected?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Eight islands without a bridge | each island is a group of its own: Ash \| Bay \| Cove \| Dale \| Elm \| Fern \| Glen \| Hill |
| Bridges are built | Ash and Bay get a bridge, and Bay goes below Ash, as top(those below): Ash(Bay) \| Cove \| Dale \| Elm \| Fern \| Glen \| Hill |
| Can I walk there | from Bay to Dale? go up from both: Ash and Ash, so yes |
| The smaller group goes below | a bridge from Elm to Bay: Elm is alone, and the other group has 4, so Elm goes below Ash |
| The way gets shorter | the same islands, but all bridges were built between groups of the same size: Ash(Bay Cove(Dale) Elm(Fern Glen(Hill))) |
| Any type of element | GenericRecursiveDisjointSet&lt;Island>: the top of Bay (7 beaches) is Ash (3 beaches) |
| Good days and bad days | 1,024 islands, always joined in groups of the same size, which is the worst that can happen |

- **[The story, step by step](docs/disjoint-set-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add` | Adds an element, which is a group of its own. O(1). |
| `find` | The top of an element's group. Average almost O(1) over many searches, worst O(log n) for a single one. |
| `join` | Makes one group of two. Costs two searches, and O(1) after that. |

The demo measures it, and prints:

```text
each island looks for its top: best 0, average 2.0, worst 10 steps up
and once more: best 0, average 1.0, worst 1 steps up
find, connected and join: average almost O(1) over many, worst O(log n) for a single one
without the two rules, the islands could stand in one long line, and then it would be O(n)
space: O(n), two numbers for each island
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `add`

```java
/** Adds an element, which is a group of its own. O(1). @return its number */
public int add(V element) {
    if (size == elements.length) {
        throw new IllegalStateException("overflow: there is only room for " + size + " elements");
    }
    elements[size] = element;
    above[size] = size;
    members[size] = 1;
    groups++;
    return size++;
}
```

From [GenericRecursiveDisjointSet.java](src/main/java/com/jk/explore/disjointsetgenericrecursive/GenericRecursiveDisjointSet.java).

### `find`

```java
/** The top of an element's group. Average almost O(1) over many searches, worst O(log n) for a single one. */
public int find(int number) {
    check(number);
    steps.enter();
    if (above[number] != number) {          // base case: the top points at itself
        steps.up();
        above[number] = find(above[number]);
    }
    steps.exit();
    return above[number];
}
```

From [GenericRecursiveDisjointSet.java](src/main/java/com/jk/explore/disjointsetgenericrecursive/GenericRecursiveDisjointSet.java).

### `join`

```java
/** Makes one group of two. Costs two searches, and O(1) after that. @return false if they were in the same group */
public boolean join(int a, int b) {
    int top = find(a);
    int other = find(b);
    if (top == other) {
        return false;
    }
    if (members[top] < members[other]) {
        int smaller = top;
        top = other;
        other = smaller;
    }
    above[other] = top;
    members[top] += members[other];
    groups--;
    return true;
}
```

From [GenericRecursiveDisjointSet.java](src/main/java/com/jk/explore/disjointsetgenericrecursive/GenericRecursiveDisjointSet.java).

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/disjointsetgenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveDisjointSet.java](src/main/java/com/jk/explore/disjointsetgenericrecursive/GenericRecursiveDisjointSet.java) | Elements in groups that never overlap, for two questions: are these two in the same group, and make one group of these two. |
| [GenericRecursiveDisjointSetDemo.java](src/main/java/com/jk/explore/disjointsetgenericrecursive/GenericRecursiveDisjointSetDemo.java) | Follows eight islands that get more and more bridges. |
| [Island.java](src/main/java/com/jk/explore/disjointsetgenericrecursive/Island.java) | An island: a type of our own. |
| [Lines.java](src/main/java/com/jk/explore/disjointsetgenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [StepCounter.java](src/main/java/com/jk/explore/disjointsetgenericrecursive/StepCounter.java) | Counts what a disjoint-set operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/disjointsetgenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveDisjointSetTest.java](src/test/java/com/jk/explore/disjointsetgenericrecursive/GenericRecursiveDisjointSetTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-disjoint-set-v1](../04-disjoint-set-v1) | with loops, for one type of element |
| [04-disjoint-set-v2](../04-disjoint-set-v2) | recursively, for one type of element |
| [04-disjoint-set-v3](../04-disjoint-set-v3) | with loops, for any type of element |
| **04-disjoint-set-v4** | recursively, for any type of element (this project) |

---

Graphs. Before this: [Edge List](../../graphs/03-edge-list-v1) · Next: [Gap Buffer](../../strings/01-gap-buffer) · [All projects](../../index.md)

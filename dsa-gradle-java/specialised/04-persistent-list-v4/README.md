# Persistent List in Java

**A list that never changes: each edit gives a new one, and nearly everything is shared.**

![Persistent List](docs/images/structure.svg)

A list that never changes. Each change gives a new list, and the old one stays as it was.

The two share all nodes behind the change. Only the nodes in front of it have to be made again, because the first of them has to lead to something new, and so has the one before it, up to the front.

The changes are written recursively: each call makes one node, and leaves the rest of the list to the next call.

## The example

Every earlier version of a document, kept for free. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Going back to yesterday | a letter is changed again and again, and we want to be able to go back to every earlier state |
| A list that never changes | so never change a list, but make a new one that uses as much as it can of the old one |
| One more line at the front | second: Monday / Dear Ben, / how are you? / Yours, Ann |
| Changing a line | third:  Monday / Dear Ben, / come to tea! / Yours, Ann |
| Taking a line out, and putting one in | fourth: Dear Ben, / come to tea! / Yours, Ann |
| Everything is still there | first:  Dear Ben, / how are you? / Yours, Ann |
| Any type of value | GenericRecursivePersistentList&lt;Line>: Hello! by Ben, then Hello you! by Cat |
| How deep the calls go | changing the last of 1,000,000 lines: StackOverflowError, one waiting call for each node |
| Good days and bad days | 1,000 lines, and each is changed once: best 1, average 500.5, worst 1,000 nodes made |

- **[The story, step by step](docs/persistent-list-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `get` | O(1) at the front, O(n) at the end. |
| `withFirst` | A list with one more value at the front. Always O(1): one new node, and all others are shared. |
| `withoutFirst` | The list behind the first value. Always O(1), and nothing is made. |
| `with` | A list with another value at a place. Best O(1), average and worst O(n). |
| `withInserted` | A list with one more value at a place, and all from there on come behind it. Best O(1), average and worst O(n). |
| `without` | A list without the value at a place. Best O(1), average and worst O(n). |

The demo measures it, and prints:

```text
1,000 lines, and each is changed once: best 1, average 500.5, worst 1,000 nodes made
withFirst and withoutFirst: always O(1)
get, with, withInserted and without: best O(1) at the front, average and worst O(n)
space: O(n) for the first list, and for each change only the nodes that it makes
and O(n) of call stack while a node at the end is changed
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `get`

```java
/** O(1) at the front, O(n) at the end. */
public V get(int place) {
    check(place, size - 1);
    return valueAt(head, place);
}
```

From [GenericRecursivePersistentList.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/GenericRecursivePersistentList.java).

### `withFirst`

```java
/** A list with one more value at the front. Always O(1): one new node, and all others are shared. */
public GenericRecursivePersistentList<V> withFirst(V value) {
    steps.copy();
    return new GenericRecursivePersistentList<>(new Node<V>(value, head), size + 1, steps);
}
```

From [GenericRecursivePersistentList.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/GenericRecursivePersistentList.java).

### `withoutFirst`

```java
/** The list behind the first value. Always O(1), and nothing is made. */
public GenericRecursivePersistentList<V> withoutFirst() {
    if (size == 0) {
        throw new IllegalStateException("underflow: the list is empty");
    }
    return new GenericRecursivePersistentList<>(head.next(), size - 1, steps);
}
```

From [GenericRecursivePersistentList.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/GenericRecursivePersistentList.java).

### `with`

```java
/** A list with another value at a place. Best O(1), average and worst O(n). */
public GenericRecursivePersistentList<V> with(int place, V value) {
    check(place, size - 1);
    return new GenericRecursivePersistentList<>(with(head, place, value), size, steps);
}
```

From [GenericRecursivePersistentList.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/GenericRecursivePersistentList.java).

### `withInserted`

```java
/** A list with one more value at a place, and all from there on come behind it. Best O(1), average and worst O(n). */
public GenericRecursivePersistentList<V> withInserted(int place, V value) {
    check(place, size);
    return new GenericRecursivePersistentList<>(withInserted(head, place, value), size + 1, steps);
}
```

From [GenericRecursivePersistentList.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/GenericRecursivePersistentList.java).

### `without`

```java
/** A list without the value at a place. Best O(1), average and worst O(n). */
public GenericRecursivePersistentList<V> without(int place) {
    check(place, size - 1);
    return new GenericRecursivePersistentList<>(without(head, place), size - 1, steps);
}
```

From [GenericRecursivePersistentList.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/GenericRecursivePersistentList.java).

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursivePersistentList.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/GenericRecursivePersistentList.java) | A list that never changes. |
| [GenericRecursivePersistentListDemo.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/GenericRecursivePersistentListDemo.java) | Follows somebody who writes a letter, and wants to be able to go back to every earlier state of it. |
| [Line.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/Line.java) | A line and who has written it: a type of our own. |
| [Lines.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/Node.java) | A node of a list. |
| [StepCounter.java](src/main/java/com/jk/explore/persistentlistgenericrecursive/StepCounter.java) | Counts what a change costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/persistentlistgenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursivePersistentListTest.java](src/test/java/com/jk/explore/persistentlistgenericrecursive/GenericRecursivePersistentListTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-persistent-list-v1](../04-persistent-list-v1) | with loops, for one type of element |
| [04-persistent-list-v2](../04-persistent-list-v2) | recursively, for one type of element |
| [04-persistent-list-v3](../04-persistent-list-v3) | with loops, for any type of element |
| **04-persistent-list-v4** | recursively, for any type of element (this project) |

---

Specialised. Before this: [Sparse Table](../../specialised/03-sparse-table-v1) · [All projects](../../index.md)

# Consistent Hash Ring in Java

**Books are shared among library branches on a circle, so when a branch opens, only its own share of books moves.**

![Consistent Hash Ring](docs/images/structure.svg)

A consistent hash ring: shares keys out among nodes so that adding or removing a node moves few keys.

A hash gives every key a position on a circle, from 0 to 2^32 - 1. Each node has many points on the same circle. A key belongs to the first point at or after its position, going round from the end to the beginning. A new node only takes the keys just before its own points, and all the others stay where they were. The points are kept in a sorted array, so binary search finds the owner.

The binary search is written recursively: each call throws away half of the points.

## The example

Sharing out the library's books when a new branch opens. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| One branch more, and every book moves | 1,000 books among 3 branches: the title's hash, divided by 3, and the remainder names the branch |
| Branches and books on one circle | West is at 105 degrees |
| Fair shares | with 1 point each: North 136, East 350, West 514 books, because the gaps are not equal |
| The fourth branch opens | North 293, East 225, West 241, South 241 |
| A branch closes | North 391, West 314, South 295 |
| Any node, any key | GenericRecursiveHashRing&lt;Integer, Integer>, from a customer's number to a machine: customer 5001 is on machine 2 |
| Good days and bad days | finding a book's branch among 300 points: best 8, average 8.3, worst 9 comparisons |

- **[The story, step by step](docs/consistent-hash-ring-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add` | Puts a node's points in their sorted places. For p points on the ring each costs O(log p) to find and O(p) to shift. |
| `remove` | Takes a node's points off the ring, in one pass. O(p). |
| `nodeFor` | The node a key belongs to: the owner of the first point at or after it. O(log p) in every case. |

The demo measures it, and prints:

```text
finding a book's branch among 300 points: best 8, average 8.3, worst 9 comparisons
that is O(log p) for p points, in the best, average and worst case alike
space: O(p); more points mean fairer shares and a bigger array
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `add`

```java
/** Puts a node's points in their sorted places. For p points on the ring each costs O(log p) to find and O(p) to shift. */
public void add(T node) {
    int start = (int) position(node.hashCode());   // scrambled first, so alike names do not share points
    for (int i = 0; i < pointsPerNode; i++) {
        long position = position(start + i);
        int at = firstFrom(position, 0, size);
        if (size == points.length) {
            Point<T>[] bigger = newPoints(2 * size);
            for (int j = 0; j < size; j++) {
                bigger[j] = points[j];
            }
            points = bigger;
        }
        for (int j = size; j > at; j--) {
            points[j] = points[j - 1];
        }
        points[at] = new Point<>(position, node);
        size++;
    }
}
```

From [GenericRecursiveHashRing.java](src/main/java/com/jk/explore/consistenthashringgenericrecursive/GenericRecursiveHashRing.java).

### `remove`

```java
/** Takes a node's points off the ring, in one pass. O(p). @return false when it had none */
public boolean remove(T node) {
    int kept = 0;
    for (int i = 0; i < size; i++) {
        if (!points[i].node().equals(node)) {
            points[kept] = points[i];
            kept++;
        }
    }
    boolean removed = kept < size;
    for (int i = kept; i < size; i++) {
        points[i] = null;
    }
    size = kept;
    return removed;
}
```

From [GenericRecursiveHashRing.java](src/main/java/com/jk/explore/consistenthashringgenericrecursive/GenericRecursiveHashRing.java).

### `nodeFor`

```java
/**
 * The node a key belongs to: the owner of the first point at or after it. O(log p) in every case.
 *
 * @throws IllegalStateException when the ring has no nodes
 */
public T nodeFor(K key) {
    if (size == 0) {
        throw new IllegalStateException("the ring has no nodes");
    }
    int at = firstFrom(position(key.hashCode()), 0, size);
    return points[at == size ? 0 : at].node();      // past the last point, the ring starts again
}
```

From [GenericRecursiveHashRing.java](src/main/java/com/jk/explore/consistenthashringgenericrecursive/GenericRecursiveHashRing.java).

### The functions they use

```java
/** Where on the ring a hash lands, from 0 to 2^32 - 1. The mixing sends similar hashes far apart. */
static long position(int hash) {
    int h = hash;
    h ^= h >>> 16;
    h *= 0x85ebca6b;
    h ^= h >>> 13;
    h *= 0xc2b2ae35;
    h ^= h >>> 16;
    return h & 0xffffffffL;                 // read the 32 bits as a number that is never negative
}
```

```java
/** Binary search between low and high: the index of the first point at or after a position, or size. */
private int firstFrom(long position, int low, int high) {
    steps.enter();
    int at = low;                           // base case: nothing left between low and high
    if (low < high) {
        int mid = low + (high - low) / 2;
        steps.compare();
        at = points[mid].position() < position
                ? firstFrom(position, mid + 1, high)
                : firstFrom(position, low, mid);
    }
    steps.exit();
    return at;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Branch.java](src/main/java/com/jk/explore/consistenthashringgenericrecursive/Branch.java) | A library branch: a node type of our own. |
| [Costs.java](src/main/java/com/jk/explore/consistenthashringgenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveHashRing.java](src/main/java/com/jk/explore/consistenthashringgenericrecursive/GenericRecursiveHashRing.java) | A consistent hash ring: shares keys out among nodes so that adding or removing a node moves few keys. |
| [GenericRecursiveHashRingDemo.java](src/main/java/com/jk/explore/consistenthashringgenericrecursive/GenericRecursiveHashRingDemo.java) | Follows a library that shares its books among its branches, on the day a new branch opens. |
| [Lines.java](src/main/java/com/jk/explore/consistenthashringgenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Point.java](src/main/java/com/jk/explore/consistenthashringgenericrecursive/Point.java) | A place on the ring that belongs to a node: every key between the point before and this one is the node's. |
| [StepCounter.java](src/main/java/com/jk/explore/consistenthashringgenericrecursive/StepCounter.java) | Counts what a ring operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/consistenthashringgenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveHashRingTest.java](src/test/java/com/jk/explore/consistenthashringgenericrecursive/GenericRecursiveHashRingTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [06-consistent-hash-ring-v1](../06-consistent-hash-ring-v1) | with loops, for one type of element |
| [06-consistent-hash-ring-v2](../06-consistent-hash-ring-v2) | recursively, for one type of element |
| [06-consistent-hash-ring-v3](../06-consistent-hash-ring-v3) | with loops, for any type of element |
| **06-consistent-hash-ring-v4** | recursively, for any type of element (this project) |

---

Hashing. Before this: [LRU Cache](../../hashing/05-lru-cache-v1) · Next: [Binary Tree](../../trees/01-binary-tree-v1) · [All projects](../../index.md)

# Pairing Heap in Java

**A help desk: a new request takes one comparison, and the tidying up waits until one is answered.**

![Pairing Heap](docs/images/structure.svg)

A pairing heap: a heap of nodes with pointers that puts work off until it has to be done.

A node may have any number of nodes below it, and none of them is smaller. To merge two heaps, their two top nodes are compared, and the larger one is hung below the smaller one. That is all, and an insertion is the same.

The tidying up is left to the removal. When the top is taken, a row of nodes is left. First they are joined in pairs, and then the pairs are joined to one heap, from the last to the first. That is written recursively, one call for each pair.

## The example

A fast, simple mergeable waiting list. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A help desk on a busy day | each request has some minutes left until it must be answered, and the one with the fewest is next |
| A new request is one comparison | requests with 5 and 8 minutes, as top(those below): 5(8) |
| Two desks become one | the other desk: 4(10) |
| The first one leaves a row | 3 is answered, and 4, 7, 6, 9 and 5 are left in a row |
| Answered one after another | 4, 5, 6, 7, 8, 9, 10 |
| Any element with an order | GenericRecursivePairingHeap&lt;Request>: Ben 5, then Cat 10, then Ann 20 |
| Good days and bad days | call stack: one call for each pair, so 339 deep for the first of 1,000 |

- **[The story, step by step](docs/pairing-heap-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Insertion: a heap with only the new element is merged with this one. O(1). |
| `merge` | Takes every element of another heap, which is empty afterwards. O(1). |
| `first` | The smallest element, which stays in the heap. O(1). |
| `removeFirst` | Takes the smallest element out, and joins the row of nodes that is left. Average O(log n) over many operations, worst O(n) for a single one. |

The demo measures it, and prints:

```text
all 1,000 answers: best 0, average 11.0, worst 678 comparisons
first, insert and merge: O(1), always
removeFirst: average O(log n) over many answers, worst O(n) for a single one
space: O(n), two pointers for each request
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```java
/** Insertion: a heap with only the new element is merged with this one. O(1). */
public void insert(E value) {
    root = join(root, new Node<>(value));
    size++;
}
```

From [GenericRecursivePairingHeap.java](src/main/java/com/jk/explore/pairingheapgenericrecursive/GenericRecursivePairingHeap.java).

### `merge`

```java
/** Takes every element of another heap, which is empty afterwards. O(1). */
public void merge(GenericRecursivePairingHeap<E> other) {
    if (other != this) {
        root = join(root, other.root);
        size += other.size;
        other.root = null;
        other.size = 0;
    }
}
```

From [GenericRecursivePairingHeap.java](src/main/java/com/jk/explore/pairingheapgenericrecursive/GenericRecursivePairingHeap.java).

### `first`

```java
/**
 * The smallest element, which stays in the heap. O(1).
 *
 * @throws IllegalStateException "underflow" when the heap is empty
 */
public E first() {
    if (root == null) {
        throw new IllegalStateException("underflow: the heap is empty");
    }
    return root.value;
}
```

From [GenericRecursivePairingHeap.java](src/main/java/com/jk/explore/pairingheapgenericrecursive/GenericRecursivePairingHeap.java).

### `removeFirst`

```java
/**
 * Takes the smallest element out, and joins the row of nodes that is left. Average O(log n) over many
 * operations, worst O(n) for a single one.
 *
 * @throws IllegalStateException "underflow" when the heap is empty
 */
public E removeFirst() {
    E first = first();
    root = joinAll(root.below);
    size--;
    return first;
}
```

From [GenericRecursivePairingHeap.java](src/main/java/com/jk/explore/pairingheapgenericrecursive/GenericRecursivePairingHeap.java).

### The functions they use

```java
/** Hangs the larger one of two top nodes below the smaller one. Either may be null. */
private Node<E> join(Node<E> a, Node<E> b) {
    if (a == null || b == null) {
        return a == null ? b : a;
    }
    Node<E> top = smaller(b.value, a.value) ? b : a;
    Node<E> under = top == a ? b : a;
    under.next = top.below;
    top.below = under;
    return top;
}
```

```java
/** Joins the first two of a row, and then joins that pair with all that comes from the rest. */
private Node<E> joinAll(Node<E> first) {
    if (first == null || first.next == null) {
        return first;                       // base case: nothing left to join
    }
    steps.enter();
    Node<E> second = first.next;
    Node<E> rest = second.next;
    first.next = null;
    second.next = null;
    Node<E> pair = join(first, second);
    Node<E> top = join(pair, joinAll(rest));
    steps.exit();
    return top;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/pairingheapgenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursivePairingHeap.java](src/main/java/com/jk/explore/pairingheapgenericrecursive/GenericRecursivePairingHeap.java) | A pairing heap: a heap of nodes with pointers that puts work off until it has to be done. |
| [GenericRecursivePairingHeapDemo.java](src/main/java/com/jk/explore/pairingheapgenericrecursive/GenericRecursivePairingHeapDemo.java) | Follows a help desk that must always know which request is the next to be answered. |
| [Lines.java](src/main/java/com/jk/explore/pairingheapgenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/pairingheapgenericrecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/pairingheapgenericrecursive/Node.java) | A node of the heap. |
| [Request.java](src/main/java/com/jk/explore/pairingheapgenericrecursive/Request.java) | A request and the minutes until it must be answered: a type of our own, ordered by the minutes. |
| [StepCounter.java](src/main/java/com/jk/explore/pairingheapgenericrecursive/StepCounter.java) | Counts what a pairing heap operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/pairingheapgenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursivePairingHeapTest.java](src/test/java/com/jk/explore/pairingheapgenericrecursive/GenericRecursivePairingHeapTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [05-pairing-heap-v1](../05-pairing-heap-v1) | with loops, for one type of element |
| [05-pairing-heap-v2](../05-pairing-heap-v2) | recursively, for one type of element |
| [05-pairing-heap-v3](../05-pairing-heap-v3) | with loops, for any type of element |
| **05-pairing-heap-v4** | recursively, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Leftist Heap](../../heaps/04-leftist-heap-v1) · Next: [Binomial Heap](../../heaps/06-binomial-heap-v1) · [All projects](../../index.md)

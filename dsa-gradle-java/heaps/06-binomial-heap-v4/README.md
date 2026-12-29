# Binomial Heap in Java

**Two chess clubs merge their tournaments, just as two numbers are added.**

![Binomial Heap](docs/images/structure.svg)

A binomial heap: a row of trees with 1, 2, 4, 8, ... nodes, and never two of the same size.

In each tree nothing is smaller than what is above it. Two trees of the same size become one of twice the size by a single comparison. So the row looks like the number of elements written with ones and twos: 7 is 4 + 2 + 1.

To merge two heaps is to add two such numbers. Where both have a tree of the same size, the two are joined and carried to the next size. With n elements there are at most log2(n) + 1 trees, so that is quick. The adding is written recursively, one call for each size.

## The example

Merging tournaments of players in logarithmic time. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Two winners play | a chess club wants to know its best player, and each one has a place in the ranking, where 1 is the best |
| Every number is a sum of these | the North club has 7 players, and 7 is 1 + 2 + 4: 5 \| 1(8) \| 2(4(9) 6) |
| Merging is adding | 1 and 1 make a 2; now there are three of size 2, so two of them make a 4; and 4 and 4 make an 8 |
| The best player leaves | the winners are compared, and 1 is the best and leaves |
| From the best to the last | 2, 3, 4, 5, 6, 7, 8, 9, 10 |
| Any element with an order | GenericRecursiveBinomialHeap&lt;Player>: Ben 10, then Cat 20, then Ann 30 |
| Good days and bad days | 1,000 players join, one after another: best 0, average 1.0, worst 9 comparisons |

- **[The story, step by step](docs/binomial-heap-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Insertion: a heap with only the new element is merged with this one. Best and average O(1), worst O(log n). |
| `merge` | Takes every element of another heap, which is empty afterwards. O(log n). |
| `first` | The smallest element, which stays in the heap. O(log n). |
| `removeFirst` | Takes the smallest element out. The trees below it are a heap too, and are merged with the others. O(log n). |

The demo measures it, and prints:

```text
1,000 players join, one after another: best 0, average 1.0, worst 9 comparisons
the best one leaves, 2,000 times: best 0, average 11.8, worst 18 comparisons
insert: O(1) on average, O(log n) at worst; first, merge and removeFirst: O(log n)
space: O(n), two pointers and one number for each player
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```java
/** Insertion: a heap with only the new element is merged with this one. Best and average O(1), worst O(log n). */
public void insert(E value) {
    root = join(root, new Node<>(value));
    size++;
}
```

From [GenericRecursiveBinomialHeap.java](src/main/java/com/jk/explore/binomialheapgenericrecursive/GenericRecursiveBinomialHeap.java).

### `merge`

```java
/** Takes every element of another heap, which is empty afterwards. O(log n). */
public void merge(GenericRecursiveBinomialHeap<E> other) {
    if (other != this) {
        root = join(root, other.root);
        size += other.size;
        other.root = null;
        other.size = 0;
    }
}
```

From [GenericRecursiveBinomialHeap.java](src/main/java/com/jk/explore/binomialheapgenericrecursive/GenericRecursiveBinomialHeap.java).

### `first`

```java
/**
 * The smallest element, which stays in the heap. O(log n).
 *
 * @throws IllegalStateException "underflow" when the heap is empty
 */
public E first() {
    return smallestTop().value;
}
```

From [GenericRecursiveBinomialHeap.java](src/main/java/com/jk/explore/binomialheapgenericrecursive/GenericRecursiveBinomialHeap.java).

### `removeFirst`

```java
/**
 * Takes the smallest element out. The trees below it are a heap too, and are merged with the others. O(log n).
 *
 * @throws IllegalStateException "underflow" when the heap is empty
 */
public E removeFirst() {
    Node<E> gone = smallestTop();
    if (gone == root) {
        root = gone.next;
    } else {
        Node<E> before = root;
        while (before.next != gone) {
            before = before.next;
        }
        before.next = gone.next;
    }
    Node<E> trees = null;                        // the ones below it, turned round: the smallest tree first
    for (Node<E> tree = gone.below; tree != null; ) {
        Node<E> next = tree.next;
        tree.next = trees;
        trees = tree;
        tree = next;
    }
    root = join(root, trees);
    size--;
    return gone.value;
}
```

From [GenericRecursiveBinomialHeap.java](src/main/java/com/jk/explore/binomialheapgenericrecursive/GenericRecursiveBinomialHeap.java).

### The functions they use

```java
/** The top of the tree with the smallest element. There are at most log2(n) + 1 trees to look at. */
private Node<E> smallestTop() {
    if (root == null) {
        throw new IllegalStateException("underflow: the heap is empty");
    }
    Node<E> smallest = root;
    for (Node<E> top = root.next; top != null; top = top.next) {
        if (smaller(top.value, smallest.value)) {
            smallest = top;
        }
    }
    return smallest;
}
```

```java
/** Makes one tree of two that have the same size: the larger top goes below the smaller one. */
private Node<E> link(Node<E> a, Node<E> b) {
    Node<E> top = smaller(b.value, a.value) ? b : a;
    Node<E> under = top == a ? b : a;
    under.next = top.below;
    top.below = under;
    top.size *= 2;
    return top;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/binomialheapgenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveBinomialHeap.java](src/main/java/com/jk/explore/binomialheapgenericrecursive/GenericRecursiveBinomialHeap.java) | A binomial heap: a row of trees with 1, 2, 4, 8, ... nodes, and never two of the same size. |
| [GenericRecursiveBinomialHeapDemo.java](src/main/java/com/jk/explore/binomialheapgenericrecursive/GenericRecursiveBinomialHeapDemo.java) | Follows two chess clubs that keep their players in tournaments of 1, 2, 4 and 8. |
| [Lines.java](src/main/java/com/jk/explore/binomialheapgenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/binomialheapgenericrecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/binomialheapgenericrecursive/Node.java) | A node of the heap. |
| [Player.java](src/main/java/com/jk/explore/binomialheapgenericrecursive/Player.java) | A player and the place in the ranking: a type of our own, ordered by the place, where 1 is the best. |
| [StepCounter.java](src/main/java/com/jk/explore/binomialheapgenericrecursive/StepCounter.java) | Counts what a binomial heap operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/binomialheapgenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveBinomialHeapTest.java](src/test/java/com/jk/explore/binomialheapgenericrecursive/GenericRecursiveBinomialHeapTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [06-binomial-heap-v1](../06-binomial-heap-v1) | with loops, for one type of element |
| [06-binomial-heap-v2](../06-binomial-heap-v2) | recursively, for one type of element |
| [06-binomial-heap-v3](../06-binomial-heap-v3) | with loops, for any type of element |
| **06-binomial-heap-v4** | recursively, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Pairing Heap](../../heaps/05-pairing-heap-v1) · Next: [Fibonacci Heap](../../heaps/07-fibonacci-heap-v1) · [All projects](../../index.md)

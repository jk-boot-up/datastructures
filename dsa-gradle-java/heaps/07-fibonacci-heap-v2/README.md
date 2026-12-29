# Fibonacci Heap in Java

**A satnav keeps finding better times, so a value must become smaller at almost no cost.**

![Fibonacci Heap](docs/images/structure.svg)

A Fibonacci heap: a ring of trees, made for elements that often become smaller.

In each tree nothing is smaller than what is above it, and the heap remembers the smallest of the tops. A new element is a tree of its own. When an element becomes smaller than the one above it, it is taken off, with everything below it, and is a tree of its own as well. A node that loses a second one is taken off too, so the trees do not become thin.

The tidying up is left to the removal: trees whose tops have the same number of nodes right below them are joined, until all these numbers are different.

## The example

A sat-nav improving its best-known times as roads are checked. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A satnav looks for the quickest way | Home in 0: Ash takes 4 |
| A new time is a tree of its own | nine times come in, and each stands alone in a ring: 3 \| 12 \| 7 \| 15 \| 9 \| 20 \| 11 \| 18 \| 14 |
| Tidied up when the first one leaves | 3 leaves, and trees with equally many right below the top are joined, 7 times |
| A time becomes smaller | the 20 becomes a 6, which is less than the 11 above it, so it is taken off: 1 cut |
| Nobody loses two | the 14 becomes a 5 and is taken off, and the 18 below it comes along |
| Any element with an order | GenericFibonacciHeap&lt;Way>: the best is 45 min, 60 km |
| Good days and bad days | 1,000 times come in, with nothing to do; the first removal after that joins 994 trees |

- **[The story, step by step](docs/fibonacci-heap-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `first` | The node with the smallest element, which stays in the heap. O(1). |
| `insert` | Insertion: one more tree in the ring. O(1). |
| `merge` | Takes every tree of another heap, which is empty afterwards: two rings become one. O(1). |
| `decrease` | Makes an element of this heap smaller. O(1) on average over many operations. |
| `removeFirst` | Takes the smallest element out, and tidies up. Average O(log n) over many operations, worst O(n) for one. |

The demo measures it, and prints:

```text
each of the 1,000 becomes smaller: best 0, average 0.6, worst 4 cuts
all 1,000 are taken out: best 0, average 7.0, worst 564 trees joined
first, insert and merge: O(1); decrease: O(1) on average over many
removeFirst: average O(log n) over many, worst O(n) for a single one
space: O(n), but four pointers, a number and a mark for each element, so simpler heaps are often quicker
```

## The operations in code

### `first`

```java
/**
 * The node with the smallest element, which stays in the heap. O(1).
 *
 * @throws IllegalStateException "underflow" when the heap is empty
 */
public Node<E> first() {
    if (first == null) {
        throw new IllegalStateException("underflow: the heap is empty");
    }
    return first;
}
```

From [GenericFibonacciHeap.java](src/main/java/com/jk/explore/fibonacciheapgeneric/GenericFibonacciHeap.java).

### `insert`

```java
/** Insertion: one more tree in the ring. O(1). @return the node, which is needed to make its value smaller */
public Node<E> insert(E value) {
    Node<E> node = new Node<>(value);
    addTree(node);
    size++;
    return node;
}
```

From [GenericFibonacciHeap.java](src/main/java/com/jk/explore/fibonacciheapgeneric/GenericFibonacciHeap.java).

### `merge`

```java
/** Takes every tree of another heap, which is empty afterwards: two rings become one. O(1). */
public void merge(GenericFibonacciHeap<E> other) {
    if (other == this || other.first == null) {
        return;
    }
    if (first == null) {
        first = other.first;
    } else {
        Node<E> end = first.left;
        Node<E> otherEnd = other.first.left;
        end.right = other.first;
        other.first.left = end;
        otherEnd.right = first;
        first.left = otherEnd;
        if (smaller(other.first.value, first.value)) {
            first = other.first;
        }
    }
    size += other.size;
    other.first = null;
    other.size = 0;
}
```

From [GenericFibonacciHeap.java](src/main/java/com/jk/explore/fibonacciheapgeneric/GenericFibonacciHeap.java).

### `decrease`

```java
/**
 * Makes an element of this heap smaller. O(1) on average over many operations.
 *
 * @throws IllegalArgumentException when the new value is larger than the old one
 */
public void decrease(Node<E> node, E value) {
    if (smaller(node.value, value)) {
        throw new IllegalArgumentException(value + " is larger than " + node.value);
    }
    node.value = value;
    Node<E> above = node.above;
    if (above != null && smaller(value, above.value)) {
        takeOff(node);
        while (above.above != null && above.lostOne) {      // it loses its second one, so it goes too
            Node<E> next = above.above;
            takeOff(above);
            above = next;
        }
        above.lostOne = above.above != null;
    }
    if (smaller(value, first.value)) {
        first = node;
    }
}
```

From [GenericFibonacciHeap.java](src/main/java/com/jk/explore/fibonacciheapgeneric/GenericFibonacciHeap.java).

### `removeFirst`

```java
/**
 * Takes the smallest element out, and tidies up. Average O(log n) over many operations, worst O(n) for one.
 *
 * @throws IllegalStateException "underflow" when the heap is empty
 */
public E removeFirst() {
    Node<E> gone = first();
    while (gone.below != null) {            // the ones below it become trees of their own
        Node<E> child = gone.below;
        leaveRing(child);
        child.above = null;
        child.lostOne = false;
        joinRing(gone, child);
    }
    Node<E> rest = gone.right == gone ? null : gone.right;
    leaveRing(gone);
    first = null;
    tidyUp(rest);
    size--;
    return gone.value;
}
```

From [GenericFibonacciHeap.java](src/main/java/com/jk/explore/fibonacciheapgeneric/GenericFibonacciHeap.java).

### The functions they use

```java
/** Joins trees whose tops have the same number of children, until there are no two alike. */
@SuppressWarnings("unchecked")
private void tidyUp(Node<E> ring) {
    Node<E>[] trees = (Node<E>[]) new Node<?>[MOST_CHILDREN];       // the tree whose top has 0, 1, 2, ... children
    while (ring != null) {
        Node<E> top = ring;
        ring = top.right == top ? null : top.right;
        leaveRing(top);
        while (trees[top.children] != null) {
            Node<E> other = trees[top.children];
            trees[top.children] = null;
            top = link(other, top);
        }
        trees[top.children] = top;
    }
    for (Node<E> tree : trees) {
        if (tree != null) {
            addTree(tree);
        }
    }
}
```

```java
/** Hangs the larger one of two tops below the smaller one. */
private Node<E> link(Node<E> a, Node<E> b) {
    steps.link();
    Node<E> top = smaller(b.value, a.value) ? b : a;
    Node<E> under = top == a ? b : a;
    under.above = top;
    if (top.below == null) {
        top.below = under;
    } else {
        joinRing(top.below, under);
    }
    top.children++;
    return top;
}
```

```java
/** Puts a single node to the left of another one, which is the end of the ring that begins there. */
private static <T extends Comparable<T>> void joinRing(Node<T> place, Node<T> node) {
    node.left = place.left;
    node.right = place;
    place.left.right = node;
    place.left = node;
}
```

```java
/** Takes a node out of its ring. The node above it must not point at it any more. */
private static <T extends Comparable<T>> void leaveRing(Node<T> node) {
    if (node.above != null) {
        node.above.children--;
        if (node.above.below == node) {
            node.above.below = node.right == node ? null : node.right;
        }
    }
    node.left.right = node.right;
    node.right.left = node.left;
    node.left = node;
    node.right = node;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/fibonacciheapgeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericFibonacciHeap.java](src/main/java/com/jk/explore/fibonacciheapgeneric/GenericFibonacciHeap.java) | A Fibonacci heap: a ring of trees, made for elements that often become smaller. |
| [GenericFibonacciHeapDemo.java](src/main/java/com/jk/explore/fibonacciheapgeneric/GenericFibonacciHeapDemo.java) | Follows a satnav that knows a time for each town, and finds better times as it checks the roads. |
| [Lines.java](src/main/java/com/jk/explore/fibonacciheapgeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/fibonacciheapgeneric/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/fibonacciheapgeneric/Node.java) | A node of the heap. |
| [StepCounter.java](src/main/java/com/jk/explore/fibonacciheapgeneric/StepCounter.java) | Counts what a Fibonacci heap operation costs, so the demo prints real numbers instead of claims. |
| [Way.java](src/main/java/com/jk/explore/fibonacciheapgeneric/Way.java) | The best way found so far: a type of our own, ordered by the minutes, and then by the kilometres. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/fibonacciheapgeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericFibonacciHeapTest.java](src/test/java/com/jk/explore/fibonacciheapgeneric/GenericFibonacciHeapTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [07-fibonacci-heap-v1](../07-fibonacci-heap-v1) | with loops, for one type of element |
| **07-fibonacci-heap-v2** | with loops, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Binomial Heap](../../heaps/06-binomial-heap-v1) · Next: [Adjacency Matrix](../../graphs/01-adjacency-matrix-v1) · [All projects](../../index.md)

# Leftist Heap in Java

**Two hospitals merge their waiting lists: only two short sides are walked, and the rest is not touched.**

![Leftist Heap](docs/images/structure.svg)

A leftist heap: a heap of nodes with pointers, made for merging.

No element is smaller than the one above it, so the smallest is at the top. There is one more rule. For each node, count the steps to the nearest empty place below it. On the left this is never fewer than on the right. So the way that always goes right is short: with n elements it has at most log2(n + 1) nodes.

Two heaps are merged along these two short ways, and nothing else is touched. Everything else is a merge: a new element is a heap of one, and when the first is taken, the two parts below it are merged. Merging is written recursively, one call for each step along those ways.

## The example

Merging two hospitals' waiting lists. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| One of two hospitals closes | two hospitals call in the most urgent patient first, 1 before 9, and tonight one of them closes |
| A heap with pointers | North, as (left urgency right): (7 4 (9 5 -)) |
| One side is always short | the rule: an empty place is never nearer on the left than on the right |
| The two lists are merged | only the two right sides are walked, and the more urgent one goes above: 3 comparisons |
| Everything is a merge | a new patient with a 2 is a heap of one, and is merged: 1 comparison, ((((9 5 6) 4 7) 3 8) 2 -) |
| Any element with an order | GenericRecursiveLeftistHeap&lt;Patient>, merged from two: Cat 2, then Ben 4, then Ann 6 |
| Good days and bad days | 1,000 patients in a mixed order, each put in: best 0, average 5.1, worst 8 comparisons |

- **[The story, step by step](docs/leftist-heap-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Insertion: a heap with only the new element is merged with this one. Best O(1), worst O(log n). |
| `merge` | Takes every element of another heap, which is empty afterwards. O(log n). |
| `first` | The smallest element, which stays in the heap. O(1). |
| `removeFirst` | Takes the smallest element out: the two parts below it are merged. O(log n). |

The demo measures it, and prints:

```text
1,000 patients in a mixed order, each put in: best 0, average 5.1, worst 8 comparisons
the 2,000 called in, one after another: best 0, average 10.1, worst 14 comparisons
first: O(1); merge, insert and removeFirst: O(log n) at worst, whatever the order of arrival
space: O(n), two pointers and one number for each patient, where a heap in an array needs neither
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```java
/** Insertion: a heap with only the new element is merged with this one. Best O(1), worst O(log n). */
public void insert(E value) {
    root = join(root, new Node<>(value));
    size++;
}
```

From [GenericRecursiveLeftistHeap.java](src/main/java/com/jk/explore/leftistheapgenericrecursive/GenericRecursiveLeftistHeap.java).

### `merge`

```java
/** Takes every element of another heap, which is empty afterwards. O(log n). */
public void merge(GenericRecursiveLeftistHeap<E> other) {
    if (other != this) {
        root = join(root, other.root);
        size += other.size;
        other.root = null;
        other.size = 0;
    }
}
```

From [GenericRecursiveLeftistHeap.java](src/main/java/com/jk/explore/leftistheapgenericrecursive/GenericRecursiveLeftistHeap.java).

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

From [GenericRecursiveLeftistHeap.java](src/main/java/com/jk/explore/leftistheapgenericrecursive/GenericRecursiveLeftistHeap.java).

### `removeFirst`

```java
/**
 * Takes the smallest element out: the two parts below it are merged. O(log n).
 *
 * @throws IllegalStateException "underflow" when the heap is empty
 */
public E removeFirst() {
    E first = first();
    root = join(root.left, root.right);
    size--;
    return first;
}
```

From [GenericRecursiveLeftistHeap.java](src/main/java/com/jk/explore/leftistheapgenericrecursive/GenericRecursiveLeftistHeap.java).

### The functions they use

```java
/** Puts the longer way on the left, and counts the way on the right again. */
private static <T extends Comparable<T>> void settle(Node<T> node) {
    if (node.left == null || node.right != null && node.left.way < node.right.way) {
        Node<T> side = node.left;
        node.left = node.right;
        node.right = side;
    }
    node.way = node.right == null ? 1 : node.right.way + 1;
}
```

```java
/** Merges two parts, either of which may be empty. @return the top node */
private Node<E> join(Node<E> a, Node<E> b) {
    steps.enter();
    Node<E> top = a == null ? b : a;             // base case: one of the two is empty
    if (a != null && b != null) {
        top = smaller(b.value, a.value) ? b : a;
        top.right = join(top.right, top == a ? b : a);
        settle(top);
    }
    steps.exit();
    return top;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/leftistheapgenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveLeftistHeap.java](src/main/java/com/jk/explore/leftistheapgenericrecursive/GenericRecursiveLeftistHeap.java) | A leftist heap: a heap of nodes with pointers, made for merging. |
| [GenericRecursiveLeftistHeapDemo.java](src/main/java/com/jk/explore/leftistheapgenericrecursive/GenericRecursiveLeftistHeapDemo.java) | Follows two hospitals whose waiting lists become one. |
| [Lines.java](src/main/java/com/jk/explore/leftistheapgenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/leftistheapgenericrecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/leftistheapgenericrecursive/Node.java) | A node of the heap. |
| [Patient.java](src/main/java/com/jk/explore/leftistheapgenericrecursive/Patient.java) | A patient and how urgent the case is: a type of our own, ordered by the urgency, where 1 is the most urgent. |
| [StepCounter.java](src/main/java/com/jk/explore/leftistheapgenericrecursive/StepCounter.java) | Counts what a leftist heap operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/leftistheapgenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveLeftistHeapTest.java](src/test/java/com/jk/explore/leftistheapgenericrecursive/GenericRecursiveLeftistHeapTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-leftist-heap-v1](../04-leftist-heap-v1) | with loops, for one type of element |
| [04-leftist-heap-v2](../04-leftist-heap-v2) | recursively, for one type of element |
| [04-leftist-heap-v3](../04-leftist-heap-v3) | with loops, for any type of element |
| **04-leftist-heap-v4** | recursively, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Indexed Priority Queue](../../heaps/03-indexed-priority-queue-v1) · Next: [Pairing Heap](../../heaps/05-pairing-heap-v1) · [All projects](../../index.md)

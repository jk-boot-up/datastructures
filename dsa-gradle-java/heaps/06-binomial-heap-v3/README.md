# Binomial Heap in Java

**Two chess clubs merge their tournaments, just as two numbers are added.**

![Binomial Heap](docs/images/structure.svg)

A binomial heap: a row of trees with 1, 2, 4, 8, ... nodes, and never two of the same size.

In each tree nothing is smaller than what is above it. Two trees of the same size become one of twice the size by a single comparison. So the row looks like the number of elements written with ones and twos: 7 is 4 + 2 + 1.

To merge two heaps is to add two such numbers. Where both have a tree of the same size, the two are joined and carried to the next size. With n elements there are at most log2(n) + 1 trees, so that is quick. The adding is written as a loop over the sizes.

## The example

Merging tournaments of players in logarithmic time. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Two winners play | a chess club wants to know its best player, and each one has a place in the ranking, where 1 is the best |
| Every number is a sum of these | the North club has 7 players, and 7 is 1 + 2 + 4: 5 \| 1(8) \| 2(4(9) 6) |
| Merging is adding | 1 and 1 make a 2; now there are three of size 2, so two of them make a 4; and 4 and 4 make an 8 |
| The best player leaves | the winners are compared, and 1 is the best and leaves |
| From the best to the last | 2, 3, 4, 5, 6, 7, 8, 9, 10 |
| Any element with an order | GenericBinomialHeap&lt;Player>: Ben 10, then Cat 20, then Ann 30 |
| Good days and bad days | 1,000 players join, one after another: best 0, average 1.0, worst 9 comparisons |

- **[The story, step by step](docs/binomial-heap-v3-explained.md)**, with a picture for each step and what the demo prints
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

## The operations in code

### `insert`

```java
/** Insertion: a heap with only the new element is merged with this one. Best and average O(1), worst O(log n). */
public void insert(E value) {
    root = join(root, new Node<>(value));
    size++;
}
```

From [GenericBinomialHeap.java](src/main/java/com/jk/explore/binomialheapgeneric/GenericBinomialHeap.java).

### `merge`

```java
/** Takes every element of another heap, which is empty afterwards. O(log n). */
public void merge(GenericBinomialHeap<E> other) {
    if (other != this) {
        root = join(root, other.root);
        size += other.size;
        other.root = null;
        other.size = 0;
    }
}
```

From [GenericBinomialHeap.java](src/main/java/com/jk/explore/binomialheapgeneric/GenericBinomialHeap.java).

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

From [GenericBinomialHeap.java](src/main/java/com/jk/explore/binomialheapgeneric/GenericBinomialHeap.java).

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

From [GenericBinomialHeap.java](src/main/java/com/jk/explore/binomialheapgeneric/GenericBinomialHeap.java).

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

```java
/** Adds two rows of trees, as two numbers are added, with a tree that is carried to the next size. */
private Node<E> join(Node<E> a, Node<E> b) {
    Node<E> first = null;
    Node<E> last = null;
    Node<E> carry = null;
    while (carry != null || (a != null && b != null)) {
        int size = carry != null ? carry.size : a.size < b.size ? a.size : b.size;
        Node<E> one = carry;
        carry = null;
        if (a != null && a.size == size) {
            Node<E> rest = a.next;
            if (one == null) {
                one = a;
            } else {
                carry = link(one, a);
                one = null;
            }
            a = rest;
        }
        if (b != null && b.size == size) {
            Node<E> rest = b.next;
            if (one == null) {
                one = b;
            } else {
                carry = link(one, b);
                one = null;
            }
            b = rest;
        }
        if (one != null) {         // the only one of its size, so it stays
            if (last == null) {
                first = one;
            } else {
                last.next = one;
            }
            last = one;
        }
    }
    Node<E> others = a == null ? b : a;
    if (last == null) {
        return others;
    }
    last.next = others;
    return first;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/binomialheapgeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericBinomialHeap.java](src/main/java/com/jk/explore/binomialheapgeneric/GenericBinomialHeap.java) | A binomial heap: a row of trees with 1, 2, 4, 8, ... nodes, and never two of the same size. |
| [GenericBinomialHeapDemo.java](src/main/java/com/jk/explore/binomialheapgeneric/GenericBinomialHeapDemo.java) | Follows two chess clubs that keep their players in tournaments of 1, 2, 4 and 8. |
| [Lines.java](src/main/java/com/jk/explore/binomialheapgeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/binomialheapgeneric/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/binomialheapgeneric/Node.java) | A node of the heap. |
| [Player.java](src/main/java/com/jk/explore/binomialheapgeneric/Player.java) | A player and the place in the ranking: a type of our own, ordered by the place, where 1 is the best. |
| [StepCounter.java](src/main/java/com/jk/explore/binomialheapgeneric/StepCounter.java) | Counts what a binomial heap operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/binomialheapgeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericBinomialHeapTest.java](src/test/java/com/jk/explore/binomialheapgeneric/GenericBinomialHeapTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [06-binomial-heap-v1](../06-binomial-heap-v1) | with loops, for one type of element |
| [06-binomial-heap-v2](../06-binomial-heap-v2) | recursively, for one type of element |
| **06-binomial-heap-v3** | with loops, for any type of element (this project) |
| [06-binomial-heap-v4](../06-binomial-heap-v4) | recursively, for any type of element |

---

Heaps and priority queues. Before this: [Pairing Heap](../../heaps/05-pairing-heap-v1) · Next: [Fibonacci Heap](../../heaps/07-fibonacci-heap-v1) · [All projects](../../index.md)

# Treap in Java

**Tickets come in order, which is bad for a search tree, so each ticket draws a random number that decides its height.**

![Treap](docs/images/structure.svg)

A treap: a search tree from left to right, and a heap from top to bottom. The name joins the two words.

Every key draws a random number when it arrives. Smaller keys are to the left and larger to the right, as in any search tree, and a node with a higher number is above one with a lower number. Those two rules leave only one possible shape, the one a plain search tree would have if the keys had arrived in the order of their numbers. That is a random order, so the tree is low, about 2 x ln(n) steps for a search on average, whatever order the keys really arrived in.

Insertion splits a part in two, the smaller and the larger keys, and removal merges two parts. Both are written recursively, one call for each row.

## The example

A queue of tickets where a coin toss keeps the line balanced. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Tickets come in order | a ticket office gives out ticket 1, then 2, then 3, and must find any of them quickly |
| A number out of a hat | so every ticket also draws a number, and a higher number goes above a lower one |
| A new ticket | ticket 4 draws 70: below 90, but above 10, so 3 goes down on its left |
| A lucky draw | ticket 5 draws 95, the highest, so it goes to the very top, with all smaller tickets on its left |
| A ticket is finished | ticket 5 leaves two parts, the smaller tickets and the larger ones |
| The order they came in does not matter | the same tickets with the same draws, given out in another order: (1:40 2:90 ((3:10 4:70 6:60) 7:80 -)) |
| Any key with an order | GenericRecursiveTreap&lt;Ticket>, ordered by number: 10 Ben, 11 Cat, 12 Ann |
| Good days and bad days | 1,000 tickets that arrived in a mixed order: best 1, average 12.1, worst 24 comparisons |

- **[The story, step by step](docs/treap-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | Is the key in the treap? Best O(1), average O(log n), worst O(n), which takes very unlucky draws. |
| `insert` | Insertion, with a number drawn at random. Average O(log n), worst O(n). |
| `remove` | Removal: the two sides of the node are merged, and take its place. Average O(log n), worst O(n). |
| `toString` | Every key in order, by an in-order walk. O(n). |

The demo measures it, and prints:

```text
1,000 tickets that arrived in a mixed order: best 1, average 12.1, worst 24 comparisons
1,000 tickets that arrived in order: best 1, average 11.3, worst 20 comparisons
1,000 tickets whose draws happen to be in order too: best 1, average 500.5, worst 1,000 comparisons
contains, insert and remove: best O(1) for the ticket at the top, average O(log n), worst O(n)
space: O(n), two pointers and one drawn number for each ticket
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `contains`

```java
/** Is the key in the treap? Best O(1), average O(log n), worst O(n), which takes very unlucky draws. */
public boolean contains(K key) {
    return contains(root, key);
}
```

From [GenericRecursiveTreap.java](src/main/java/com/jk/explore/treapgenericrecursive/GenericRecursiveTreap.java).

### `insert`

```java
/** Insertion, with a number drawn at random. Average O(log n), worst O(n). @return false if the key was there */
public boolean insert(K key) {
    random ^= random << 13;                 // xorshift: a small generator of random-looking numbers
    random ^= random >>> 17;
    random ^= random << 5;
    return insert(key, random & Integer.MAX_VALUE);
}
```

From [GenericRecursiveTreap.java](src/main/java/com/jk/explore/treapgenericrecursive/GenericRecursiveTreap.java).

### `remove`

```java
/** Removal: the two sides of the node are merged, and take its place. Average O(log n), worst O(n). @return false if the key was not there */
public boolean remove(K key) {
    int before = size;
    root = remove(root, key);
    return size < before;
}
```

From [GenericRecursiveTreap.java](src/main/java/com/jk/explore/treapgenericrecursive/GenericRecursiveTreap.java).

### `toString`

```java
/** Every key in order, by an in-order walk. O(n). */
@Override
public String toString() {
    StringBuilder out = new StringBuilder();
    inOrder(root, out);
    return out.toString();
}
```

From [GenericRecursiveTreap.java](src/main/java/com/jk/explore/treapgenericrecursive/GenericRecursiveTreap.java).

### The functions they use

```java
/** Insertion, with a number that the caller has drawn. */
public boolean insert(K key, int draw) {
    if (contains(key)) {
        return false;
    }
    Node<K> fresh = new Node<>(key, draw);
    root = insert(root, fresh);
    size++;
    return true;
}
```

```java
/** Puts a new node into a part. @return the top node of the part */
private Node<K> insert(Node<K> node, Node<K> fresh) {
    steps.enter();
    Node<K> top = node;
    if (node == null || node.draw < fresh.draw) {
        split(node, fresh.key, fresh);      // everything here goes below the new node
        top = fresh;
    } else if (compare(fresh.key, node.key) < 0) {
        node.left = insert(node.left, fresh);
    } else {
        node.right = insert(node.right, fresh);
    }
    steps.exit();
    return top;
}
```

```java
/** Splits a part: the keys smaller than the given one become the left side of {@code into}, the larger its right. */
private void split(Node<K> node, K key, Node<K> into) {
    steps.enter();
    if (node == null) {
        into.left = null;
        into.right = null;
    } else if (compare(key, node.key) > 0) {
        split(node.right, key, into);       // the node and its left side are smaller; only its right is split
        node.right = into.left;
        into.left = node;
    } else {
        split(node.left, key, into);
        node.left = into.right;
        into.right = node;
    }
    steps.exit();
}
```

```java
/** Merges two parts, where every key of the first is smaller than every key of the second. @return the top node */
private Node<K> merge(Node<K> smaller, Node<K> larger) {
    steps.enter();
    Node<K> top;
    if (smaller == null || larger == null) {
        top = smaller == null ? larger : smaller;
    } else if (smaller.draw > larger.draw) {
        smaller.right = merge(smaller.right, larger);
        top = smaller;
    } else {
        larger.left = merge(smaller, larger.left);
        top = larger;
    }
    steps.exit();
    return top;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/treapgenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveTreap.java](src/main/java/com/jk/explore/treapgenericrecursive/GenericRecursiveTreap.java) | A treap: a search tree from left to right, and a heap from top to bottom. |
| [GenericRecursiveTreapDemo.java](src/main/java/com/jk/explore/treapgenericrecursive/GenericRecursiveTreapDemo.java) | Follows a ticket office whose tickets come in order, and the random numbers that keep its tree low. |
| [Lines.java](src/main/java/com/jk/explore/treapgenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/treapgenericrecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/treapgenericrecursive/Node.java) | A node of the treap: a key, the number it drew, and the two sides. |
| [StepCounter.java](src/main/java/com/jk/explore/treapgenericrecursive/StepCounter.java) | Counts what a treap operation costs, so the demo prints real numbers instead of claims. |
| [Ticket.java](src/main/java/com/jk/explore/treapgenericrecursive/Ticket.java) | A ticket and who holds it: a type of our own, ordered by the number on the ticket. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/treapgenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveTreapTest.java](src/test/java/com/jk/explore/treapgenericrecursive/GenericRecursiveTreapTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [06-treap-v1](../06-treap-v1) | with loops, for one type of element |
| [06-treap-v2](../06-treap-v2) | recursively, for one type of element |
| [06-treap-v3](../06-treap-v3) | with loops, for any type of element |
| **06-treap-v4** | recursively, for any type of element (this project) |

---

Trees. Before this: [Splay Tree](../../trees/05-splay-tree-v1) · Next: [B-Tree](../../trees/07-b-tree-v1) · [All projects](../../index.md)

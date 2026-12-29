# Red-Black Tree in Java

**A dictionary typed in from A to Z: two colours and two rules keep the tree from becoming a long line.**

![Red-Black Tree](docs/images/structure.svg)

A red-black tree: a binary search tree that colours its nodes to keep itself from growing too high.

Two rules hold at all times. A red node never has a red node directly below it. And every way down from the root to an empty place passes the same number of black nodes. The shortest way possible is all black, and the longest has a red node after every black one, so no way is more than twice as long as another, and the tree never has more than 2 x log2(n + 1) rows.

Insertion adds a red node, which can only break the first rule. Removing a black node breaks the second. Both are put right on the way back up, by changing colours and by turning a part. Written recursively, each call puts its own node right after the call below it returns.

## The example

A dictionary that must stay fast whatever order words arrive in. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A dictionary typed in from A to Z | in a plain search tree, every new word would hang to the right of the last |
| Two colours, two rules | every word is red or black |
| New words come in red | a red word does not change the number of black ones, so only the first rule can break |
| Two reds in a row: turn | cat comes below bee, and both are red, so bee comes up and turns black |
| Reds on both sides: change colours | dog comes below cat, and both are red, but ant is red as well |
| The next words | eel: (ant bee (cat* dog eel*)) |
| Words taken out | hen is red, so it just goes: ((ant bee* cat) dog (eel fox* gnu)) |
| Any key with an order | GenericRecursiveRedBlackTree&lt;Entry>, ordered by the word: elm = another tree, ivy = a climber, oak = a tree |
| Good days and bad days | 1,000 words that arrived in a mixed order: best 1, average 9.2, worst 12 comparisons |

- **[The story, step by step](docs/red-black-tree-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | Is the key in the tree? Best O(1), average and worst O(log n). |
| `insert` | Insertion: a red node where the search ends, then the path is put right. O(log n). |
| `remove` | Removal: a node with two sides takes the next larger key, whose old node is removed instead. Then the path is put right if a black node was lost. O(log n). |
| `toString` | Every key in order, by an in-order walk. O(n). |
| `separateReds` | Puts a black node right when there are two reds in a row below it. O(1). |
| `restoreBlack` | One side of a node has a black too few: finds one on the other side, or passes the lack up. O(1). |

The demo measures it, and prints:

```text
1,000 words that arrived in a mixed order: best 1, average 9.2, worst 12 comparisons
1,000 words that arrived from A to Z: best 1, average 9.4, worst 17 comparisons
contains, insert and remove: O(log n) on average and at worst; best O(1), when the first word is the one sought
space: O(n), two pointers and one colour for each word
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `contains`

```java
/** Is the key in the tree? Best O(1), average and worst O(log n). */
public boolean contains(K key) {
    return contains(root, key);
}
```

From [GenericRecursiveRedBlackTree.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/GenericRecursiveRedBlackTree.java).

### `insert`

```java
/** Insertion: a red node where the search ends, then the path is put right. O(log n). @return false if the key was there */
public boolean insert(K key) {
    int before = size;
    root = insert(root, key);
    root.red = false;
    return size > before;
}
```

From [GenericRecursiveRedBlackTree.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/GenericRecursiveRedBlackTree.java).

### `remove`

```java
/**
 * Removal: a node with two sides takes the next larger key, whose old node is removed instead. Then
 * the path is put right if a black node was lost. O(log n). @return false if the key was not there
 */
public boolean remove(K key) {
    int before = size;
    blackMissing = false;
    root = remove(root, key);
    if (root != null) {
        root.red = false;
    }
    return size < before;
}
```

From [GenericRecursiveRedBlackTree.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/GenericRecursiveRedBlackTree.java).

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

From [GenericRecursiveRedBlackTree.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/GenericRecursiveRedBlackTree.java).

### `separateReds`

```java
/** Puts a black node right when there are two reds in a row below it. O(1). @return the top of the part */
private Node<K> separateReds(Node<K> node) {
    boolean onLeft = isRed(node.left) && hasRedBelow(node.left);
    boolean onRight = isRed(node.right) && hasRedBelow(node.right);
    if (node.red || !onLeft && !onRight) {
        return node;
    }
    if (isRed(node.left) && isRed(node.right)) {
        node.left.red = false;              // the black moves down one row, to both sides
        node.right.red = false;
        node.red = true;
        return node;
    }
    if (onLeft && isRed(node.left.right)) {
        node.left = turned(node.left, true);        // the second red is on the inside: turn it outside first
    } else if (onRight && isRed(node.right.left)) {
        node.right = turned(node.right, false);
    }
    Node<K> up = turned(node, onRight);
    up.red = false;
    node.red = true;
    return up;
}
```

From [GenericRecursiveRedBlackTree.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/GenericRecursiveRedBlackTree.java).

### `restoreBlack`

```java
/** One side of a node has a black too few: finds one on the other side, or passes the lack up. O(1). */
private Node<K> restoreBlack(Node<K> node, boolean onLeft) {
    Node<K> other = onLeft ? node.right : node.left;
    if (other.red) {                        // turn the red one up, so that the other side is black
        other.red = false;
        node.red = true;
        Node<K> up = turned(node, onLeft);
        return linked(up, onLeft, restoreBlack(node, onLeft));
    }
    if (!hasRedBelow(other)) {              // take a black from the other side too
        other.red = true;
        blackMissing = !node.red;           // a red top can turn black to make up for it
        node.red = false;
        return node;
    }
    if (!isRed(onLeft ? other.right : other.left)) {
        other = turned(other, !onLeft);     // the red one is on the inside: turn it outside first
        linked(node, !onLeft, other);
    }
    Node<K> up = turned(node, onLeft);
    up.red = node.red;
    up.left.red = false;
    up.right.red = false;
    blackMissing = false;
    return up;
}
```

From [GenericRecursiveRedBlackTree.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/GenericRecursiveRedBlackTree.java).

### The functions they use

```java
/** Turns a part: to the left, its right node comes up and its top goes down on the left; or the other way round. */
private Node<K> turned(Node<K> node, boolean toTheLeft) {
    steps.turn();
    Node<K> up;
    if (toTheLeft) {
        up = node.right;
        node.right = up.left;
        up.left = node;
    } else {
        up = node.left;
        node.left = up.right;
        up.right = node;
    }
    return up;
}
```

```java
/** Removes a node that has at most one side. @return that side, and notes in blackMissing if a black was lost */
private Node<K> takeOut(Node<K> node) {
    size--;
    Node<K> rest = node.left != null ? node.left : node.right;
    blackMissing = !node.red && rest == null;
    if (rest != null) {
        rest.red = false;                   // a single node on one side is always red: it becomes the lost black
    }
    return rest;
}
```

```java
/** Inserts below a node. @return the top node of the part, which a turn may have changed */
private Node<K> insert(Node<K> node, K key) {
    steps.enter();
    Node<K> top = node;
    if (node == null) {
        top = new Node<>(key);
        size++;
    } else {
        int c = compare(key, node.key);
        if (c != 0) {
            top = separateReds(linked(node, c < 0, insert(c < 0 ? node.left : node.right, key)));
        }
    }
    steps.exit();
    return top;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Entry.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/Entry.java) | A word and what it means: a type of our own, ordered by the word. |
| [GenericRecursiveRedBlackTree.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/GenericRecursiveRedBlackTree.java) | A red-black tree: a binary search tree that colours its nodes to keep itself from growing too high. |
| [GenericRecursiveRedBlackTreeDemo.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/GenericRecursiveRedBlackTreeDemo.java) | Follows a dictionary that is typed in from A to Z, the worst order there is for a plain search tree. |
| [Lines.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/Node.java) | A node of the tree: a key, the two sides, and a colour. |
| [StepCounter.java](src/main/java/com/jk/explore/redblacktreegenericrecursive/StepCounter.java) | Counts what a tree operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/redblacktreegenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveRedBlackTreeTest.java](src/test/java/com/jk/explore/redblacktreegenericrecursive/GenericRecursiveRedBlackTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-red-black-tree-v1](../04-red-black-tree-v1) | with loops, for one type of element |
| [04-red-black-tree-v2](../04-red-black-tree-v2) | recursively, for one type of element |
| [04-red-black-tree-v3](../04-red-black-tree-v3) | with loops, for any type of element |
| **04-red-black-tree-v4** | recursively, for any type of element (this project) |

---

Trees. Before this: [AVL Tree](../../trees/03-avl-tree-v1) · Next: [Splay Tree](../../trees/05-splay-tree-v1) · [All projects](../../index.md)

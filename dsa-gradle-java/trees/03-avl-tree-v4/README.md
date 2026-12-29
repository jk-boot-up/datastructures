# AVL Tree in Java

**A search tree that turns a little whenever one side gets too deep, so it never becomes a long line.**

![AVL Tree](docs/images/structure.svg)

An AVL tree: a binary search tree that keeps itself even. Its name comes from its two inventors, Adelson-Velsky and Landis.

At every node the left and right sides may differ in height by one row at most. An insertion or a removal can break that rule only on the path it took, so on the way back up each node on the path is checked, and turned if one side has become two rows higher. The tree therefore never has more than about 1.44 x log2(n) rows, whatever order the keys arrive in.

Written recursively, the way back up costs nothing extra: each call checks its own node after the call below it returns.

## The example

The same guessing game, kept fair as names are added. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| An unfair game | in the game of higher or lower, a good first question splits the numbers in two halves |
| A rule that keeps it fair | at every number, the left and right sides may differ by one row at most |
| One turn | 3 would make it (- 1 (- 2 3)): no rows on the left of 1, but two on the right |
| The other numbers arrive | 4 arrives: (1 2 (- 3 4)) |
| Two turns | 10, 30 and then 20 would make (- 10 (20 30 -)): the extra row is on the inside |
| Numbers taken out | without 1 and 3: (2 4 (5 6 7)) |
| Any key with an order | GenericRecursiveAvlTree&lt;Player>, ordered by name: Ann (31), Ben (9), Cat (54) |
| Good days and bad days | 1,000 numbers that arrived in a mixed order: best 1, average 9.2, worst 12 comparisons |

- **[The story, step by step](docs/avl-tree-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `height` | The number of rows. O(1), since every node knows its own. |
| `contains` | Is the key in the tree? Best O(1), average and worst O(log n). |
| `insert` | Insertion: as in any search tree, then the path is checked. O(log n). |
| `remove` | Removal: as in any search tree, a node with two sides takes the next larger key, whose old node is removed instead. Then the path is checked. O(log n). |
| `toString` | Every key in order, by an in-order walk. O(n). |
| `even` | Makes a part even again when one side is two rows higher than the other. O(1). |

The demo measures it, and prints:

```text
1,000 numbers that arrived in a mixed order: best 1, average 9.2, worst 12 comparisons
1,000 numbers that arrived sorted: best 1, average 9.0, worst 10 comparisons
the price: 665 turns while the mixed ones arrived, and 990 for the sorted ones, each O(1)
contains, insert and remove: O(log n) on average and at worst; best O(1), when the root is the one sought
space: O(n), two pointers and a height for each key
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `height`

```java
/** The number of rows. O(1), since every node knows its own. */
public int height() {
    return height(root);
}
```

From [GenericRecursiveAvlTree.java](src/main/java/com/jk/explore/avltreegenericrecursive/GenericRecursiveAvlTree.java).

### `contains`

```java
/** Is the key in the tree? Best O(1), average and worst O(log n). */
public boolean contains(K key) {
    return contains(root, key);
}
```

From [GenericRecursiveAvlTree.java](src/main/java/com/jk/explore/avltreegenericrecursive/GenericRecursiveAvlTree.java).

### `insert`

```java
/** Insertion: as in any search tree, then the path is checked. O(log n). @return false if the key was there */
public boolean insert(K key) {
    int before = size;
    root = insert(root, key);
    return size > before;
}
```

From [GenericRecursiveAvlTree.java](src/main/java/com/jk/explore/avltreegenericrecursive/GenericRecursiveAvlTree.java).

### `remove`

```java
/**
 * Removal: as in any search tree, a node with two sides takes the next larger key, whose old node is
 * removed instead. Then the path is checked. O(log n). @return false if the key was not there
 */
public boolean remove(K key) {
    int before = size;
    root = remove(root, key);
    return size < before;
}
```

From [GenericRecursiveAvlTree.java](src/main/java/com/jk/explore/avltreegenericrecursive/GenericRecursiveAvlTree.java).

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

From [GenericRecursiveAvlTree.java](src/main/java/com/jk/explore/avltreegenericrecursive/GenericRecursiveAvlTree.java).

### `even`

```java
/** Makes a part even again when one side is two rows higher than the other. O(1). @return its top node */
private Node<K> even(Node<K> node) {
    int difference = height(node.left) - height(node.right);
    if (difference > 1) {
        if (height(node.left.left) < height(node.left.right)) {
            node.left = turnLeft(node.left);        // the extra row is on the inside: turn it outside first
        }
        return turnRight(node);
    }
    if (difference < -1) {
        if (height(node.right.right) < height(node.right.left)) {
            node.right = turnRight(node.right);
        }
        return turnLeft(node);
    }
    measure(node);
    return node;
}
```

From [GenericRecursiveAvlTree.java](src/main/java/com/jk/explore/avltreegenericrecursive/GenericRecursiveAvlTree.java).

### The functions they use

```java
/** The left node comes up, and the top node goes down on its right. The order of the keys stays the same. */
private Node<K> turnRight(Node<K> node) {
    steps.turn();
    Node<K> up = node.left;
    node.left = up.right;
    up.right = node;
    measure(node);
    measure(up);
    return up;
}
```

```java
/** The right node comes up, and the top node goes down on its left. */
private Node<K> turnLeft(Node<K> node) {
    steps.turn();
    Node<K> up = node.right;
    node.right = up.left;
    up.left = node;
    measure(node);
    measure(up);
    return up;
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
        if (c < 0) {
            node.left = insert(node.left, key);
        } else if (c > 0) {
            node.right = insert(node.right, key);
        }
        top = even(node);
    }
    steps.exit();
    return top;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/avltreegenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveAvlTree.java](src/main/java/com/jk/explore/avltreegenericrecursive/GenericRecursiveAvlTree.java) | An AVL tree: a binary search tree that keeps itself even. |
| [GenericRecursiveAvlTreeDemo.java](src/main/java/com/jk/explore/avltreegenericrecursive/GenericRecursiveAvlTreeDemo.java) | Follows the game of higher or lower when the numbers arrive in order, and a tree that stays fair. |
| [Lines.java](src/main/java/com/jk/explore/avltreegenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/avltreegenericrecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/avltreegenericrecursive/Node.java) | A node of the tree: a key, the two sides, and how many rows there are from here down. |
| [Player.java](src/main/java/com/jk/explore/avltreegenericrecursive/Player.java) | Someone who joins the game: a type of our own, ordered by name. |
| [StepCounter.java](src/main/java/com/jk/explore/avltreegenericrecursive/StepCounter.java) | Counts what a tree operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/avltreegenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveAvlTreeTest.java](src/test/java/com/jk/explore/avltreegenericrecursive/GenericRecursiveAvlTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-avl-tree-v1](../03-avl-tree-v1) | with loops, for one type of element |
| [03-avl-tree-v2](../03-avl-tree-v2) | recursively, for one type of element |
| [03-avl-tree-v3](../03-avl-tree-v3) | with loops, for any type of element |
| **03-avl-tree-v4** | recursively, for any type of element (this project) |

---

Trees. Before this: [Binary Search Tree](../../trees/02-binary-search-tree-v1) · Next: [Red-Black Tree](../../trees/04-red-black-tree-v1) · [All projects](../../index.md)

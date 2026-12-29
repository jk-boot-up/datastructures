# Binary Search Tree in Java

**The game of higher or lower as a tree: each question throws away half of the numbers.**

![Binary Search Tree](docs/images/structure.svg)

A binary search tree: a binary tree kept in order, smaller keys to the left and larger to the right.

Comparing a key with one node says which side it must be on, so a search goes down one path and never looks at the rest. That takes as many steps as the tree is high: about log2(n) when the keys arrive in a mixed order, but n when they arrive sorted, because then every key goes to the same side.

Each side of a node is a smaller search tree, so every operation is written recursively: compare, then do the same in the left or the right part. A change returns the part's new top node, which the caller links in.

## The example

A guessing game: higher or lower?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Higher or lower? | a number between 1 and 100: is it 50? higher; is it 75? lower; is it 62? yes |
| Questions in a tree | 50 is asked first, so it is the root; 25 is lower and goes left; 75 is higher and goes right |
| Playing the game | contains(37) = true: lower than 50, higher than 25, found: 3 comparisons |
| All in order | left side, key, right side: 12, 25, 37, 40, 50, 62, 75, 87 |
| Numbers taken out | 12 has nothing below it, so it just goes: ((- 25 (- 37 40)) 50 (62 75 87)) |
| Any key with an order | GenericRecursiveBinarySearchTree&lt;Guess>, ordered by the number: 18 by Cat, 41 by Ann, 73 by Ben |
| Good days and bad days | 1,000 numbers that arrived in a mixed order: best 1, average 11.6, worst 23 comparisons |

- **[The story, step by step](docs/binary-search-tree-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | Is the key in the tree? Best O(1), average O(log n), worst O(n). |
| `insert` | Insertion: the search shows the empty place where the key belongs. Average O(log n), worst O(n). |
| `remove` | Deletion. A node with one side empty is replaced by its other side. A node with two sides takes the next larger key, the smallest on its right, and that key's old node is removed instead. Average O(log n), worst O(n). |
| `min` | The smallest key: as far left as possible. O(height). |
| `max` | The largest key: as far right as possible. O(height). |
| `toString` | Every key in order, by an in-order walk. O(n). |

The demo measures it, and prints:

```text
1,000 numbers that arrived in a mixed order: best 1, average 11.6, worst 23 comparisons
1,000 numbers that arrived sorted: best 1, average 500.5, worst 1,000 comparisons
contains, insert and remove: O(height), which is O(log n) on average and O(n) at worst
space: O(n), two pointers for each key
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `contains`

```java
/** Is the key in the tree? Best O(1), average O(log n), worst O(n). */
public boolean contains(K key) {
    return contains(root, key);
}
```

From [GenericRecursiveBinarySearchTree.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/GenericRecursiveBinarySearchTree.java).

### `insert`

```java
/** Insertion: the search shows the empty place where the key belongs. Average O(log n), worst O(n). @return false if it was there */
public boolean insert(K key) {
    int before = size;
    root = insert(root, key);
    return size > before;
}
```

From [GenericRecursiveBinarySearchTree.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/GenericRecursiveBinarySearchTree.java).

### `remove`

```java
/**
 * Deletion. A node with one side empty is replaced by its other side. A node with two sides takes
 * the next larger key, the smallest on its right, and that key's old node is removed instead.
 * Average O(log n), worst O(n). @return false if the key was not there
 */
public boolean remove(K key) {
    int before = size;
    root = remove(root, key);
    return size < before;
}
```

From [GenericRecursiveBinarySearchTree.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/GenericRecursiveBinarySearchTree.java).

### `min`

```java
/** The smallest key: as far left as possible. O(height). */
public K min() {
    Node<K> node = checkedRoot();
    while (node.left != null) {
        node = node.left;
    }
    return node.key;
}
```

From [GenericRecursiveBinarySearchTree.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/GenericRecursiveBinarySearchTree.java).

### `max`

```java
/** The largest key: as far right as possible. O(height). */
public K max() {
    Node<K> node = checkedRoot();
    while (node.right != null) {
        node = node.right;
    }
    return node.key;
}
```

From [GenericRecursiveBinarySearchTree.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/GenericRecursiveBinarySearchTree.java).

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

From [GenericRecursiveBinarySearchTree.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/GenericRecursiveBinarySearchTree.java).

### The functions they use

```java
/** Inserts below a node. @return the top node of the part, which is new when the part was empty */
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
    }
    steps.exit();
    return top;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveBinarySearchTree.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/GenericRecursiveBinarySearchTree.java) | A binary search tree: a binary tree kept in order, smaller keys to the left and larger to the right. |
| [GenericRecursiveBinarySearchTreeDemo.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/GenericRecursiveBinarySearchTreeDemo.java) | Follows a guessing game, higher or lower, and the tree that its questions make. |
| [Guess.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/Guess.java) | A guess and the player who made it: a type of our own, ordered by the number. |
| [Lines.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/Node.java) | A node of the tree: a key, with every smaller key on its left and every larger key on its right. |
| [StepCounter.java](src/main/java/com/jk/explore/binarysearchtreegenericrecursive/StepCounter.java) | Counts what a search tree operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/binarysearchtreegenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveBinarySearchTreeTest.java](src/test/java/com/jk/explore/binarysearchtreegenericrecursive/GenericRecursiveBinarySearchTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-binary-search-tree-v1](../02-binary-search-tree-v1) | with loops, for one type of element |
| [02-binary-search-tree-v2](../02-binary-search-tree-v2) | recursively, for one type of element |
| [02-binary-search-tree-v3](../02-binary-search-tree-v3) | with loops, for any type of element |
| **02-binary-search-tree-v4** | recursively, for any type of element (this project) |

---

Trees. Before this: [Binary Tree](../../trees/01-binary-tree-v1) · Next: [AVL Tree](../../trees/03-avl-tree-v1) · [All projects](../../index.md)

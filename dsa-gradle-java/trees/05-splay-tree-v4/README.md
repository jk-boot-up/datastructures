# Splay Tree in Java

**Contacts on a phone: whoever you call moves to the top of the tree, so the people you call often are found at once.**

![Splay Tree](docs/images/structure.svg)

A splay tree: a binary search tree that brings every key it is asked for to the top.

Keys that are asked for often therefore stay near the top, and are found quickly. The key comes up by turning the nodes on its path two at a time, which also brings everything else on that path to about half its depth. One search can still take n steps, but m searches together never take more than about m x log2(n), because a long path is cut in half by using it.

Written recursively: bring the key to the top of the part two rows down, then turn it up twice. One call handles two rows, and since the tree may be n rows high, the call stack can overflow.

## The example

A phone that brings your most-called contacts to the top. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Some contacts are called more than others | you call Ann every day and the plumber once a year |
| Seven contacts | a new contact goes on top, so from Ann to Gus they make one long line |
| Calling Ann | Ann is at the bottom, so the search looks at 7 contacts |
| Calling two others | Dan: ((- Ann (- Ben Cat)) Dan (Eve Fay Gus)) |
| Someone who is not there | contains(Bob) = false, and the last contact looked at, Cat, comes to the top |
| A contact deleted | Bob comes to the top and is taken off, and the two sides are joined: (Ann Ben (- Cat (- Dan (Eve Fay Gus)))) |
| Any key with an order | GenericRecursiveSplayTree&lt;Contact>, ordered by name: Ann on 555 0101, Dan on 555 0102, Gus on 555 0103 |
| Good days and bad days | 1,000 contacts typed in from A to Z make a line: calling the first looks at 1,000 |

- **[The story, step by step](docs/splay-tree-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | Is the key in the tree? It comes to the top, or else a neighbour does. Best O(1), average O(log n), worst O(n). |
| `insert` | Insertion: a neighbour comes to the top, and the new key goes above it. Average O(log n), worst O(n). |
| `remove` | Removal: the key comes to the top, is taken off, and its two sides are joined. Average O(log n), worst O(n). |
| `toString` | Every key in order, by an in-order walk. O(n). |

The demo measures it, and prints:

```text
calling everyone once, in a mixed order: best 5, average 14.2, worst 214 contacts looked at
1,000 calls, nine in ten to the same five: best 1, average 3.8, worst 19 contacts looked at
contains, insert and remove: best O(1), average O(log n) over many calls, worst O(n) for a single one
space: O(n), two pointers for each contact and nothing to keep the tree in shape
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `contains`

```java
/** Is the key in the tree? It comes to the top, or else a neighbour does. Best O(1), average O(log n), worst O(n). */
public boolean contains(K key) {
    root = splay(root, key);
    return root != null && root.key.compareTo(key) == 0;
}
```

From [GenericRecursiveSplayTree.java](src/main/java/com/jk/explore/splaytreegenericrecursive/GenericRecursiveSplayTree.java).

### `insert`

```java
/** Insertion: a neighbour comes to the top, and the new key goes above it. Average O(log n), worst O(n). @return false if it was there */
public boolean insert(K key) {
    if (contains(key)) {
        return false;
    }
    Node<K> node = new Node<>(key);
    if (root != null && key.compareTo(root.key) < 0) {
        node.left = root.left;
        node.right = root;
        root.left = null;
    } else if (root != null) {
        node.left = root;
        node.right = root.right;
        root.right = null;
    }
    root = node;
    size++;
    return true;
}
```

From [GenericRecursiveSplayTree.java](src/main/java/com/jk/explore/splaytreegenericrecursive/GenericRecursiveSplayTree.java).

### `remove`

```java
/** Removal: the key comes to the top, is taken off, and its two sides are joined. Average O(log n), worst O(n). @return false if it was not there */
public boolean remove(K key) {
    if (!contains(key)) {
        return false;
    }
    Node<K> larger = root.right;
    root = splay(root.left, key);           // the largest of the smaller keys, with nothing on its right
    if (root == null) {
        root = larger;
    } else {
        root.right = larger;
    }
    size--;
    return true;
}
```

From [GenericRecursiveSplayTree.java](src/main/java/com/jk/explore/splaytreegenericrecursive/GenericRecursiveSplayTree.java).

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

From [GenericRecursiveSplayTree.java](src/main/java/com/jk/explore/splaytreegenericrecursive/GenericRecursiveSplayTree.java).

### The functions they use

```java
/** Brings a key, or the last one on the way to it, to the top of a part. @return the new top */
private Node<K> splay(Node<K> node, K key) {
    steps.enter();
    Node<K> top = node;
    int c = node == null ? 0 : key.compareTo(node.key);
    if (c < 0 && node.left != null) {
        int d = key.compareTo(node.left.key);
        if (d < 0) {                        // twice to the left: turn the top one first
            node.left.left = splay(node.left.left, key);
            top = turnRight(node);
        } else if (d > 0) {                 // left, then right: turn the lower one first
            node.left.right = splay(node.left.right, key);
            if (node.left.right != null) {
                node.left = turnLeft(node.left);
            }
        }
        if (top.left != null) {
            top = turnRight(top);
        }
    } else if (c > 0 && node.right != null) {
        int d = key.compareTo(node.right.key);
        if (d > 0) {
            node.right.right = splay(node.right.right, key);
            top = turnLeft(node);
        } else if (d < 0) {
            node.right.left = splay(node.right.left, key);
            if (node.right.left != null) {
                node.right = turnRight(node.right);
            }
        }
        if (top.right != null) {
            top = turnLeft(top);
        }
    }
    steps.exit();
    return top;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Contact.java](src/main/java/com/jk/explore/splaytreegenericrecursive/Contact.java) | A name and a phone number: a type of our own, ordered by the name. |
| [Costs.java](src/main/java/com/jk/explore/splaytreegenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveSplayTree.java](src/main/java/com/jk/explore/splaytreegenericrecursive/GenericRecursiveSplayTree.java) | A splay tree: a binary search tree that brings every key it is asked for to the top. |
| [GenericRecursiveSplayTreeDemo.java](src/main/java/com/jk/explore/splaytreegenericrecursive/GenericRecursiveSplayTreeDemo.java) | Follows a phone that keeps the contacts you call most at the top. |
| [Lines.java](src/main/java/com/jk/explore/splaytreegenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/splaytreegenericrecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/splaytreegenericrecursive/Node.java) | A node of the tree: a key and the two sides. |
| [StepCounter.java](src/main/java/com/jk/explore/splaytreegenericrecursive/StepCounter.java) | Counts what a tree operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/splaytreegenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveSplayTreeTest.java](src/test/java/com/jk/explore/splaytreegenericrecursive/GenericRecursiveSplayTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [05-splay-tree-v1](../05-splay-tree-v1) | with loops, for one type of element |
| [05-splay-tree-v2](../05-splay-tree-v2) | recursively, for one type of element |
| [05-splay-tree-v3](../05-splay-tree-v3) | with loops, for any type of element |
| **05-splay-tree-v4** | recursively, for any type of element (this project) |

---

Trees. Before this: [Red-Black Tree](../../trees/04-red-black-tree-v1) · Next: [Treap](../../trees/06-treap-v1) · [All projects](../../index.md)

# Binary Tree in Java

**A family tree where everyone has two places above them, and four ways to walk through it.**

![Binary Tree](docs/images/structure.svg)

A binary tree: every node has at most two nodes below it, a left one and a right one.

The top node is the root, and a node with nothing below it is a leaf. A list has one way to be walked; a tree has several. Pre-order visits a node before the two parts below it, in-order between them, and post-order after them. Level order goes down the tree one row at a time.

Each part below a node is a smaller tree, so every walk is written recursively: do the left part, do the right part, and visit the node before, between or after. The call stack remembers the way back, which takes as many frames as the tree is high.

## The example

A family tree, and the ways to walk it. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Everyone has two parents | Ida's parents are Ruth and Omar; Ruth's are Nell and Karl; only Vera is known of Omar's |
| Reading it generation by generation | level order: Ida 2001, Ruth 1972, Omar 1970, Nell 1945, Karl 1941, Vera 1938 |
| Following one side to the end | pre-order, a person before the parents: Ida 2001, Ruth 1972, Nell 1945, Karl 1941, Omar 1970, Vera 1938 |
| The way back | inOrder(Ida) calls inOrder(Ruth), which calls inOrder(Nell); each call waits for the one it made |
| Is Karl in the family? | find(Karl) visits 4 people |
| One tree, any type | GenericRecursiveBinaryTree&lt;Character> for the sum (2 + 3) x 4: post-order gives 2, 3, +, 4, x |
| Good days and bad days | 1,023 people with every row full: 1,023 visits, height 10, 11 calls deep |

- **[The story, step by step](docs/binary-tree-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `setLeft` | Hangs a new node on the left of a node, in place of what was there. O(1). |
| `setRight` | Hangs a new node on the right of a node, in place of what was there. O(1). |
| `preOrder` | Pre-order: the node, then everything on its left, then everything on its right. O(n). |
| `inOrder` | In-order: everything on the left, then the node, then everything on its right. O(n). |
| `postOrder` | Post-order: everything on the left, everything on the right, and the node last. O(n). |
| `levelOrder` | Level order: row by row from the root down, each row from left to right. O(n) for a full tree, O(n x height) at worst. |
| `size` | The number of nodes. O(n). |
| `height` | The number of rows: 0 for an empty tree, 1 for a root on its own. O(n). |
| `find` | Search: the node that holds an element, or null. Nothing says which way to go, so O(n). |

The demo measures it, and prints:

```text
every walk visits every node once: O(n) time in the best, average and worst case
space for the way back: O(height), from about log2(n) in a full tree to n in a chain
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `setLeft`

```java
/** Hangs a new node on the left of a node, in place of what was there. O(1). */
public Node<T> setLeft(Node<T> node, T data) {
    node.left = new Node<>(data);
    return node.left;
}
```

From [GenericRecursiveBinaryTree.java](src/main/java/com/jk/explore/binarytreegenericrecursive/GenericRecursiveBinaryTree.java).

### `setRight`

```java
/** Hangs a new node on the right of a node, in place of what was there. O(1). */
public Node<T> setRight(Node<T> node, T data) {
    node.right = new Node<>(data);
    return node.right;
}
```

From [GenericRecursiveBinaryTree.java](src/main/java/com/jk/explore/binarytreegenericrecursive/GenericRecursiveBinaryTree.java).

### `preOrder`

```java
/** Pre-order: the node, then everything on its left, then everything on its right. O(n). */
public String preOrder() {
    StringBuilder out = new StringBuilder();
    preOrder(root, out);
    return out.toString();
}
```

From [GenericRecursiveBinaryTree.java](src/main/java/com/jk/explore/binarytreegenericrecursive/GenericRecursiveBinaryTree.java).

### `inOrder`

```java
/** In-order: everything on the left, then the node, then everything on its right. O(n). */
public String inOrder() {
    StringBuilder out = new StringBuilder();
    inOrder(root, out);
    return out.toString();
}
```

From [GenericRecursiveBinaryTree.java](src/main/java/com/jk/explore/binarytreegenericrecursive/GenericRecursiveBinaryTree.java).

### `postOrder`

```java
/** Post-order: everything on the left, everything on the right, and the node last. O(n). */
public String postOrder() {
    StringBuilder out = new StringBuilder();
    postOrder(root, out);
    return out.toString();
}
```

From [GenericRecursiveBinaryTree.java](src/main/java/com/jk/explore/binarytreegenericrecursive/GenericRecursiveBinaryTree.java).

### `levelOrder`

```java
/** Level order: row by row from the root down, each row from left to right. O(n) for a full tree, O(n x height) at worst. */
public String levelOrder() {
    StringBuilder out = new StringBuilder();
    int height = height();
    for (int row = 0; row < height; row++) {
        row(root, row, out);
    }
    return out.toString();
}
```

From [GenericRecursiveBinaryTree.java](src/main/java/com/jk/explore/binarytreegenericrecursive/GenericRecursiveBinaryTree.java).

### The functions they use

```java
/** Visits the nodes that are {@code down} rows below a node. */
private void row(Node<T> node, int down, StringBuilder out) {
    steps.enter();
    if (node != null) {
        if (down == 0) {
            visit(node, out);
        } else {
            row(node.left, down - 1, out);
            row(node.right, down - 1, out);
        }
    }
    steps.exit();
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/binarytreegenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveBinaryTree.java](src/main/java/com/jk/explore/binarytreegenericrecursive/GenericRecursiveBinaryTree.java) | A binary tree: every node has at most two nodes below it, a left one and a right one. |
| [GenericRecursiveBinaryTreeDemo.java](src/main/java/com/jk/explore/binarytreegenericrecursive/GenericRecursiveBinaryTreeDemo.java) | Follows someone who draws a family tree: a person, two parents above, and their parents above them. |
| [Lines.java](src/main/java/com/jk/explore/binarytreegenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/binarytreegenericrecursive/Node.java) | A node of a binary tree: an element, and at most two nodes below it. |
| [Person.java](src/main/java/com/jk/explore/binarytreegenericrecursive/Person.java) | A person in the family: a type of our own, to show that the tree holds any type of object. |
| [StepCounter.java](src/main/java/com/jk/explore/binarytreegenericrecursive/StepCounter.java) | Counts what a walk costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/binarytreegenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveBinaryTreeTest.java](src/test/java/com/jk/explore/binarytreegenericrecursive/GenericRecursiveBinaryTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-binary-tree-v1](../01-binary-tree-v1) | with loops, for one type of element |
| [01-binary-tree-v2](../01-binary-tree-v2) | recursively, for one type of element |
| [01-binary-tree-v3](../01-binary-tree-v3) | with loops, for any type of element |
| **01-binary-tree-v4** | recursively, for any type of element (this project) |

---

Trees. Before this: [Consistent Hash Ring](../../hashing/06-consistent-hash-ring-v1) · Next: [Binary Search Tree](../../trees/02-binary-search-tree-v1) · [All projects](../../index.md)

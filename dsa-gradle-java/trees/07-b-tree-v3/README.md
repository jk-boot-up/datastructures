# B-Tree in Java

**A library's cards in drawers: walking to a drawer is slow and reading its cards is quick, so each drawer holds many.**

![B-Tree](docs/images/structure.svg)

A B-tree: a search tree whose nodes hold many keys each, like the drawers of a library catalogue.

When it is slow to reach a node and quick to look through it, as on a disk, a tree should have few rows and wide nodes. Here a node holds up to `most` keys in order, and between any two of them is the way down to the keys that lie between those two.

A full node is split in two, and its middle key goes up. So the tree grows at the top, and all its lowest nodes are always in the same row. Every node but the top one is kept nearly half full or more, so there are never more than about log2(n) / log2(most / 2) rows.

Written with loops that go down once. A node is made ready before going down into it, so nothing has to be put right on the way back.

## The example

A library catalogue stored in drawers, many cards per drawer. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A room full of drawers | a library has a card for every book, in order of the book's number, in drawers along the walls |
| The first drawer | our drawers are small, with room for 3 cards: [10 20 30] |
| A full drawer is split | card 40 does not fit, so the middle card, 20, goes up, and each half gets its own drawer |
| The catalogue grows at the top | 50: ([10] 20 [30 40 50]) |
| Finding a card | contains(70) = true after opening 3 drawers |
| Cards taken out | without 90: (([10] 20 [30]) 40 ([50] 60 [70] 80 [100])) |
| Any key with an order | GenericBTree&lt;Book>, ordered by number: 510 Counting, 641 Soups, 790 Chess, 813 Emma |
| Good days and bad days | 1,000 cards that arrived in order, up to 3 in a drawer: best 1, average 8.0, worst 9 drawers opened |

- **[The story, step by step](docs/b-tree-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `height` | The number of rows, the same on every way down. O(log n). |
| `contains` | Is the key in the tree? O(log n) keys compared, in at most one node of each row. |
| `insert` | Insertion: always into the lowest row, and full nodes on the way there are split. O(log n) nodes. |
| `remove` | Removal: always from the lowest row. A key higher up is replaced by the next smaller or larger one, which is then removed instead. Nodes on the way that hold the fewest keys allowed get one more first. O(log n) nodes. |
| `toString` | Every key in order: what is below on the left of each key, then the key itself. O(n). |
| `placeOf` | The place of the first key that is not smaller than the one sought, by halving. O(log most). |

The demo measures it, and prints:

```text
1,000 cards that arrived in order, up to 3 in a drawer: best 1, average 8.0, worst 9 drawers opened
cards compared: best 3, average 13.5, worst 19
1,000 cards that arrived in order, up to 99 in a drawer: best 1, average 2.0, worst 2 drawers opened
cards compared: best 5, average 12.0, worst 13
contains, insert and remove: best O(1), average and worst O(log n), whatever order the cards arrive in
space: O(n), and every drawer but the top one is always about half full or more
```

## The operations in code

### `height`

```java
/** The number of rows, the same on every way down. O(log n). */
public int height() {
    int rows = 1;
    for (Node<K> node = root; !node.leaf; node = node.below[0]) {
        rows++;
    }
    return rows;
}
```

From [GenericBTree.java](src/main/java/com/jk/explore/btreegeneric/GenericBTree.java).

### `contains`

```java
/** Is the key in the tree? O(log n) keys compared, in at most one node of each row. */
public boolean contains(K key) {
    Node<K> node = root;
    while (true) {
        steps.open();
        int i = placeOf(node, key);
        if (isAt(node, i, key)) {
            return true;
        }
        if (node.leaf) {
            return false;
        }
        node = node.below[i];
    }
}
```

From [GenericBTree.java](src/main/java/com/jk/explore/btreegeneric/GenericBTree.java).

### `insert`

```java
/** Insertion: always into the lowest row, and full nodes on the way there are split. O(log n) nodes. @return false if the key was there */
public boolean insert(K key) {
    if (root.count == most) {               // the only way the tree gets a new row
        Node<K> top = new Node<>(most, false);
        top.below[0] = root;
        root = top;
        split(root, 0);
    }
    Node<K> node = root;
    while (true) {
        int i = placeOf(node, key);
        if (isAt(node, i, key)) {
            return false;
        }
        if (node.leaf) {
            node.insertKey(i, key);
            size++;
            return true;
        }
        if (node.below[i].count == most) {
            split(node, i);                 // a new key is now at place i: look at this node again
        } else {
            node = node.below[i];
        }
    }
}
```

From [GenericBTree.java](src/main/java/com/jk/explore/btreegeneric/GenericBTree.java).

### `remove`

```java
/**
 * Removal: always from the lowest row. A key higher up is replaced by the next smaller or larger one,
 * which is then removed instead. Nodes on the way that hold the fewest keys allowed get one more
 * first. O(log n) nodes. @return false if the key was not there
 */
public boolean remove(K key) {
    boolean removed = removeFromRoot(key);
    if (root.count == 0 && !root.leaf) {
        root = root.below[0];               // the only way the tree loses a row
    }
    return removed;
}
```

From [GenericBTree.java](src/main/java/com/jk/explore/btreegeneric/GenericBTree.java).

### `toString`

```java
/** Every key in order: what is below on the left of each key, then the key itself. O(n). */
@Override
public String toString() {
    StringBuilder out = new StringBuilder();
    @SuppressWarnings("unchecked")
    Node<K>[] path = (Node<K>[]) new Node<?>[height()];
    int[] next = new int[path.length];      // the next key to write in each node of the path
    int row = 0;
    path[0] = root;
    while (row >= 0) {
        Node<K> node = path[row];
        if (!node.leaf) {                   // down on the left of the next key, as far as possible
            path[++row] = node.below[next[row - 1]];
            next[row] = 0;
            continue;
        }
        for (int i = 0; i < node.count; i++) {
            write(out, node.key(i));
        }
        row--;
        while (row >= 0 && next[row] == path[row].count) {
            row--;                          // this node is finished
        }
        if (row >= 0) {
            write(out, path[row].key(next[row]++));
        }
    }
    return out.toString();
}
```

From [GenericBTree.java](src/main/java/com/jk/explore/btreegeneric/GenericBTree.java).

### `placeOf`

```java
/** The place of the first key that is not smaller than the one sought, by halving. O(log most). */
private int placeOf(Node<K> node, K key) {
    int from = 0;
    int to = node.count;
    while (from < to) {
        int middle = (from + to) / 2;
        if (compare(node.key(middle), key) < 0) {
            from = middle + 1;
        } else {
            to = middle;
        }
    }
    return from;
}
```

From [GenericBTree.java](src/main/java/com/jk/explore/btreegeneric/GenericBTree.java).

### The functions they use

```java
/** @param most the most keys in one node: an odd number, 3 or more */
public GenericBTree(int most) {
    if (most < 3 || most % 2 == 0) {
        throw new IllegalArgumentException("a node must hold an odd number of keys, 3 or more, not " + most);
    }
    this.most = most;
    this.fewest = most / 2;
    this.root = new Node<>(most, true);
}
```

```java
/** Splits the full node at place i below another: its larger half moves to a new node, and its middle key goes up. */
private void split(Node<K> above, int i) {
    Node<K> full = above.below[i];
    Node<K> right = new Node<>(most, full.leaf);
    for (int j = 0; j < fewest; j++) {
        right.keys[j] = full.keys[fewest + 1 + j];
    }
    for (int j = 0; !full.leaf && j <= fewest; j++) {
        right.below[j] = full.below[fewest + 1 + j];
        full.below[fewest + 1 + j] = null;
    }
    right.count = fewest;
    full.count = fewest;
    above.insertKey(i, full.key(fewest));
    above.insertBelow(i + 1, right);
}
```

```java
/** Joins the nodes on both sides of key i, with that key between them. Both hold the fewest keys allowed. */
private void join(Node<K> above, int i) {
    Node<K> left = above.below[i];
    Node<K> right = above.below[i + 1];
    left.keys[left.count++] = above.removeKey(i);
    above.removeBelow(i + 1);
    for (int j = 0; j < right.count; j++) {
        left.keys[left.count + j] = right.keys[j];
    }
    for (int j = 0; !left.leaf && j <= right.count; j++) {
        left.below[left.count + j] = right.below[j];
    }
    left.count += right.count;
}
```

```java
/** Gives the node at place i one more key: from a neighbour if one has a key to spare, or else by joining two nodes. */
private void refill(Node<K> above, int i) {
    Node<K> node = above.below[i];
    if (i > 0 && above.below[i - 1].count > fewest) {
        Node<K> left = above.below[i - 1];
        node.insertKey(0, above.key(i - 1));
        above.keys[i - 1] = left.removeKey(left.count - 1);
        if (!node.leaf) {
            node.insertBelow(0, left.below[left.count + 1]);
            left.below[left.count + 1] = null;
        }
    } else if (i < above.count && above.below[i + 1].count > fewest) {
        Node<K> right = above.below[i + 1];
        node.insertKey(node.count, above.key(i));
        above.keys[i] = right.removeKey(0);
        if (!node.leaf) {
            node.below[node.count] = right.removeBelow(0);
        }
    } else {
        join(above, i < above.count ? i : i - 1);
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [Book.java](src/main/java/com/jk/explore/btreegeneric/Book.java) | A book's number and title: a type of our own, ordered by the number. |
| [Costs.java](src/main/java/com/jk/explore/btreegeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericBTree.java](src/main/java/com/jk/explore/btreegeneric/GenericBTree.java) | A B-tree: a search tree whose nodes hold many keys each, like the drawers of a library catalogue. |
| [GenericBTreeDemo.java](src/main/java/com/jk/explore/btreegeneric/GenericBTreeDemo.java) | Follows a library catalogue: cards in drawers, and as few drawers to open as possible. |
| [Lines.java](src/main/java/com/jk/explore/btreegeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/btreegeneric/Node.java) | A node of the tree, which is a drawer with several keys in order, and a node below on each side of every key. |
| [StepCounter.java](src/main/java/com/jk/explore/btreegeneric/StepCounter.java) | Counts what a tree operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/btreegeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericBTreeTest.java](src/test/java/com/jk/explore/btreegeneric/GenericBTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [07-b-tree-v1](../07-b-tree-v1) | with loops, for one type of element |
| [07-b-tree-v2](../07-b-tree-v2) | recursively, for one type of element |
| **07-b-tree-v3** | with loops, for any type of element (this project) |
| [07-b-tree-v4](../07-b-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [Treap](../../trees/06-treap-v1) · Next: [B+ Tree](../../trees/08-b-plus-tree-v1) · [All projects](../../index.md)

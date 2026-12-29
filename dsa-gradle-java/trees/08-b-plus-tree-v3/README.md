# B+ Tree in Java

**A bank's payments by day: every payment lies in the lowest row, and each page leads on to the next one.**

![B+ Tree](docs/images/structure.svg)

A B+ tree: a B-tree that keeps all its entries in the lowest row, where every page points to the next.

The pages above hold only signposts: keys that say which page to open. To read everything between two keys, go down once to the first, and then simply read on from page to page. A B-tree would have to climb up and down between its rows for that.

A full page is split in two. When it is one of the lowest, a copy of the first key of its right half goes up as a signpost, and the entry itself stays below.

Written with loops. A page is made ready before going down into it, so nothing has to be put right on the way back.

## The example

Bank transactions between two dates, read in order. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Everything from this day to that day | a bank keeps every payment under its day of the year, 1 to 365 |
| Pages, and signposts to pages | our pages are small, with room for 3 payments: [5 12 20] |
| More payments | (([5] 12 [12]) 20 ([20] 33 [33]) 36 ([36] 41 [41] 48 [48] 54 [54 64 70])) |
| One day | get(41) = train, after opening 3 pages, one in each row |
| From day 30 to day 60 | 33 bread, 36 rent, 41 train, 48 lamp, 54 soap |
| A payment taken back | without 36: (([5] 12 [12]) 20 ([20] 33 [33]) 36 ([41] 48 [48] 54 [54 64 70])) |
| Any key with an order, and any value | GenericBPlusTree&lt;Day, Integer>: 2 payments in March, 760 in total |
| Good days and bad days | 1,000 payments, up to 99 on a page, finding one: best 2, average 2.0, worst 2 pages opened |

- **[The story, step by step](docs/b-plus-tree-v3-explained.md)**, with a picture for each step and what the demo prints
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
| `get` | The value that belongs to a key, or null. O(log n): always one page in each row. |
| `range` | Shows a visitor every entry from one key to another, both included, in order. O(log n) to find the first, and then one page after another. |
| `put` | Stores a value under a key, in place of the one it had. Full pages on the way are split. O(log n) pages. |
| `remove` | Removal, from the lowest row. A signpost with the same key may stay: it still points the right way. Pages on the way that hold the fewest keys allowed get one more first. O(log n) pages. |

The demo measures it, and prints:

```text
1,000 payments, up to 99 on a page, finding one: best 2, average 2.0, worst 2 pages opened
get, put and remove: O(log n) in every case, since the entries are always in the lowest row
a range of m entries: O(log n + m)
space: O(n) for the entries, and a few signposts more
```

## The operations in code

### `height`

```java
/** The number of rows, the same on every way down. O(log n). */
public int height() {
    int rows = 1;
    for (Node<K, V> node = root; !node.leaf; node = node.below[0]) {
        rows++;
    }
    return rows;
}
```

From [GenericBPlusTree.java](src/main/java/com/jk/explore/bplustreegeneric/GenericBPlusTree.java).

### `get`

```java
/** The value that belongs to a key, or null. O(log n): always one page in each row. */
public V get(K key) {
    Node<K, V> leaf = leafFor(key);
    int i = placeOf(leaf, key);
    return isAt(leaf, i, key) ? leaf.value(i) : null;
}
```

From [GenericBPlusTree.java](src/main/java/com/jk/explore/bplustreegeneric/GenericBPlusTree.java).

### `range`

```java
/**
 * Shows a visitor every entry from one key to another, both included, in order. O(log n) to find the
 * first, and then one page after another. @return the number of entries
 */
public int range(K from, K to, Visitor<K, V> visitor) {
    int found = 0;
    Node<K, V> leaf = leafFor(from);
    int i = placeOf(leaf, from);
    while (true) {
        if (i == leaf.count) {              // this page is finished: on to the next
            leaf = leaf.next;
            i = 0;
            if (leaf == null) {
                return found;
            }
            steps.open();
        }
        if (leaf.count == 0 || compare(leaf.key(i), to) > 0) {
            return found;
        }
        visitor.visit(leaf.key(i), leaf.value(i));
        found++;
        i++;
    }
}
```

From [GenericBPlusTree.java](src/main/java/com/jk/explore/bplustreegeneric/GenericBPlusTree.java).

### `put`

```java
/** Stores a value under a key, in place of the one it had. Full pages on the way are split. O(log n) pages. @return the old value, or null */
public V put(K key, V value) {
    if (root.count == most) {               // the only way the tree gets a new row
        Node<K, V> top = new Node<>(most, false);
        top.below[0] = root;
        root = top;
        split(root, 0);
    }
    Node<K, V> node = root;
    while (!node.leaf) {
        int i = wayFor(node, key);
        if (node.below[i].count == most) {
            split(node, i);
            i = wayFor(node, key);          // there is one signpost more now
        }
        node = node.below[i];
    }
    int i = placeOf(node, key);
    if (isAt(node, i, key)) {
        V old = node.value(i);
        node.values[i] = value;
        return old;
    }
    node.insertEntry(i, key, value);
    size++;
    return null;
}
```

From [GenericBPlusTree.java](src/main/java/com/jk/explore/bplustreegeneric/GenericBPlusTree.java).

### `remove`

```java
/**
 * Removal, from the lowest row. A signpost with the same key may stay: it still points the right way.
 * Pages on the way that hold the fewest keys allowed get one more first. O(log n) pages.
 * @return the value removed, or null
 */
public V remove(K key) {
    Node<K, V> node = root;
    while (!node.leaf) {
        int i = wayFor(node, key);
        if (node.below[i].count == fewest) {
            refill(node, i);
            i = wayFor(node, key);          // the signposts may have changed
        }
        node = node.below[i];
    }
    if (root.count == 0 && !root.leaf) {
        root = root.below[0];               // the only way the tree loses a row
    }
    int i = placeOf(node, key);
    if (!isAt(node, i, key)) {
        return null;
    }
    V removed = node.value(i);
    node.removeKey(i);
    size--;
    return removed;
}
```

From [GenericBPlusTree.java](src/main/java/com/jk/explore/bplustreegeneric/GenericBPlusTree.java).

### The functions they use

```java
/** @param most the most keys on one page: an odd number, 3 or more */
public GenericBPlusTree(int most) {
    if (most < 3 || most % 2 == 0) {
        throw new IllegalArgumentException("a page must hold an odd number of keys, 3 or more, not " + most);
    }
    this.most = most;
    this.fewest = most / 2;
    this.root = new Node<>(most, true);
}
```

```java
/** On a leaf: the place of the first key that is not smaller than the one sought, by halving. */
private int placeOf(Node<K, V> leaf, K key) {
    int from = 0;
    int to = leaf.count;
    while (from < to) {
        int middle = (from + to) / 2;
        if (compare(leaf.key(middle), key) < 0) {
            from = middle + 1;
        } else {
            to = middle;
        }
    }
    return from;
}
```

```java
/** On a page of signposts: which page to open for a key. It is right of every signpost that is not larger. */
private int wayFor(Node<K, V> node, K key) {
    int from = 0;
    int to = node.count;
    while (from < to) {
        int middle = (from + to) / 2;
        if (compare(node.key(middle), key) <= 0) {
            from = middle + 1;
        } else {
            to = middle;
        }
    }
    return from;
}
```

```java
/** Splits the full page at place i below another. */
private void split(Node<K, V> above, int i) {
    Node<K, V> left = above.below[i];
    Node<K, V> right = new Node<>(most, left.leaf);
    int start = left.leaf ? fewest : fewest + 1;    // a signpost in the middle moves up; an entry is copied
    for (int j = start; j < most; j++) {
        right.keys[j - start] = left.keys[j];
        if (left.leaf) {
            right.values[j - start] = left.values[j];
            left.values[j] = null;
        }
    }
    for (int j = start; !left.leaf && j <= most; j++) {
        right.below[j - start] = left.below[j];
        left.below[j] = null;
    }
    right.count = most - start;
    above.insertSign(i, left.key(fewest), right);
    left.count = fewest;
    if (left.leaf) {
        right.next = left.next;
        left.next = right;
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/bplustreegeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Day.java](src/main/java/com/jk/explore/bplustreegeneric/Day.java) | A day of the year: a type of our own, ordered by month and then by day. |
| [GenericBPlusTree.java](src/main/java/com/jk/explore/bplustreegeneric/GenericBPlusTree.java) | A B+ tree: a B-tree that keeps all its entries in the lowest row, where every page points to the next. |
| [GenericBPlusTreeDemo.java](src/main/java/com/jk/explore/bplustreegeneric/GenericBPlusTreeDemo.java) | Follows a bank that is asked for every payment between two days of the year. |
| [Lines.java](src/main/java/com/jk/explore/bplustreegeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/bplustreegeneric/Node.java) | A page of the tree: entries in order with a pointer to the next page, or in the higher rows, signposts to pages. |
| [StepCounter.java](src/main/java/com/jk/explore/bplustreegeneric/StepCounter.java) | Counts what a tree operation costs, so the demo prints real numbers instead of claims. |
| [Visitor.java](src/main/java/com/jk/explore/bplustreegeneric/Visitor.java) | Is shown the entries of a range, one after another. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/bplustreegeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericBPlusTreeTest.java](src/test/java/com/jk/explore/bplustreegeneric/GenericBPlusTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [08-b-plus-tree-v1](../08-b-plus-tree-v1) | with loops, for one type of element |
| [08-b-plus-tree-v2](../08-b-plus-tree-v2) | recursively, for one type of element |
| **08-b-plus-tree-v3** | with loops, for any type of element (this project) |
| [08-b-plus-tree-v4](../08-b-plus-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [B-Tree](../../trees/07-b-tree-v1) · Next: [Trie](../../trees/09-trie-v1) · [All projects](../../index.md)

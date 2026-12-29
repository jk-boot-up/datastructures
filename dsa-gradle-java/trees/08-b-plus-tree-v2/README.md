# B+ Tree in Java

**A bank's payments by day: every payment lies in the lowest row, and each page leads on to the next one.**

![B+ Tree](docs/images/structure.svg)

A B+ tree: a B-tree that keeps all its entries in the lowest row, where every page points to the next.

The pages above hold only signposts: keys that say which page to open. To read everything between two keys, go down once to the first, and then simply read on from page to page. A B-tree would have to climb up and down between its rows for that.

A full page is split in two. When it is one of the lowest, a copy of the first key of its right half goes up as a signpost, and the entry itself stays below.

Going down is written recursively, with one call for each row. Reading along the lowest row is a loop even here, because a call for every page would need a call stack as long as the range.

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
| Good days and bad days | 1,000 payments, up to 99 on a page, finding one: best 2, average 2.0, worst 2 pages opened |

- **[The story, step by step](docs/b-plus-tree-v2-explained.md)**, with a picture for each step and what the demo prints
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

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `height`

```java
/** The number of rows, the same on every way down. O(log n). */
public int height() {
    int rows = 1;
    for (Node node = root; !node.leaf; node = node.below[0]) {
        rows++;
    }
    return rows;
}
```

From [RecursiveBPlusTree.java](src/main/java/com/jk/explore/bplustreerecursive/RecursiveBPlusTree.java).

### `get`

```java
/** The value that belongs to a key, or null. O(log n): always one page in each row. */
public String get(int key) {
    Node leaf = leafFor(root, key);
    int i = placeOf(leaf, key);
    return isAt(leaf, i, key) ? leaf.value(i) : null;
}
```

From [RecursiveBPlusTree.java](src/main/java/com/jk/explore/bplustreerecursive/RecursiveBPlusTree.java).

### `range`

```java
/**
 * Shows a visitor every entry from one key to another, both included, in order. O(log n) to find the
 * first, and then one page after another. @return the number of entries
 */
public int range(int from, int to, Visitor visitor) {
    int found = 0;
    Node leaf = leafFor(root, from);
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

From [RecursiveBPlusTree.java](src/main/java/com/jk/explore/bplustreerecursive/RecursiveBPlusTree.java).

### `put`

```java
/** Stores a value under a key, in place of the one it had. Full pages on the way are split. O(log n) pages. @return the old value, or null */
public String put(int key, String value) {
    if (root.count == most) {               // the only way the tree gets a new row
        Node top = new Node(most, false);
        top.below[0] = root;
        root = top;
        split(root, 0);
    }
    return put(root, key, value);
}
```

From [RecursiveBPlusTree.java](src/main/java/com/jk/explore/bplustreerecursive/RecursiveBPlusTree.java).

### `remove`

```java
/**
 * Removal, from the lowest row. A signpost with the same key may stay: it still points the right way.
 * Pages on the way that hold the fewest keys allowed get one more first. O(log n) pages.
 * @return the value removed, or null
 */
public String remove(int key) {
    String removed = remove(root, key);
    if (root.count == 0 && !root.leaf) {
        root = root.below[0];               // the only way the tree loses a row
    }
    return removed;
}
```

From [RecursiveBPlusTree.java](src/main/java/com/jk/explore/bplustreerecursive/RecursiveBPlusTree.java).

### The functions they use

```java
/** Moves the keys from place i on, and on a leaf their values, to make a gap for one more. */
void makeRoom(int i) {
    for (int j = count; j > i; j--) {
        keys[j] = keys[j - 1];
        if (leaf) {
            values[j] = values[j - 1];
        }
    }
    count++;
}
```

```java
/** Puts a signpost at place i, and the page it points to on its right. */
void insertSign(int i, int key, Node right) {
    makeRoom(i);
    keys[i] = key;
    for (int j = count; j > i + 1; j--) {
        below[j] = below[j - 1];
    }
    below[i + 1] = right;
}
```

```java
/** Takes out key i, and on a leaf its value. */
void removeKey(int i) {
    count--;
    for (int j = i; j < count; j++) {
        keys[j] = keys[j + 1];
        if (leaf) {
            values[j] = values[j + 1];
        }
    }
    if (leaf) {
        values[count] = null;
    }
}
```

```java
/** @param most the most keys on one page: an odd number, 3 or more */
public RecursiveBPlusTree(int most) {
    if (most < 3 || most % 2 == 0) {
        throw new IllegalArgumentException("a page must hold an odd number of keys, 3 or more, not " + most);
    }
    this.most = most;
    this.fewest = most / 2;
    this.root = new Node(most, true);
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/bplustreerecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/bplustreerecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/bplustreerecursive/Node.java) | A page of the tree: entries in order with a pointer to the next page, or in the higher rows, signposts to pages. |
| [RecursiveBPlusTree.java](src/main/java/com/jk/explore/bplustreerecursive/RecursiveBPlusTree.java) | A B+ tree: a B-tree that keeps all its entries in the lowest row, where every page points to the next. |
| [RecursiveBPlusTreeDemo.java](src/main/java/com/jk/explore/bplustreerecursive/RecursiveBPlusTreeDemo.java) | Follows a bank that is asked for every payment between two days of the year. |
| [StepCounter.java](src/main/java/com/jk/explore/bplustreerecursive/StepCounter.java) | Counts what a tree operation costs, so the demo prints real numbers instead of claims. |
| [Visitor.java](src/main/java/com/jk/explore/bplustreerecursive/Visitor.java) | Is shown the entries of a range, one after another. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/bplustreerecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [RecursiveBPlusTreeTest.java](src/test/java/com/jk/explore/bplustreerecursive/RecursiveBPlusTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [08-b-plus-tree-v1](../08-b-plus-tree-v1) | with loops, for one type of element |
| **08-b-plus-tree-v2** | recursively, for one type of element (this project) |
| [08-b-plus-tree-v3](../08-b-plus-tree-v3) | with loops, for any type of element |
| [08-b-plus-tree-v4](../08-b-plus-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [B-Tree](../../trees/07-b-tree-v1) · Next: [Trie](../../trees/09-trie-v1) · [All projects](../../index.md)

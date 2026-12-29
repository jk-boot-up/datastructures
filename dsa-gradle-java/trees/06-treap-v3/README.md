# Treap in Java

**Tickets come in order, which is bad for a search tree, so each ticket draws a random number that decides its height.**

![Treap](docs/images/structure.svg)

A treap: a search tree from left to right, and a heap from top to bottom. The name joins the two words.

Every key draws a random number when it arrives. Smaller keys are to the left and larger to the right, as in any search tree, and a node with a higher number is above one with a lower number. Those two rules leave only one possible shape, the one a plain search tree would have if the keys had arrived in the order of their numbers. That is a random order, so the tree is low, about 2 x ln(n) steps for a search on average, whatever order the keys really arrived in.

Insertion splits a part in two, the smaller and the larger keys, and removal merges two parts. Both are written with a loop that goes down once.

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
| Any key with an order | GenericTreap&lt;Ticket>, ordered by number: 10 Ben, 11 Cat, 12 Ann |
| Good days and bad days | 1,000 tickets that arrived in a mixed order: best 1, average 12.1, worst 24 comparisons |

- **[The story, step by step](docs/treap-v3-explained.md)**, with a picture for each step and what the demo prints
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

## The operations in code

### `contains`

```java
/** Is the key in the treap? Best O(1), average O(log n), worst O(n), which takes very unlucky draws. */
public boolean contains(K key) {
    Node<K> node = root;
    while (node != null) {
        int c = compare(key, node.key);
        if (c == 0) {
            return true;
        }
        node = c < 0 ? node.left : node.right;
    }
    return false;
}
```

From [GenericTreap.java](src/main/java/com/jk/explore/treapgeneric/GenericTreap.java).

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

From [GenericTreap.java](src/main/java/com/jk/explore/treapgeneric/GenericTreap.java).

### `remove`

```java
/** Removal: the two sides of the node are merged, and take its place. Average O(log n), worst O(n). @return false if the key was not there */
public boolean remove(K key) {
    Node<K> above = null;
    Node<K> node = root;
    boolean left = false;
    while (node != null) {
        int c = compare(key, node.key);
        if (c == 0) {
            break;
        }
        above = node;
        left = c < 0;
        node = left ? node.left : node.right;
    }
    if (node == null) {
        return false;
    }
    merge(above, left, node.left, node.right);
    size--;
    return true;
}
```

From [GenericTreap.java](src/main/java/com/jk/explore/treapgeneric/GenericTreap.java).

### `toString`

```java
/** Every key in order, by an in-order walk. O(n). */
@Override
public String toString() {
    StringBuilder out = new StringBuilder();
    // While a node has a left side, that side's largest node is made to point back at it. The walk
    // comes back along that pointer and takes it away again, so it needs no stack.
    Node<K> node = root;
    while (node != null) {
        if (node.left != null) {
            Node<K> back = node.left;
            while (back.right != null && back.right != node) {
                back = back.right;
            }
            if (back.right == null) {
                back.right = node;
                node = node.left;
                continue;
            }
            back.right = null;
        }
        out.append(out.length() > 0 ? ", " : "").append(node.key);
        node = node.right;
    }
    return out.toString();
}
```

From [GenericTreap.java](src/main/java/com/jk/explore/treapgeneric/GenericTreap.java).

### The functions they use

```java
/** Insertion, with a number that the caller has drawn. */
public boolean insert(K key, int draw) {
    if (contains(key)) {
        return false;
    }
    Node<K> fresh = new Node<>(key, draw);
    Node<K> above = null;
    Node<K> node = root;
    boolean left = false;
    while (node != null && node.draw >= draw) {     // these stay above the new node
        above = node;
        left = compare(key, node.key) < 0;
        node = left ? node.left : node.right;
    }
    split(node, fresh);
    hang(above, left, fresh);
    size++;
    return true;
}
```

```java
/** Hangs a part below a node, or makes it the whole treap when there is no node above. */
private void hang(Node<K> above, boolean left, Node<K> part) {
    if (above == null) {
        root = part;
    } else if (left) {
        above.left = part;
    } else {
        above.right = part;
    }
}
```

```java
/** Splits a part: the keys smaller than the new node's go on its left, and the larger on its right. */
private void split(Node<K> part, Node<K> fresh) {
    Node<K> lastSmaller = fresh;
    Node<K> lastLarger = fresh;
    Node<K> node = part;
    while (node != null) {
        if (compare(fresh.key, node.key) > 0) {     // the node and its left side are smaller
            hang(lastSmaller, lastSmaller == fresh, node);
            lastSmaller = node;
            node = node.right;
        } else {
            hang(lastLarger, lastLarger != fresh, node);
            lastLarger = node;
            node = node.left;
        }
    }
    hang(lastSmaller, lastSmaller == fresh, null);
    hang(lastLarger, lastLarger != fresh, null);
}
```

```java
/** Merges two parts below a node, where every key of the first is smaller than every key of the second. */
private void merge(Node<K> top, boolean onLeft, Node<K> first, Node<K> second) {
    Node<K> above = top;
    boolean left = onLeft;
    Node<K> smaller = first;
    Node<K> larger = second;
    while (smaller != null && larger != null) {
        if (smaller.draw > larger.draw) {
            hang(above, left, smaller);
            above = smaller;
            left = false;
            smaller = smaller.right;
        } else {
            hang(above, left, larger);
            above = larger;
            left = true;
            larger = larger.left;
        }
    }
    hang(above, left, smaller == null ? larger : smaller);
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/treapgeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericTreap.java](src/main/java/com/jk/explore/treapgeneric/GenericTreap.java) | A treap: a search tree from left to right, and a heap from top to bottom. |
| [GenericTreapDemo.java](src/main/java/com/jk/explore/treapgeneric/GenericTreapDemo.java) | Follows a ticket office whose tickets come in order, and the random numbers that keep its tree low. |
| [Lines.java](src/main/java/com/jk/explore/treapgeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/treapgeneric/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/treapgeneric/Node.java) | A node of the treap: a key, the number it drew, and the two sides. |
| [StepCounter.java](src/main/java/com/jk/explore/treapgeneric/StepCounter.java) | Counts what a treap operation costs, so the demo prints real numbers instead of claims. |
| [Ticket.java](src/main/java/com/jk/explore/treapgeneric/Ticket.java) | A ticket and who holds it: a type of our own, ordered by the number on the ticket. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/treapgeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericTreapTest.java](src/test/java/com/jk/explore/treapgeneric/GenericTreapTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [06-treap-v1](../06-treap-v1) | with loops, for one type of element |
| [06-treap-v2](../06-treap-v2) | recursively, for one type of element |
| **06-treap-v3** | with loops, for any type of element (this project) |
| [06-treap-v4](../06-treap-v4) | recursively, for any type of element |

---

Trees. Before this: [Splay Tree](../../trees/05-splay-tree-v1) · Next: [B-Tree](../../trees/07-b-tree-v1) · [All projects](../../index.md)

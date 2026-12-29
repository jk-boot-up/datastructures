# Skip List in Java

**A railway line with express trains above it: ride the fastest one as far as you can, then change to a slower one.**

![Skip List](docs/images/structure.svg)

A skip list: a sorted linked list with extra levels of forward pointers that skip over many nodes.

Every node is on level 1, the ordinary sorted list. About half are also on level 2, a quarter on level 3, and so on: a coin decides. A search starts on the highest level, moves forward while the next key is smaller than the key sought, then drops one level, and repeats. That takes about log2(n) steps on average, and n in the worst case, when the coin is unlucky.

The search is written recursively, and each call makes one move: forward to the next node, or down one level. Insertion and deletion change a level's pointers around the same recursion.

## The example

A train line with stopping and express services. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A train that stops everywhere | 16 stations in order of kilometre, in one sorted linked list |
| Express lines above it | level 4: Hailey Pinner |
| Ride the express, then change | find km 57: Marden after 3 steps, 6 calls deep: each call is one move, forward or down |
| A station opens, and one closes | insert Quarry at km 50: the coin puts it on 1 level, 2 pointers set |
| Any key that has an order | GenericRecursiveSkipList&lt;String, Integer>, from a name to its kilometre: Marden is at 57 |
| An unlucky coin | every toss is tails, so there is 1 level and no express: 13 steps to Marden again |
| Good days and bad days | find among 1,000: best 1, average 9.7, worst 24 steps, on 11 levels |

- **[The story, step by step](docs/skip-list-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `find` | Search: the value stored for `key`, or null. Best O(1), average O(log n), worst O(n). |
| `insert` | Insertion: the coin decides how many levels the node is on. Average O(log n), worst O(n). |
| `remove` | Deletion: unlinks the node from every level it is on. Average O(log n), worst O(n). |

The demo measures it, and prints:

```text
find among 1,000: best 1, average 9.7, worst 24 steps, on 11 levels
one sorted linked list: best 1, average 500.5, worst 1,000 steps
find, insert and remove: O(log n) on average, O(n) if every toss is tails, which hardly ever happens
call stack: at most 34 calls deep, one for each move; the loop needs O(1)
space: 2,031 forward pointers for 1,000 stations, about 2 each: O(n)
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `find`

```java
/** Search: the value stored for {@code key}, or null. Best O(1), average O(log n), worst O(n). */
public V find(K key) {
    Node<K, V> found = find(head, level - 1, key);
    steps.step();
    return holds(found, key) ? found.value : null;
}
```

From [GenericRecursiveSkipList.java](src/main/java/com/jk/explore/skiplistgenericrecursive/GenericRecursiveSkipList.java).

### `insert`

```java
/** Insertion: the coin decides how many levels the node is on. Average O(log n), worst O(n). @return its levels */
public int insert(K key, V value) {
    return insertWithLevel(key, value, tossForLevel());
}
```

From [GenericRecursiveSkipList.java](src/main/java/com/jk/explore/skiplistgenericrecursive/GenericRecursiveSkipList.java).

### `remove`

```java
/** Deletion: unlinks the node from every level it is on. Average O(log n), worst O(n). @return true if it was there */
public boolean remove(K key) {
    boolean removed = remove(head, level - 1, key);
    while (level > 1 && head.forward[level - 1] == null) {
        level--;
    }
    if (removed) {
        size--;
    }
    return removed;
}
```

From [GenericRecursiveSkipList.java](src/main/java/com/jk/explore/skiplistgenericrecursive/GenericRecursiveSkipList.java).

### The functions they use

```java
/** One toss: true for heads. */
public boolean heads() {
    if (alwaysTails) {
        return false;
    }
    state ^= state << 13;       // xorshift: scramble the bits three ways
    state ^= state >>> 17;
    state ^= state << 5;
    return (state & 1) == 1;
}
```

```java
/**
 * Insertion with a chosen number of levels, used to draw a perfectly regular list. On each of its
 * levels the new node is linked in after the last node whose key is smaller.
 *
 * @throws IllegalArgumentException when the key is already there
 */
public int insertWithLevel(K key, V value, int height) {
    int top = height > level ? height : level;
    Node<K, V> node = new Node<>(key, value, height);
    insert(head, top - 1, node);
    level = top;
    size++;
    return height;
}
```

```java
/** The total number of forward pointers in all nodes: the memory the extra levels cost. */
public int pointers() {
    int n = 0;
    for (Node<K, V> x = head.forward[0]; x != null; x = x.forward[0]) {
        n += x.forward.length;
    }
    return n;
}
```

```java
/** One line per level, top first, listing the values on that level. */
public String describe() {
    StringBuilder s = new StringBuilder();
    for (int i = level - 1; i >= 0; i--) {
        s.append("level ").append(i + 1).append(':');
        for (Node<K, V> x = head.forward[i]; x != null; x = x.forward[i]) {
            s.append(' ').append(x.value);
        }
        s.append(i > 0 ? "\n" : "");
    }
    return s.toString();
}
```

## The files

| File | What is in it |
| --- | --- |
| [Coin.java](src/main/java/com/jk/explore/skiplistgenericrecursive/Coin.java) | A coin to toss when deciding how many levels a new node is on: heads, one level more; tails, stop. |
| [Costs.java](src/main/java/com/jk/explore/skiplistgenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveSkipList.java](src/main/java/com/jk/explore/skiplistgenericrecursive/GenericRecursiveSkipList.java) | A skip list: a sorted linked list with extra levels of forward pointers that skip over many nodes. |
| [GenericRecursiveSkipListDemo.java](src/main/java/com/jk/explore/skiplistgenericrecursive/GenericRecursiveSkipListDemo.java) | Follows a train line whose express trains skip most stations, and what that does for a search. |
| [Lines.java](src/main/java/com/jk/explore/skiplistgenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/skiplistgenericrecursive/Node.java) | A node: a key, its value, and one forward pointer for each level the node is on. |
| [Station.java](src/main/java/com/jk/explore/skiplistgenericrecursive/Station.java) | A station on the line: a type of our own, to show that the values can be any type of object. |
| [StepCounter.java](src/main/java/com/jk/explore/skiplistgenericrecursive/StepCounter.java) | Counts what a skip list operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/skiplistgenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveSkipListTest.java](src/test/java/com/jk/explore/skiplistgenericrecursive/GenericRecursiveSkipListTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-skip-list-v1](../04-skip-list-v1) | with loops, for one type of element |
| [04-skip-list-v2](../04-skip-list-v2) | recursively, for one type of element |
| [04-skip-list-v3](../04-skip-list-v3) | with loops, for any type of element |
| **04-skip-list-v4** | recursively, for any type of element (this project) |

---

Linked lists. Before this: [Circular Linked List](../../linked-lists/03-circular-linked-list-v1) · Next: [Stack](../../stacks-and-queues/01-stack-v1) · [All projects](../../index.md)

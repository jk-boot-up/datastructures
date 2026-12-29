# Hash Table with Separate Chaining in Java

**A library where a small sum with the letters of the title names the shelf, so nobody has to search.**

![Hash Table with Separate Chaining](docs/images/structure.svg)

A hash table with separate chaining: an array of linked lists, and a sum that says which list a key is in.

The hash function turns a key into a number, and the remainder after dividing by the number of buckets gives the bucket. Keys that land in the same bucket share a chain, which is searched one node at a time. When there are more than 3 entries for every 4 buckets the table doubles, so the chains stay short: O(1) on average. If every key landed in one bucket it would be one long list: O(n).

Chains are walked recursively: look at one node, then call the same method for the rest.

## The example

A library's shelves, one shelf per first letter. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Looking along every shelf | 1,000 books in the order they arrived: finding one takes 500.5 comparisons on average |
| A sum that names the shelf | "Emma": E is 69, m is 109, m is 109, a is 97 |
| Two books, one shelf | Ivanhoe gives shelf 4 too, so the two make a chain: Ivanhoe -> Emma |
| More shelves | a seventh book would be more than 3 for every 4 shelves, so there are now 16 shelves |
| Changed and taken away | put(Emma, Jane Austen) replaces Austen, and there are still 7 books |
| Any key with a hash code | GenericRecursiveChainedHashTable&lt;Edition, String>: where is the 1815 Emma? basement |
| Good days and bad days | get among 1,000 ordinary titles: best 1, average 1.4, worst 3 comparisons |

- **[The story, step by step](docs/hash-table-separate-chaining-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `get` | Search: the value for `key`, or null. Best and average O(1), worst O(n). |
| `put` | Insertion, or replacement when the key is there. Average O(1), worst O(n). |
| `remove` | Deletion. Average O(1), worst O(n). |
| `grow` | Doubles the number of buckets. Every key's bucket is worked out again, so every node may move. O(n). |

The demo measures it, and prints:

```text
get among 1,000 ordinary titles: best 1, average 1.4, worst 3 comparisons
get among 1,024 titles chosen to have one hash: best 1, average 512.5, worst 1,024 comparisons
get, put and remove: O(1) on average, O(n) at worst; a put that has to grow costs O(n), but rarely
space: O(n), with 2,048 shelves for 1,000 books
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `get`

```java
/** Search: the value for {@code key}, or null. Best and average O(1), worst O(n). */
public V get(K key) {
    Node<K, V> node = find(buckets[bucketOf(key)], key);
    return node == null ? null : node.value;
}
```

From [GenericRecursiveChainedHashTable.java](src/main/java/com/jk/explore/hashtableseparatechaininggenericrecursive/GenericRecursiveChainedHashTable.java).

### `put`

```java
/** Insertion, or replacement when the key is there. Average O(1), worst O(n). @return the old value, or null */
public V put(K key, V value) {
    Node<K, V> node = find(buckets[bucketOf(key)], key);
    if (node != null) {
        V old = node.value;
        node.value = value;
        return old;
    }
    if (4 * (size + 1) > 3 * buckets.length) {
        grow();
    }
    int b = bucketOf(key);
    buckets[b] = new Node<>(key, value, buckets[b]);     // the new node goes first in its chain
    size++;
    return null;
}
```

From [GenericRecursiveChainedHashTable.java](src/main/java/com/jk/explore/hashtableseparatechaininggenericrecursive/GenericRecursiveChainedHashTable.java).

### `remove`

```java
/** Deletion. Average O(1), worst O(n). @return the value that was there, or null */
public V remove(K key) {
    int b = bucketOf(key);
    Node<K, V> node = find(buckets[b], key);
    if (node == null) {
        return null;
    }
    buckets[b] = without(buckets[b], node);
    size--;
    return node.value;
}
```

From [GenericRecursiveChainedHashTable.java](src/main/java/com/jk/explore/hashtableseparatechaininggenericrecursive/GenericRecursiveChainedHashTable.java).

### `grow`

```java
/** Doubles the number of buckets. Every key's bucket is worked out again, so every node may move. O(n). */
private void grow() {
    Node<K, V>[] old = buckets;
    buckets = newBuckets(2 * old.length);
    for (int b = 0; b < old.length; b++) {
        moveChain(old[b]);
    }
}
```

From [GenericRecursiveChainedHashTable.java](src/main/java/com/jk/explore/hashtableseparatechaininggenericrecursive/GenericRecursiveChainedHashTable.java).

### The functions they use

```java
/** The number of nodes in the longest chain: the most comparisons any search can need. */
public int longestChain() {
    int longest = 0;
    for (int b = 0; b < buckets.length; b++) {
        int n = 0;
        for (Node<K, V> node = buckets[b]; node != null; node = node.next) {
            n++;
        }
        longest = n > longest ? n : longest;
    }
    return longest;
}
```

```java
/** The keys in one bucket, in chain order. */
public String chain(int bucket) {
    StringBuilder s = new StringBuilder();
    for (Node<K, V> node = buckets[bucket]; node != null; node = node.next) {
        s.append(s.length() > 0 ? " -> " : "").append(node.key);
    }
    return s.toString();
}
```

```java
/** The chain with one node left out: every node before it is linked to the shortened rest. */
private Node<K, V> without(Node<K, V> node, Node<K, V> gone) {
    steps.enter();
    Node<K, V> rest = node == gone ? node.next : node;
    if (node != gone) {
        node.next = without(node.next, gone);
    }
    steps.exit();
    return rest;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/hashtableseparatechaininggenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Edition.java](src/main/java/com/jk/explore/hashtableseparatechaininggenericrecursive/Edition.java) | One edition of a book: a key type of our own. |
| [GenericRecursiveChainedHashTable.java](src/main/java/com/jk/explore/hashtableseparatechaininggenericrecursive/GenericRecursiveChainedHashTable.java) | A hash table with separate chaining: an array of linked lists, and a sum that says which list a key is in. |
| [GenericRecursiveChainedHashTableDemo.java](src/main/java/com/jk/explore/hashtableseparatechaininggenericrecursive/GenericRecursiveChainedHashTableDemo.java) | Follows a small library that works out a book's shelf from its title instead of searching for it. |
| [Lines.java](src/main/java/com/jk/explore/hashtableseparatechaininggenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/hashtableseparatechaininggenericrecursive/Node.java) | One entry: a key, its value, and the next entry in the same chain. |
| [StepCounter.java](src/main/java/com/jk/explore/hashtableseparatechaininggenericrecursive/StepCounter.java) | Counts what a hash table operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/hashtableseparatechaininggenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveChainedHashTableTest.java](src/test/java/com/jk/explore/hashtableseparatechaininggenericrecursive/GenericRecursiveChainedHashTableTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-hash-table-separate-chaining-v1](../01-hash-table-separate-chaining-v1) | with loops, for one type of element |
| [01-hash-table-separate-chaining-v2](../01-hash-table-separate-chaining-v2) | recursively, for one type of element |
| [01-hash-table-separate-chaining-v3](../01-hash-table-separate-chaining-v3) | with loops, for any type of element |
| **01-hash-table-separate-chaining-v4** | recursively, for any type of element (this project) |

---

Hashing. Before this: [Deque](../../stacks-and-queues/04-deque-v1) · Next: [Hash Table with Open Addressing](../../hashing/02-hash-table-open-addressing-v1) · [All projects](../../index.md)

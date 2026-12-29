# Hash Table with Separate Chaining in Java

**A library where a small sum with the letters of the title names the shelf, so nobody has to search.**

![Hash Table with Separate Chaining](docs/images/structure.svg)

A hash table with separate chaining: an array of linked lists, and a sum that says which list a key is in.

The hash function turns a key into a number, and the remainder after dividing by the number of buckets gives the bucket. Keys that land in the same bucket share a chain, which is searched one node at a time. When there are more than 3 entries for every 4 buckets the table doubles, so the chains stay short: O(1) on average. If every key landed in one bucket it would be one long list: O(n).

## The example

A library's shelves, one shelf per first letter. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Looking along every shelf | 1,000 books in the order they arrived: finding one takes 500.5 comparisons on average |
| A sum that names the shelf | "Emma": E is 69, m is 109, m is 109, a is 97 |
| Two books, one shelf | Ivanhoe gives shelf 4 too, so the two make a chain: Ivanhoe -> Emma |
| More shelves | a seventh book would be more than 3 for every 4 shelves, so there are now 16 shelves |
| Changed and taken away | put(Emma, Jane Austen) replaces Austen, and there are still 7 books |
| Any key with a hash code | GenericChainedHashTable&lt;Edition, String>: where is the 1815 Emma? basement |
| Good days and bad days | get among 1,000 ordinary titles: best 1, average 1.4, worst 3 comparisons |

- **[The story, step by step](docs/hash-table-separate-chaining-v3-explained.md)**, with a picture for each step and what the demo prints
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

## The operations in code

### `get`

```java
/** Search: the value for {@code key}, or null. Best and average O(1), worst O(n). */
public V get(K key) {
    Node<K, V> node = find(key);
    return node == null ? null : node.value;
}
```

From [GenericChainedHashTable.java](src/main/java/com/jk/explore/hashtableseparatechaininggeneric/GenericChainedHashTable.java).

### `put`

```java
/** Insertion, or replacement when the key is there. Average O(1), worst O(n). @return the old value, or null */
public V put(K key, V value) {
    Node<K, V> node = find(key);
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

From [GenericChainedHashTable.java](src/main/java/com/jk/explore/hashtableseparatechaininggeneric/GenericChainedHashTable.java).

### `remove`

```java
/** Deletion. Average O(1), worst O(n). @return the value that was there, or null */
public V remove(K key) {
    int b = bucketOf(key);
    Node<K, V> before = null;
    for (Node<K, V> node = buckets[b]; node != null; node = node.next) {
        steps.compare();
        if (node.key.equals(key)) {
            if (before == null) {
                buckets[b] = node.next;
            } else {
                before.next = node.next;
            }
            size--;
            return node.value;
        }
        before = node;
    }
    return null;
}
```

From [GenericChainedHashTable.java](src/main/java/com/jk/explore/hashtableseparatechaininggeneric/GenericChainedHashTable.java).

### `grow`

```java
/** Doubles the number of buckets. Every key's bucket is worked out again, so every node may move. O(n). */
private void grow() {
    Node<K, V>[] old = buckets;
    buckets = newBuckets(2 * old.length);
    for (int b = 0; b < old.length; b++) {
        Node<K, V> node = old[b];
        while (node != null) {
            Node<K, V> next = node.next;
            move(node);
            node = next;
        }
    }
}
```

From [GenericChainedHashTable.java](src/main/java/com/jk/explore/hashtableseparatechaininggeneric/GenericChainedHashTable.java).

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

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/hashtableseparatechaininggeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Edition.java](src/main/java/com/jk/explore/hashtableseparatechaininggeneric/Edition.java) | One edition of a book: a key type of our own. |
| [GenericChainedHashTable.java](src/main/java/com/jk/explore/hashtableseparatechaininggeneric/GenericChainedHashTable.java) | A hash table with separate chaining: an array of linked lists, and a sum that says which list a key is in. |
| [GenericChainedHashTableDemo.java](src/main/java/com/jk/explore/hashtableseparatechaininggeneric/GenericChainedHashTableDemo.java) | Follows a small library that works out a book's shelf from its title instead of searching for it. |
| [Lines.java](src/main/java/com/jk/explore/hashtableseparatechaininggeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/hashtableseparatechaininggeneric/Node.java) | One entry: a key, its value, and the next entry in the same chain. |
| [StepCounter.java](src/main/java/com/jk/explore/hashtableseparatechaininggeneric/StepCounter.java) | Counts what a hash table operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/hashtableseparatechaininggeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericChainedHashTableTest.java](src/test/java/com/jk/explore/hashtableseparatechaininggeneric/GenericChainedHashTableTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-hash-table-separate-chaining-v1](../01-hash-table-separate-chaining-v1) | with loops, for one type of element |
| [01-hash-table-separate-chaining-v2](../01-hash-table-separate-chaining-v2) | recursively, for one type of element |
| **01-hash-table-separate-chaining-v3** | with loops, for any type of element (this project) |
| [01-hash-table-separate-chaining-v4](../01-hash-table-separate-chaining-v4) | recursively, for any type of element |

---

Hashing. Before this: [Deque](../../stacks-and-queues/04-deque-v1) · Next: [Hash Table with Open Addressing](../../hashing/02-hash-table-open-addressing-v1) · [All projects](../../index.md)

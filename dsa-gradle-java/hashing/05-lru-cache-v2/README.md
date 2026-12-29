# LRU Cache in Java

**A desk with room for three books: when a fourth is needed, the one unread for longest goes back to the library.**

![LRU Cache](docs/images/structure.svg)

A cache that holds a fixed number of entries and, when it is full, drops the least recently used one.

Two structures share the same entries. A hash table finds an entry by its key in one step on average. A doubly linked list keeps the entries in order of use, so an entry that is used can be unlinked from the middle and put at the newest end, and the oldest dropped, each in one step. Neither alone would do: the table has no order, and the list has no quick way to find a key.

## The example

A small desk that keeps only the books you used most recently. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| The library is far away | every book is in the library, but fetching one takes a long walk |
| Three books on the desk | read Emma: fetched from the library; newest to oldest: Emma |
| Reading one again | read Emma: on the desk; newest to oldest: Emma, Ulysses, Dracula |
| A fourth book | read Persuasion: fetched from the library, and Dracula goes back; newest to oldest: Persuasion, Emma, Ulysses |
| Two structures, one set of books | a hash table alone finds a book in one step, but cannot say which is the oldest |
| Any key, any value | GenericLruCache&lt;Integer, Book> with room for two: adding number 103 drops 102 |
| Good days and bad days | 1,000 reads, mostly of two favourites, on a desk for 3: 748 found on the desk |

- **[The story, step by step](docs/lru-cache-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `get` | The value for `key`, which becomes the newest entry; or null, a miss. Average O(1), worst O(n). |
| `put` | Puts a value in as the newest entry. If the cache is full, the oldest entry goes. Average O(1), worst O(n). |
| `unlink` | Takes an entry out of the line: its two neighbours are linked to each other. O(1). |

The demo measures it, and prints:

```text
finding one of 1,000: best 1, average 1.3, worst 2 comparisons
get and put: O(1) on average, O(n) if every key has the same hash
space: O(capacity), three pointers for each entry, however many books the library has
```

## The operations in code

### `get`

```java
/** The value for {@code key}, which becomes the newest entry; or null, a miss. Average O(1), worst O(n). */
public V get(K key) {
    Entry<K, V> entry = find(key);
    if (entry == null) {
        return null;
    }
    unlink(entry);
    linkAsNewest(entry);
    return entry.value;
}
```

From [GenericLruCache.java](src/main/java/com/jk/explore/lrucachegeneric/GenericLruCache.java).

### `put`

```java
/**
 * Puts a value in as the newest entry. If the cache is full, the oldest entry goes. Average O(1), worst O(n).
 *
 * @return the key that was dropped to make room, or null
 */
public K put(K key, V value) {
    Entry<K, V> entry = find(key);
    if (entry != null) {
        entry.value = value;
        unlink(entry);
        linkAsNewest(entry);
        return null;
    }
    K dropped = null;
    if (size == capacity) {
        dropped = oldest.key;
        removeFromChain(oldest);
        unlink(oldest);
        size--;
    }
    entry = new Entry<>(key, value);
    int b = bucketOf(key);
    entry.nextInChain = buckets[b];
    buckets[b] = entry;
    linkAsNewest(entry);
    size++;
    return dropped;
}
```

From [GenericLruCache.java](src/main/java/com/jk/explore/lrucachegeneric/GenericLruCache.java).

### `unlink`

```java
/** Takes an entry out of the line: its two neighbours are linked to each other. O(1). */
private void unlink(Entry<K, V> entry) {
    if (entry.newer == null) {
        newest = entry.older;
    } else {
        entry.newer.older = entry.older;
    }
    if (entry.older == null) {
        oldest = entry.newer;
    } else {
        entry.older.newer = entry.newer;
    }
}
```

From [GenericLruCache.java](src/main/java/com/jk/explore/lrucachegeneric/GenericLruCache.java).

### The functions they use

```java
/** An empty cache for at most {@code capacity} entries. It never holds more, so its buckets never grow. */
public GenericLruCache(int capacity) {
    if (capacity < 1) {
        throw new IllegalArgumentException("a cache needs room for at least one entry");
    }
    this.capacity = capacity;
    this.buckets = newBuckets(2 * capacity);
}
```

```java
/** Every key, from the newest to the oldest. Looking this way does not count as using them. */
@Override
public String toString() {
    StringBuilder s = new StringBuilder();
    for (Entry<K, V> entry = newest; entry != null; entry = entry.older) {
        s.append(s.length() > 0 ? ", " : "").append(entry.key);
    }
    return s.toString();
}
```

## The files

| File | What is in it |
| --- | --- |
| [Book.java](src/main/java/com/jk/explore/lrucachegeneric/Book.java) | A book: a type of our own, to show that the values can be any type of object. |
| [Costs.java](src/main/java/com/jk/explore/lrucachegeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Entry.java](src/main/java/com/jk/explore/lrucachegeneric/Entry.java) | One entry. |
| [GenericLruCache.java](src/main/java/com/jk/explore/lrucachegeneric/GenericLruCache.java) | A cache that holds a fixed number of entries and, when it is full, drops the least recently used one. |
| [GenericLruCacheDemo.java](src/main/java/com/jk/explore/lrucachegeneric/GenericLruCacheDemo.java) | Follows a small desk that has room for three books, and what happens when a fourth is fetched. |
| [Lines.java](src/main/java/com/jk/explore/lrucachegeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [StepCounter.java](src/main/java/com/jk/explore/lrucachegeneric/StepCounter.java) | Counts what a cache operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/lrucachegeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericLruCacheTest.java](src/test/java/com/jk/explore/lrucachegeneric/GenericLruCacheTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [05-lru-cache-v1](../05-lru-cache-v1) | with loops, for one type of element |
| **05-lru-cache-v2** | with loops, for any type of element (this project) |

---

Hashing. Before this: [Hash Set](../../hashing/04-hash-set-v1) · Next: [Consistent Hash Ring](../../hashing/06-consistent-hash-ring-v1) · [All projects](../../index.md)

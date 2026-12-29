# Cuckoo Hash Table in Java

**A cloakroom where each coat can only be in one of two lockers, so two looks always settle it.**

![Cuckoo Hash Table](docs/images/structure.svg)

A cuckoo hash table: two rows of slots, and every key has exactly one possible slot in each row.

A search looks in those two slots and nowhere else, so it is O(1) in the worst case, not only on average. An insertion takes the key's slot in the first row. If an entry is there it is pushed out, as a cuckoo pushes an egg out of a nest, and goes to its slot in the other row, where it may push out another. When that goes on too long, both rows are doubled and every entry is placed again.

## The example

Two possible lockers per coat; a newcomer can move one along. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A quick table with slow days | in an ordinary hash table, unlucky keys pile up, and one search may walk past them all |
| Two lockers for every guest | Ann has locker A1 or B2 |
| Pushed out, like an egg from a nest | Dan has locker A1 or B0 |
| Three coats, two lockers | Ida has locker A6 or B2 |
| Any key with a hash code | GenericCuckooHashTable&lt;Integer, String>, by ticket number: locker for 107 |
| Good days and bad days | get among 1,000: best 1, average 1.3, worst 2 looks |

- **[The story, step by step](docs/cuckoo-hash-table-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `get` | Search: the value for `key`, or null. Two looks at most: O(1) in every case. |
| `put` | Insertion, or replacement when the key is there. O(1) on average, O(n) when the rows must grow. |
| `remove` | Deletion: empties the slot. O(1) in every case. |
| `grow` | Doubles both rows, as often as it takes for every entry to find a slot. O(n). |

The demo measures it, and prints:

```text
get among 1,000: best 1, average 1.3, worst 2 looks
put, 1,000 times: best 0, average 1.9, worst 227 moves, the worst when the rows had to grow
get and remove: O(1) even in the worst case; put: O(1) on average, O(n) at worst
space: O(n), with 4,096 lockers for 1,000 coats: more than half must stay empty, or the moves never end
```

## The operations in code

### `get`

```java
/** Search: the value for {@code key}, or null. Two looks at most: O(1) in every case. */
public V get(K key) {
    for (int row = 0; row < 2; row++) {
        steps.look();
        Entry<K, V> entry = rows[row][slotOf(row, key)];
        if (entry != null && entry.key().equals(key)) {
            return entry.value();
        }
    }
    return null;
}
```

From [GenericCuckooHashTable.java](src/main/java/com/jk/explore/cuckoohashtablegeneric/GenericCuckooHashTable.java).

### `put`

```java
/**
 * Insertion, or replacement when the key is there. O(1) on average, O(n) when the rows must grow.
 *
 * @return the old value, or null
 * @throws IllegalStateException for a third key with one hash: three keys cannot share two slots
 */
public V put(K key, V value) {
    int sameHash = 0;
    for (int row = 0; row < 2; row++) {
        int i = slotOf(row, key);
        Entry<K, V> entry = rows[row][i];
        if (entry != null && entry.key().equals(key)) {
            rows[row][i] = new Entry<>(key, value);
            return entry.value();
        }
        if (entry != null && entry.key().hashCode() == key.hashCode()) {
            sameHash++;
        }
    }
    if (sameHash == 2) {
        throw new IllegalStateException("a third key with the same hash: " + key);
    }
    Entry<K, V> left = place(new Entry<>(key, value));
    while (left != null) {
        grow();
        left = place(left);
    }
    size++;
    return null;
}
```

From [GenericCuckooHashTable.java](src/main/java/com/jk/explore/cuckoohashtablegeneric/GenericCuckooHashTable.java).

### `remove`

```java
/** Deletion: empties the slot. O(1) in every case. @return the value that was there, or null */
public V remove(K key) {
    for (int row = 0; row < 2; row++) {
        int i = slotOf(row, key);
        Entry<K, V> entry = rows[row][i];
        if (entry != null && entry.key().equals(key)) {
            rows[row][i] = null;
            size--;
            return entry.value();
        }
    }
    return null;
}
```

From [GenericCuckooHashTable.java](src/main/java/com/jk/explore/cuckoohashtablegeneric/GenericCuckooHashTable.java).

### `grow`

```java
/** Doubles both rows, as often as it takes for every entry to find a slot. O(n). */
private void grow() {
    Entry<K, V>[][] old = rows;
    boolean allPlaced = false;
    for (int capacity = 2 * old[0].length; !allPlaced; capacity *= 2) {
        rows = newRows(capacity);
        allPlaced = true;
        for (int row = 0; row < 2; row++) {
            for (int i = 0; i < old[row].length && allPlaced; i++) {
                allPlaced = old[row][i] == null || place(old[row][i]) == null;
            }
        }
    }
}
```

From [GenericCuckooHashTable.java](src/main/java/com/jk/explore/cuckoohashtablegeneric/GenericCuckooHashTable.java).

### The functions they use

```java
/** The key's slot in row 0 or row 1. Row 1 scrambles the hash first, so its slot is unrelated to row 0's. */
int slotOf(int row, K key) {
    int h = key.hashCode();
    if (row == 1) {
        h = h * 0x9E3779B1 >>> 15;
    }
    return (h & 0x7fffffff) % capacity();
}
```

```java
/** Puts the entry in its slot, and whatever it pushes out in the other row, and so on. @return the entry left over, or null */
private Entry<K, V> place(Entry<K, V> entry) {
    for (int move = 0; move <= MOST_MOVES; move++) {
        int row = move % 2;
        int i = slotOf(row, entry.key());
        Entry<K, V> pushedOut = rows[row][i];
        rows[row][i] = entry;
        if (pushedOut == null) {
            return null;
        }
        steps.move();
        entry = pushedOut;
    }
    return entry;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Coat.java](src/main/java/com/jk/explore/cuckoohashtablegeneric/Coat.java) | A coat: a type of our own, to show that the values can be any type of object. |
| [Costs.java](src/main/java/com/jk/explore/cuckoohashtablegeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Entry.java](src/main/java/com/jk/explore/cuckoohashtablegeneric/Entry.java) | A key and its value. |
| [GenericCuckooHashTable.java](src/main/java/com/jk/explore/cuckoohashtablegeneric/GenericCuckooHashTable.java) | A cuckoo hash table: two rows of slots, and every key has exactly one possible slot in each row. |
| [GenericCuckooHashTableDemo.java](src/main/java/com/jk/explore/cuckoohashtablegeneric/GenericCuckooHashTableDemo.java) | Follows a cloakroom where every guest's coat has two possible lockers, so it is found in two looks. |
| [Lines.java](src/main/java/com/jk/explore/cuckoohashtablegeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [StepCounter.java](src/main/java/com/jk/explore/cuckoohashtablegeneric/StepCounter.java) | Counts what a cuckoo hash table operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/cuckoohashtablegeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericCuckooHashTableTest.java](src/test/java/com/jk/explore/cuckoohashtablegeneric/GenericCuckooHashTableTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-cuckoo-hash-table-v1](../03-cuckoo-hash-table-v1) | with loops, for one type of element |
| **03-cuckoo-hash-table-v2** | with loops, for any type of element (this project) |

---

Hashing. Before this: [Hash Table with Open Addressing](../../hashing/02-hash-table-open-addressing-v1) · Next: [Hash Set](../../hashing/04-hash-set-v1) · [All projects](../../index.md)

# Hash Table with Open Addressing in Java

**A car park where the number plate names the bay, and a car whose bay is taken drives on to the next free one.**

![Hash Table with Open Addressing](docs/images/structure.svg)

A hash table with open addressing: every entry sits in the array itself, with no lists.

The hash gives a key's home slot. If another key is there, the next slot is tried, and the next, going round from the end to the beginning: linear probing. A search follows the same path and stops at a slot that has never been used. A deleted entry therefore leaves a marker, so that searches walk on past it. When 3 of every 4 slots are taken or marked, the table is rebuilt without markers.

## The example

A car park: if your bay is taken, try the next one. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Where did I park? | with cars left anywhere, finding one means walking past half of them on average |
| The next bay along | KAB7 belongs in bay 3, which is free |
| A car leaves | RED4 drives off from bay 4, where the search for SUN8 begins |
| Getting full | with 6 of 8 bays taken, the free ones are hard to find |
| Any key with a hash code | GenericOpenHashTable&lt;Permit, String>: the car for Mill Lane 14 is FOX1 |
| Good days and bad days | 1,000 cars in 2,048 bays, finding one: best 1, average 1.4, worst 14 bays looked at |

- **[The story, step by step](docs/hash-table-open-addressing-v2-explained.md)**, with a picture for each step and what the demo prints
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
| `remove` | Deletion: the slot keeps a marker. Average O(1), worst O(n). |
| `rebuild` | Moves every entry to a fresh array, bigger if it is needed, and leaves the markers behind. O(n). |

The demo measures it, and prints:

```text
1,000 cars in 2,048 bays, finding one: best 1, average 1.4, worst 14 bays looked at
1,536 cars in 2,048 bays, finding one: best 1, average 2.4, worst 33 bays looked at
1,536 cars, looking for one that is not there: best 1, average 7.3, worst 59 bays looked at
1,000 plates that look alike, car 0 to car 999: best 1, average 9.8, worst 181 bays looked at
1,024 plates chosen to have one hash: best 1, average 512.5, worst 1,024 bays looked at
get, put and remove: O(1) on average, O(n) at worst
space: O(n), all of it in arrays, with no pointer for each entry
```

## The operations in code

### `get`

```java
/** Search: the value for {@code key}, or null. Best and average O(1), worst O(n). */
@SuppressWarnings("unchecked")
public V get(K key) {
    int i = slotOf(key);
    return i < 0 ? null : (V) values[i];
}
```

From [GenericOpenHashTable.java](src/main/java/com/jk/explore/hashtableopenaddressinggeneric/GenericOpenHashTable.java).

### `put`

```java
/** Insertion, or replacement when the key is there. Average O(1), worst O(n). @return the old value, or null */
@SuppressWarnings("unchecked")
public V put(K key, V value) {
    int i = slotOf(key);
    if (i >= 0) {
        V old = (V) values[i];
        values[i] = value;
        return old;
    }
    if (4 * (used + 1) > 3 * keys.length) {
        rebuild(2 * size >= keys.length ? 2 * keys.length : keys.length);
    }
    place(key, value);
    return null;
}
```

From [GenericOpenHashTable.java](src/main/java/com/jk/explore/hashtableopenaddressinggeneric/GenericOpenHashTable.java).

### `remove`

```java
/** Deletion: the slot keeps a marker. Average O(1), worst O(n). @return the value that was there, or null */
@SuppressWarnings("unchecked")
public V remove(K key) {
    int i = slotOf(key);
    if (i < 0) {
        return null;
    }
    V old = (V) values[i];
    keys[i] = null;
    values[i] = null;
    states[i] = LEFT;
    size--;
    return old;
}
```

From [GenericOpenHashTable.java](src/main/java/com/jk/explore/hashtableopenaddressinggeneric/GenericOpenHashTable.java).

### `rebuild`

```java
/** Moves every entry to a fresh array, bigger if it is needed, and leaves the markers behind. O(n). */
@SuppressWarnings("unchecked")
private void rebuild(int capacity) {
    Object[] oldKeys = keys;
    Object[] oldValues = values;
    byte[] oldStates = states;
    keys = new Object[capacity];
    values = new Object[capacity];
    states = new byte[capacity];
    size = 0;
    used = 0;
    for (int i = 0; i < oldKeys.length; i++) {
        if (oldStates[i] == TAKEN) {
            place((K) oldKeys[i], (V) oldValues[i]);
            steps.move();
        }
    }
}
```

From [GenericOpenHashTable.java](src/main/java/com/jk/explore/hashtableopenaddressinggeneric/GenericOpenHashTable.java).

### The functions they use

```java
/** The slot that holds the key, or -1. There is always an EMPTY slot, so the walk ends. */
int slotOf(K key) {
    int i = homeOf(key);
    steps.probe();
    while (states[i] != EMPTY) {
        if (states[i] == TAKEN && keys[i].equals(key)) {
            return i;
        }
        i = (i + 1) % keys.length;          // after the last slot comes slot 0
        steps.probe();
    }
    return -1;
}
```

```java
/** Puts a new key in the first slot from its home that holds no entry; a marker can be used again. */
private void place(K key, V value) {
    int i = homeOf(key);
    while (states[i] == TAKEN) {
        i = (i + 1) % keys.length;
    }
    if (states[i] == EMPTY) {
        used++;
    }
    keys[i] = key;
    values[i] = value;
    states[i] = TAKEN;
    size++;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/hashtableopenaddressinggeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericOpenHashTable.java](src/main/java/com/jk/explore/hashtableopenaddressinggeneric/GenericOpenHashTable.java) | A hash table with open addressing: every entry sits in the array itself, with no lists. |
| [GenericOpenHashTableDemo.java](src/main/java/com/jk/explore/hashtableopenaddressinggeneric/GenericOpenHashTableDemo.java) | Follows a car park where a number plate gives the bay, and a driver whose bay is taken tries the next. |
| [Lines.java](src/main/java/com/jk/explore/hashtableopenaddressinggeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Permit.java](src/main/java/com/jk/explore/hashtableopenaddressinggeneric/Permit.java) | A parking permit: a key type of our own. |
| [StepCounter.java](src/main/java/com/jk/explore/hashtableopenaddressinggeneric/StepCounter.java) | Counts what a hash table operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/hashtableopenaddressinggeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericOpenHashTableTest.java](src/test/java/com/jk/explore/hashtableopenaddressinggeneric/GenericOpenHashTableTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-hash-table-open-addressing-v1](../02-hash-table-open-addressing-v1) | with loops, for one type of element |
| **02-hash-table-open-addressing-v2** | with loops, for any type of element (this project) |

---

Hashing. Before this: [Hash Table with Separate Chaining](../../hashing/01-hash-table-separate-chaining-v1) · Next: [Cuckoo Hash Table](../../hashing/03-cuckoo-hash-table-v1) · [All projects](../../index.md)

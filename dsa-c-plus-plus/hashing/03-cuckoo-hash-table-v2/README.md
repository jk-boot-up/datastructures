# Cuckoo Hash Table in C++

**A cloakroom where each coat can only be in one of two lockers, so two looks always settle it.**

![Cuckoo Hash Table](docs/images/structure.svg)

A cuckoo hash table: two rows of slots, and every key has exactly one possible slot in each row.

A search looks in those two slots and nowhere else, so it is O(1) in the worst case, not only on average. An insertion takes the key's slot in the first row. If an entry is there it is pushed out, as a cuckoo pushes an egg out of a nest, and goes to its slot in the other row, where it may push out another. When that goes on too long, both rows are doubled and every entry is placed again.

The key type needs == and a function hash_of(key), and equal keys must have equal hashes.

## The example

Two possible lockers per coat; a newcomer can move one along. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A quick table with slow days | in an ordinary hash table, unlucky keys pile up, and one search may walk past them all |
| Two lockers for every guest | Ann has locker A1 or B2 |
| Pushed out, like an egg from a nest | Dan has locker A1 or B0 |
| Three coats, two lockers | Ida has locker A6 or B2 |
| Any key with a hash | CuckooHashTable&lt;int, std::string>, by ticket number: locker for 107 |
| Good days and bad days | get among 1,000: best 1, average 1.3, worst 2 looks |

- **[The story, step by step](docs/cuckoo-hash-table-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `get` | Search: the address of the value for key, or nullptr. Two looks at most: O(1) in every case. |
| `put` | Insertion, or replacement when the key is there. True for a new key. O(1) on average, O(n) when the rows must grow. Throws for a third key with one hash: three keys cannot share two slots. |
| `remove` | Deletion: empties the slot. True if the key was there. O(1) in every case. |
| `grow` | Doubles both rows, as often as it takes for every entry to find a slot. O(n). |

The demo measures it, and prints:

```text
get among 1,000: best 1, average 1.3, worst 2 looks
put, 1,000 times: best 0, average 1.7, worst 33 moves before it fits or the rows grow
get and remove: O(1) even in the worst case; put: O(1) on average, O(n) at worst
space: O(n), with 4096 lockers for 1,000 coats: more than half must stay empty, or the moves never end
```

## The operations in code

### `get`

```cpp
/** Search: the address of the value for key, or nullptr. Two looks at most: O(1) in every case. */
const V *get(const K &key) const {
    for (int row = 0; row < 2; row++) {
        const Slot &s = rows[row][slot_of(row, key)];
        if (s.taken && s.key == key) {
            return &s.value;
        }
    }
    return nullptr;
}
```

From [cuckoo_hash_table.hpp](src/cuckoo_hash_table.hpp).

### `put`

```cpp
/**
 * Insertion, or replacement when the key is there. True for a new key. O(1) on average, O(n) when the
 * rows must grow. Throws for a third key with one hash: three keys cannot share two slots.
 */
bool put(const K &key, const V &value) {
    int same_hash = 0;
    for (int row = 0; row < 2; row++) {
        Slot &s = rows[row][slot_of(row, key)];
        if (s.taken && s.key == key) {
            s.value = value;
            return false;
        }
        if (s.taken && hash_of(s.key) == hash_of(key)) {
            same_hash++;
        }
    }
    if (same_hash == 2) {
        throw std::length_error("a third key with the same hash");
    }
    Slot entry{key, value, true};
    while (!place(entry)) {
        grow();
    }
    count++;
    return true;
}
```

From [cuckoo_hash_table.hpp](src/cuckoo_hash_table.hpp).

### `remove`

```cpp
/** Deletion: empties the slot. True if the key was there. O(1) in every case. */
bool remove(const K &key) {
    for (int row = 0; row < 2; row++) {
        Slot &s = rows[row][slot_of(row, key)];
        if (s.taken && s.key == key) {
            s = Slot{};
            count--;
            return true;
        }
    }
    return false;
}
```

From [cuckoo_hash_table.hpp](src/cuckoo_hash_table.hpp).

### `grow`

```cpp
/** Doubles both rows, as often as it takes for every entry to find a slot. O(n). */
void grow() {
    Slot *old[2] = {rows[0], rows[1]};
    int old_slots = slots_in_row;
    bool all_placed = false;
    while (!all_placed) {
        if (slots_in_row > old_slots) {
            delete[] rows[0];               /* a try that did not work out */
            delete[] rows[1];
        }
        slots_in_row *= 2;
        rows[0] = new Slot[slots_in_row];
        rows[1] = new Slot[slots_in_row];
        all_placed = true;
        for (int i = 0; i < 2 * old_slots && all_placed; i++) {
            Slot entry = old[i / old_slots][i % old_slots];     /* a copy: old must survive a failed try */
            all_placed = !entry.taken || place(entry);
        }
    }
    delete[] old[0];
    delete[] old[1];
}
```

From [cuckoo_hash_table.hpp](src/cuckoo_hash_table.hpp).

### The functions they use

```cpp
/** The key's slot in row 0 or row 1. Row 1 scrambles the hash first, so its slot is unrelated to row 0's. */
int slot_of(int row, const K &key) const {
    unsigned h = hash_of(key);
    if (row == 1) {
        h = h * 0x9E3779B1u >> 15;
    }
    return static_cast<int>(h % static_cast<unsigned>(slots_in_row));
}
```

```cpp
/**
 * Puts the entry in its slot, and whatever it pushes out in the other row, and so on. False when that
 * does not end; entry is then the one left over.
 */
bool place(Slot &entry) {
    for (int move = 0; move <= MOST_MOVES; move++) {
        int row = move % 2;
        std::swap(entry, rows[row][slot_of(row, entry.key)]);
        if (!entry.taken) {
            return true;                    /* the slot was free, so nothing was pushed out */
        }
    }
    return false;
}
```

```cpp
/** The hash functions: one for each type of key. */
#ifndef HASH_HPP
#define HASH_HPP

#include <string>

/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
inline unsigned hash_of(const std::string &key) {
    unsigned h = 0;
    for (char c : key) {
        h = 31 * h + static_cast<unsigned char>(c);
    }
    return h;
}
```

```cpp
/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
inline unsigned hash_of(const std::string &key) {
    unsigned h = 0;
    for (char c : key) {
        h = 31 * h + static_cast<unsigned char>(c);
    }
    return h;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [cuckoo_hash_table.hpp](src/cuckoo_hash_table.hpp) | A cuckoo hash table: two rows of slots, and every key has exactly one possible slot in each row. |
| [demo.cpp](src/demo.cpp) | Follows a cloakroom where every guest's coat has two possible lockers, so it is found in two looks. |
| [hash.hpp](src/hash.hpp) | The hash functions: one for each type of key. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_cuckoo_hash_table.cpp](tests/test_cuckoo_hash_table.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-cuckoo-hash-table-v1](../03-cuckoo-hash-table-v1) | with loops, for one type of element |
| **03-cuckoo-hash-table-v2** | with loops, for any type of element (this project) |

---

Hashing. Before this: [Hash Table with Open Addressing](../../hashing/02-hash-table-open-addressing-v1) · Next: [Hash Set](../../hashing/04-hash-set-v1) · [All projects](../../index.md)

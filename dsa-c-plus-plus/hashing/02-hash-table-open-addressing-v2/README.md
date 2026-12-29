# Hash Table with Open Addressing in C++

**A car park where the number plate names the bay, and a car whose bay is taken drives on to the next free one.**

![Hash Table with Open Addressing](docs/images/structure.svg)

A hash table with open addressing: every entry sits in the array itself, with no lists.

The hash gives a key's home slot. If another key is there, the next slot is tried, and the next, going round from the end to the beginning: linear probing. A search follows the same path and stops at a slot that has never been used. A deleted entry therefore leaves a marker, so that searches walk on past it. When 3 of every 4 slots are taken or marked, the table is rebuilt without markers.

The key type needs == and a function hash_of(key), and equal keys must have equal hashes.

## The example

A car park: if your bay is taken, try the next one. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Where did I park? | with cars left anywhere, finding one means walking past half of them on average |
| The next bay along | KAB7 belongs in bay 3, which is free |
| A car leaves | RED4 drives off from bay 4, where the search for SUN8 begins |
| Getting full | with 6 of 8 bays taken, the free ones are hard to find |
| Any key with a hash | OpenHashTable&lt;Permit, std::string>: the car for Mill Lane 14 is FOX1 |
| Good days and bad days | 1,000 cars in 2,048 bays, finding one: best 1, average 1.4, worst 14 bays looked at |

- **[The story, step by step](docs/hash-table-open-addressing-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `get` | Search: the address of the value for key, or nullptr. Best and average O(1), worst O(n). |
| `put` | Insertion, or replacement when the key is there. True for a new key. Average O(1), worst O(n). |
| `remove` | Deletion: the slot keeps a marker. True if the key was there. Average O(1), worst O(n). |
| `rebuild` | Moves every entry to a fresh array, bigger if it is needed, and leaves the markers behind. O(n). |

The demo measures it, and prints:

```text
1,000 cars in 2,048 bays, finding one: best 1, average 1.4, worst 14 bays looked at
1,536 cars in 2,048 bays, finding one: best 1, average 2.4, worst 33 bays looked at
1,536 cars, looking for one that is not there: best 1, average 7.3, worst 59 bays looked at
1,000 plates that look alike, car 0 to car 999: best 1, average 9.8, worst 181 bays looked at
1,024 plates chosen to have one hash: best 1, average 512.5, worst 1024 bays looked at
get, put and remove: O(1) on average, O(n) at worst
space: O(n), all of it in one array, with no pointer for each entry
```

## The operations in code

### `get`

```cpp
/** Search: the address of the value for key, or nullptr. Best and average O(1), worst O(n). */
const V *get(const K &key) const {
    int i = slot_of(key);
    return i < 0 ? nullptr : &slots[i].value;
}
```

From [open_hash_table.hpp](src/open_hash_table.hpp).

### `put`

```cpp
/** Insertion, or replacement when the key is there. True for a new key. Average O(1), worst O(n). */
bool put(const K &key, const V &value) {
    int i = slot_of(key);
    if (i >= 0) {
        slots[i].value = value;
        return false;
    }
    if (4 * (used + 1) > 3 * count_of_slots) {
        rebuild(2 * count >= count_of_slots ? 2 * count_of_slots : count_of_slots);
    }
    place(key, value);
    return true;
}
```

From [open_hash_table.hpp](src/open_hash_table.hpp).

### `remove`

```cpp
/** Deletion: the slot keeps a marker. True if the key was there. Average O(1), worst O(n). */
bool remove(const K &key) {
    int i = slot_of(key);
    if (i < 0) {
        return false;
    }
    slots[i] = Slot{};                      /* let go of the key and the value */
    slots[i].state = State::LEFT;
    count--;
    return true;
}
```

From [open_hash_table.hpp](src/open_hash_table.hpp).

### `rebuild`

```cpp
/** Moves every entry to a fresh array, bigger if it is needed, and leaves the markers behind. O(n). */
void rebuild(int new_capacity) {
    Slot *old = slots;
    int old_capacity = count_of_slots;
    slots = new Slot[new_capacity];
    count_of_slots = new_capacity;
    count = 0;
    used = 0;
    for (int i = 0; i < old_capacity; i++) {
        if (old[i].state == State::TAKEN) {
            place(old[i].key, old[i].value);
        }
    }
    delete[] old;
}
```

From [open_hash_table.hpp](src/open_hash_table.hpp).

### The functions they use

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

```cpp
/** The slot that holds the key, or -1. There is always an EMPTY slot, so the walk ends. */
int slot_of(const K &key) const {
    int i = home_of(key);
    while (slots[i].state != State::EMPTY) {
        if (slots[i].state == State::TAKEN && slots[i].key == key) {
            return i;
        }
        i = (i + 1) % count_of_slots;       /* after the last slot comes slot 0 */
    }
    return -1;
}
```

```cpp
/** Puts a new key in the first slot from its home that holds no entry; a marker can be used again. */
void place(const K &key, const V &value) {
    int i = home_of(key);
    while (slots[i].state == State::TAKEN) {
        i = (i + 1) % count_of_slots;
    }
    if (slots[i].state == State::EMPTY) {
        used++;
    }
    slots[i] = Slot{key, value, State::TAKEN};
    count++;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a car park where a number plate gives the bay, and a driver whose bay is taken tries the next. |
| [hash.hpp](src/hash.hpp) | The hash functions: one for each type of key. |
| [open_hash_table.hpp](src/open_hash_table.hpp) | A hash table with open addressing: every entry sits in the array itself, with no lists. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_open_hash_table.cpp](tests/test_open_hash_table.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-hash-table-open-addressing-v1](../02-hash-table-open-addressing-v1) | with loops, for one type of element |
| **02-hash-table-open-addressing-v2** | with loops, for any type of element (this project) |

---

Hashing. Before this: [Hash Table with Separate Chaining](../../hashing/01-hash-table-separate-chaining-v1) · Next: [Cuckoo Hash Table](../../hashing/03-cuckoo-hash-table-v1) · [All projects](../../index.md)

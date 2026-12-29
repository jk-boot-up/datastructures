# Bit Set in Java

**One bit for each seat in a cinema, and 64 seats in a single step.**

![Bit Set](docs/images/structure.svg)

A set of whole numbers from 0 up to a fixed size: one bit for each number, on when it is in the set.

The bits are packed into numbers of 64 bits. So one step of the computer can work on 64 of them at once.

## The example

Which seats in a cinema row are booked. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A row in a cinema | a row has 16 seats, from 0 to 15, and each is booked or free: that is one bit for each seat |
| Booking a seat | 0001000000000000  seat 3 is booked: turn bit 3 on |
| Two seats side by side | the first free seat is 1, but Ann and Ben want to sit together |
| The same seat twice | Cat comes in the afternoon and in the evening, and wants the same seat |
| How many are booked? | turn off the last bit that is on, again and again, until none is left: 6 times, so 6 seats |
| Good days and bad days | a million seats take 125,000 bytes, and with one byte for each it would be a million |

- **[The story, step by step](docs/bit-set-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | O(1): number 70 is bit 6 of the second word, for 70 is 64 and 6. |
| `add` | Turns the bit on. O(1). |
| `remove` | Turns the bit off. O(1). |
| `count` | How many bits are on. O(n / 64 + k) for k bits that are on. |
| `nextFree` | The first number from here on that is not in the set, or -1. O(n / 64) at worst: a full word is one step. |
| `firstFreePair` | The first number that is not in the set, and neither is the next one; or -1. O(n / 64) at worst. |
| `addAll` | Adds all numbers of another set of the same size. O(n / 64). |
| `keepCommon` | Keeps only the numbers that are in both sets. O(n / 64). |

The demo measures it, and prints:

```text
only each 10,000th seat is free; the next free one is found after: best 16, average 86.8, worst 157 looks
contains, add and remove: always O(1)
nextFree: best O(1), worst O(n / 64); addAll and keepCommon: always O(n / 64)
space: O(n), one bit for each number that could be in the set, whether it is or not
```

## The operations in code

### `contains`

```java
/** O(1): number 70 is bit 6 of the second word, for 70 is 64 and 6. */
public boolean contains(int number) {
    check(number);
    steps.look();
    return (words[number / 64] >>> number % 64 & 1) == 1;
}
```

From [BitSet.java](src/main/java/com/jk/explore/bitset/BitSet.java).

### `add`

```java
/** Turns the bit on. O(1). */
public void add(int number) {
    check(number);
    steps.look();
    words[number / 64] |= 1L << number % 64;
}
```

From [BitSet.java](src/main/java/com/jk/explore/bitset/BitSet.java).

### `remove`

```java
/** Turns the bit off. O(1). */
public void remove(int number) {
    check(number);
    steps.look();
    words[number / 64] &= ~(1L << number % 64);
}
```

From [BitSet.java](src/main/java/com/jk/explore/bitset/BitSet.java).

### `count`

```java
/** How many bits are on. O(n / 64 + k) for k bits that are on. */
public int count() {
    int count = 0;
    for (long word : words) {
        steps.look();
        for (; word != 0; word &= word - 1) {       // turns the last bit that is on off
            count++;
        }
    }
    return count;
}
```

From [BitSet.java](src/main/java/com/jk/explore/bitset/BitSet.java).

### `nextFree`

```java
/** The first number from here on that is not in the set, or -1. O(n / 64) at worst: a full word is one step. */
public int nextFree(int from) {
    for (int w = from / 64; w < words.length; w++) {
        long free = free(w);
        if (w == from / 64) {
            free &= -1L << from % 64;               // leave out what comes before
        }
        if (free != 0) {
            return 64 * w + lowest(free);
        }
    }
    return -1;
}
```

From [BitSet.java](src/main/java/com/jk/explore/bitset/BitSet.java).

### `firstFreePair`

```java
/** The first number that is not in the set, and neither is the next one; or -1. O(n / 64) at worst. */
public int firstFreePair() {
    for (int w = 0; w < words.length; w++) {
        long free = free(w);
        long next = free >>> 1;                     // everybody looks at the neighbour
        if (w + 1 < words.length) {
            next |= free(w + 1) << 63;
        }
        if ((free & next) != 0) {
            return 64 * w + lowest(free & next);
        }
    }
    return -1;
}
```

From [BitSet.java](src/main/java/com/jk/explore/bitset/BitSet.java).

## The files

| File | What is in it |
| --- | --- |
| [BitSet.java](src/main/java/com/jk/explore/bitset/BitSet.java) | A set of whole numbers from 0 up to a fixed size: one bit for each number, on when it is in the set. |
| [BitSetDemo.java](src/main/java/com/jk/explore/bitset/BitSetDemo.java) | Follows the ticket office of a cinema. |
| [Costs.java](src/main/java/com/jk/explore/bitset/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/bitset/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/bitset/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [StepCounter.java](src/main/java/com/jk/explore/bitset/StepCounter.java) | Counts what a question costs, so the demo prints real numbers instead of claims. |
| [BitSetTest.java](src/test/java/com/jk/explore/bitset/BitSetTest.java) | The tests: every behaviour of the structure, and its edge cases |
| [DemoRunsTest.java](src/test/java/com/jk/explore/bitset/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |

---

Specialised. Before this: [HyperLogLog](../../probabilistic/03-hyperloglog-v1) · Next: [Sparse Matrix](../../specialised/02-sparse-matrix) · [All projects](../../index.md)

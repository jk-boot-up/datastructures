# HyperLogLog in Java

**Counts millions of different visitors with a few small numbers, like luck with a coin.**

![HyperLogLog](docs/images/structure.svg)

Tells about how many different elements there were, from one small number in each of a few drawers.

The hash of an element is like a row of coin tosses. Its first bits pick a drawer. Then the zeros before the first one are counted, and the drawer keeps the largest place of a first one that it has seen. Many zeros in a row are rare, so a large number tells that many different elements have come. An element that comes again changes nothing.

## The example

How many different people visited a website today?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| How many people were here? | a website wants to know how many different people came today, and many of them come again and again |
| Tossing a coin | somebody says: I have tossed a coin, and there were five zeros in a row before the first one |
| Sixteen drawers | one number alone could be luck, so take 16 drawers; the first four bits pick the drawer |
| Coming again | Ben comes 100 times more: the same hash, the same drawer, the same place, so nothing changes |
| How many were there? | twelve more people come, Eve to Pam: |
| Monday and Tuesday | now with 1,024 drawers: 60,000 people on Monday, and it says 61,341 |
| Any element with a hash | GenericHyperLogLog&lt;Visitor>: Ann from Rome, Ann from Oslo, and Ann from Rome again: 2 people |
| Good days and bad days | a million people come, and after each thousand of them, the number is wrong by so many of 1,000: |

- **[The story, step by step](docs/hyperloglog-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add` | Notes an element. O(1). |
| `estimate` | About how many different elements there were. O(m) for m drawers. |
| `merge` | Takes over all that another one has seen: the larger number of each pair of drawers. O(m). |

The demo measures it, and prints:

```text
wrong by: best 0, average 28.2, worst 105 of 1,000
add: always O(1), one drawer; estimate and merge: always O(m) for m drawers
space: O(m), 1,024 bytes here, and it never grows, even with a hundred million people
```

## The operations in code

### `add`

```java
/** Notes an element. O(1). */
public void add(V element) {
    int hash = mixedHash(element);
    int drawer = hash >>> 32 - bits;
    int rest = hash << bits;
    int place = 1;                      // the place of the first one behind the bits for the drawer
    while (place <= 32 - bits && rest >= 0) {
        rest <<= 1;                     // a number that is not negative begins with a zero
        place++;
    }
    steps.look();
    if (place > drawers[drawer]) {
        drawers[drawer] = (byte) place;
    }
}
```

From [GenericHyperLogLog.java](src/main/java/com/jk/explore/hyperlogloggeneric/GenericHyperLogLog.java).

### `estimate`

```java
/** About how many different elements there were. O(m) for m drawers. */
public long estimate() {
    int m = drawers.length;
    int empty = 0;
    double sum = 0;
    for (byte place : drawers) {
        steps.look();
        sum += 1.0 / (1L << place);
        empty += place == 0 ? 1 : 0;
    }
    double alpha = m == 16 ? 0.673 : m == 32 ? 0.697 : m == 64 ? 0.709 : 0.7213 / (1 + 1.079 / m);
    double estimate = alpha * m * m / sum;
    if (estimate <= 2.5 * m && empty > 0) {
        estimate = 0;                   // only few elements: the empty drawers tell more
        for (int left = empty + 1; left <= m; left++) {
            estimate += (double) m / left;              // to fill one more when so many are empty takes about m / left
        }
    }
    return (long) (estimate + 0.5);
}
```

From [GenericHyperLogLog.java](src/main/java/com/jk/explore/hyperlogloggeneric/GenericHyperLogLog.java).

### `merge`

```java
/** Takes over all that another one has seen: the larger number of each pair of drawers. O(m). */
public void merge(GenericHyperLogLog<V> other) {
    if (other.bits != bits) {
        throw new IllegalArgumentException("both need the same number of drawers");
    }
    for (int i = 0; i < drawers.length; i++) {
        drawers[i] = (byte) Math.max(drawers[i], other.drawers[i]);
    }
}
```

From [GenericHyperLogLog.java](src/main/java/com/jk/explore/hyperlogloggeneric/GenericHyperLogLog.java).

### The functions they use

```java
/** @param bits from 4 to 16; there are 2 to the power of bits drawers */
public GenericHyperLogLog(int bits) {
    if (bits < 4 || bits > 16) {
        throw new IllegalArgumentException("4 to 16 bits, not " + bits);
    }
    this.bits = bits;
    drawers = new byte[1 << bits];
}
```

```java
/** The hash of an element, with all bits mixed well, so that each looks like the toss of a coin. */
public int mixedHash(V element) {
    int h = element.hashCode();
    h = (h ^ h >>> 16) * 0x7feb352d;
    h = (h ^ h >>> 15) * 0x846ca68b;
    return h ^ h >>> 16;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/hyperlogloggeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericHyperLogLog.java](src/main/java/com/jk/explore/hyperlogloggeneric/GenericHyperLogLog.java) | Tells about how many different elements there were, from one small number in each of a few drawers. |
| [GenericHyperLogLogDemo.java](src/main/java/com/jk/explore/hyperlogloggeneric/GenericHyperLogLogDemo.java) | Follows the owner of a website who wants to know how many different people have come. |
| [Lines.java](src/main/java/com/jk/explore/hyperlogloggeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [StepCounter.java](src/main/java/com/jk/explore/hyperlogloggeneric/StepCounter.java) | Counts what an estimate costs, so the demo prints real numbers instead of claims. |
| [Visitor.java](src/main/java/com/jk/explore/hyperlogloggeneric/Visitor.java) | Somebody from a town: a type of our own. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/hyperlogloggeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericHyperLogLogTest.java](src/test/java/com/jk/explore/hyperlogloggeneric/GenericHyperLogLogTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-hyperloglog-v1](../03-hyperloglog-v1) | with loops, for one type of element |
| **03-hyperloglog-v2** | with loops, for any type of element (this project) |

---

Probabilistic. Before this: [Count-Min Sketch](../../probabilistic/02-count-min-sketch-v1) · Next: [Bit Set](../../specialised/01-bit-set) · [All projects](../../index.md)

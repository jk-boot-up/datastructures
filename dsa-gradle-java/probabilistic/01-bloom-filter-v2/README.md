# Bloom Filter in Java

**A row of bits that remembers what it has seen, without storing any of it.**

![Bloom Filter](docs/images/structure.svg)

A row of bits that remembers which elements it has seen, without storing a single one of them.

Each element has a few places in the row, and they come from its hash. Adding it turns the bits there on. If one of its bits is off, the element has certainly never been added. If all are on, it probably has been, but the bits may also have been turned on by others.

## The example

Has this web address already been visited by the crawler?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Been there already? | a crawler reads a web page, finds links to others there, reads those, and so on |
| A row of bits | so take only a row of bits, all of them off:  00000000 00000000 00000000 |
| The answer is no | dogs.org has the places 1, 15 and 16, and the first one is off |
| The answer is yes, probably | cake.org: all three are on, so the crawler has been there: probably |
| Nothing can be taken out | to forget book.org, its bits would have to go off, but cake.org needs one of them too |
| How many bits | remember 1,000 addresses, and then ask for 10,000 others: |
| Any element with a hash | GenericBloomFilter&lt;Page>: page 1 of cats.org? probably |
| Good days and bad days | 1,000 addresses it has seen: best 7, average 7.0, worst 7 looks at a bit |

- **[The story, step by step](docs/bloom-filter-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add` | Turns the bits of an element on. O(k) for k places. |
| `mightContain` | False: certainly never added. True: probably added. Best O(1), worst O(k) for k places. |

The demo measures it, and prints:

```text
1,000 addresses it has seen: best 7, average 7.0, worst 7 looks at a bit
1,000 new ones: best 1, average 2.0, worst 7 looks at a bit
add: always O(k) for k places; mightContain: best O(1), average and worst O(k)
space: O(m) for m bits, and none for the elements
```

## The operations in code

### `add`

```java
/** Turns the bits of an element on. O(k) for k places. */
public void add(V element) {
    int hash = element.hashCode();
    for (int i = 0; i < hashes; i++) {
        int place = place(hash, i);
        words[place / 64] |= 1L << place % 64;
    }
}
```

From [GenericBloomFilter.java](src/main/java/com/jk/explore/bloomfiltergeneric/GenericBloomFilter.java).

### `mightContain`

```java
/** False: certainly never added. True: probably added. Best O(1), worst O(k) for k places. */
public boolean mightContain(V element) {
    int hash = element.hashCode();
    for (int i = 0; i < hashes; i++) {
        steps.look();
        if (!isOn(place(hash, i))) {
            return false;
        }
    }
    return true;
}
```

From [GenericBloomFilter.java](src/main/java/com/jk/explore/bloomfiltergeneric/GenericBloomFilter.java).

### The functions they use

```java
/** @param size how many bits there are; @param hashes how many places each element gets */
public GenericBloomFilter(int size, int hashes) {
    if (size < 1 || hashes < 1) {
        throw new IllegalArgumentException("a filter needs bits and places");
    }
    this.size = size;
    this.hashes = hashes;
    words = new long[(size + 63) / 64];
}
```

```java
/** Mixes all bits of the hash well, and in another way for each number, so that each place looks like chance. */
private int place(int hash, int number) {
    int h = hash + number * 0x9e3779b9;
    h = (h ^ h >>> 16) * 0x7feb352d;
    h = (h ^ h >>> 15) * 0x846ca68b;
    return Integer.remainderUnsigned(h ^ h >>> 16, size);
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/bloomfiltergeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericBloomFilter.java](src/main/java/com/jk/explore/bloomfiltergeneric/GenericBloomFilter.java) | A row of bits that remembers which elements it has seen, without storing a single one of them. |
| [GenericBloomFilterDemo.java](src/main/java/com/jk/explore/bloomfiltergeneric/GenericBloomFilterDemo.java) | Follows a crawler, a program that reads one web page after another, and wants to read none of them twice. |
| [Lines.java](src/main/java/com/jk/explore/bloomfiltergeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Page.java](src/main/java/com/jk/explore/bloomfiltergeneric/Page.java) | A page of a website: a type of our own. |
| [StepCounter.java](src/main/java/com/jk/explore/bloomfiltergeneric/StepCounter.java) | Counts what a question costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/bloomfiltergeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericBloomFilterTest.java](src/test/java/com/jk/explore/bloomfiltergeneric/GenericBloomFilterTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-bloom-filter-v1](../01-bloom-filter-v1) | with loops, for one type of element |
| **01-bloom-filter-v2** | with loops, for any type of element (this project) |

---

Probabilistic. Before this: [Inverted Index](../../strings/04-inverted-index) · Next: [Count-Min Sketch](../../probabilistic/02-count-min-sketch-v1) · [All projects](../../index.md)

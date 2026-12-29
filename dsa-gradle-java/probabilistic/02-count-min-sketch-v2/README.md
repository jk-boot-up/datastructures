# Count-Min Sketch in Java

**A small table of counters that tells which hashtags come most often.**

![Count-Min Sketch](docs/images/structure.svg)

A small table of counters that tells about how often each element has come, without storing the elements.

Each row has one counter for every element, but many elements share it. So a counter may be too large, because of the others, but it is never too small. The smallest of an element's counters is the best guess.

## The example

Which hashtags are trending right now?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Which hashtags are trending? | many posts come in every second, each with a hashtag, and we want to know which ones come most often |
| A small table of counters | so take a table that never grows, here with 3 rows and 8 columns |
| Tags share a counter | now there were 5 posts with #rain, 4 with #cats, 3 with #cup and 2 with #moon |
| The smallest one is the best | how often was #rain there? its counters are 5, 12 and 5 |
| Two countries | another country has counted in a table of its own, 2 posts with #rain |
| What is trending now? | 100,000 posts with 77,005 different tags, and a table with 4 rows and 2,000 columns |
| Any element with a hash | GenericCountMinSketch&lt;Tag>: #rain in Spain 2, in France 1 |
| Good days and bad days | 1,000 tags that came once, and the answer is too large by: best 21, average 32.2, worst 43 |

- **[The story, step by step](docs/count-min-sketch-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add` | Counts an element once more. O(d) for d rows. |
| `count` | How often an element has come, or a little more, but never less. O(d) for d rows. |
| `merge` | Adds the counters of another table of the same size, as if this one had seen its elements too. O(w d). |

The demo measures it, and prints:

```text
1,000 tags that came once, and the answer is too large by: best 21, average 32.2, worst 43
asking for 1,000 tags: best 4, average 4.0, worst 4 looks at a counter
add and count: always O(d) for d rows; merge: always O(w d) for w columns
space: O(w d), 8,000 counters here, and it never grows
```

## The operations in code

### `add`

```java
/** Counts an element once more. O(d) for d rows. @return how often it has come now, or a little more */
public long add(V element) {
    int hash = element.hashCode();
    long least = Long.MAX_VALUE;
    for (int row = 0; row < rows; row++) {
        steps.look();
        least = Math.min(least, ++counters[row * columns + column(hash, row)]);
    }
    return least;
}
```

From [GenericCountMinSketch.java](src/main/java/com/jk/explore/countminsketchgeneric/GenericCountMinSketch.java).

### `count`

```java
/** How often an element has come, or a little more, but never less. O(d) for d rows. */
public long count(V element) {
    int hash = element.hashCode();
    long least = Long.MAX_VALUE;
    for (int row = 0; row < rows; row++) {
        steps.look();
        least = Math.min(least, counters[row * columns + column(hash, row)]);
    }
    return least;
}
```

From [GenericCountMinSketch.java](src/main/java/com/jk/explore/countminsketchgeneric/GenericCountMinSketch.java).

### `merge`

```java
/** Adds the counters of another table of the same size, as if this one had seen its elements too. O(w d). */
public void merge(GenericCountMinSketch<V> other) {
    if (other.rows != rows || other.columns != columns) {
        throw new IllegalArgumentException("the tables need the same size");
    }
    for (int i = 0; i < counters.length; i++) {
        counters[i] += other.counters[i];
    }
}
```

From [GenericCountMinSketch.java](src/main/java/com/jk/explore/countminsketchgeneric/GenericCountMinSketch.java).

### The functions they use

```java
/** Mixes all bits of the hash well, and in another way for each row, so that each row looks like chance. */
private int column(int hash, int row) {
    int h = hash + row * 0x9e3779b9;
    h = (h ^ h >>> 16) * 0x7feb352d;
    h = (h ^ h >>> 15) * 0x846ca68b;
    return Integer.remainderUnsigned(h ^ h >>> 16, columns);
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/countminsketchgeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericCountMinSketch.java](src/main/java/com/jk/explore/countminsketchgeneric/GenericCountMinSketch.java) | A small table of counters that tells about how often each element has come, without storing the elements. |
| [GenericCountMinSketchDemo.java](src/main/java/com/jk/explore/countminsketchgeneric/GenericCountMinSketchDemo.java) | Follows a social network that wants to know which hashtags are trending right now. |
| [Lines.java](src/main/java/com/jk/explore/countminsketchgeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [StepCounter.java](src/main/java/com/jk/explore/countminsketchgeneric/StepCounter.java) | Counts what a count costs, so the demo prints real numbers instead of claims. |
| [Tag.java](src/main/java/com/jk/explore/countminsketchgeneric/Tag.java) | A hashtag in one country: a type of our own. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/countminsketchgeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericCountMinSketchTest.java](src/test/java/com/jk/explore/countminsketchgeneric/GenericCountMinSketchTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-count-min-sketch-v1](../02-count-min-sketch-v1) | with loops, for one type of element |
| **02-count-min-sketch-v2** | with loops, for any type of element (this project) |

---

Probabilistic. Before this: [Bloom Filter](../../probabilistic/01-bloom-filter-v1) · Next: [HyperLogLog](../../probabilistic/03-hyperloglog-v1) · [All projects](../../index.md)

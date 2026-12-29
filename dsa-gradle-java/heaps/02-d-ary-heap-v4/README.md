# d-ary Heap in Java

**The same emergency department with four patients below each one instead of two: fewer rows, and a shorter climb.**

![d-ary Heap](docs/images/structure.svg)

A d-ary heap: a heap in which every element has up to d others below it, where a binary heap has two.

The rule is the same: no element is smaller than the one above it, so the smallest is at the front. The rows are kept one after another in an array: with d ways down, the element above place i is at (i - 1) / d, and the ones below it are at d x i + 1 up to d x i + d.

With more ways down there are fewer rows. So a new element climbs a shorter way. An element that sinks has a shorter way too, but has to be compared with all the d below it in each row. Climbing and sinking are written recursively, one call for each row.

## The example

The same triage, with fewer levels to climb. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A long way up | in a binary heap two patients are below each one, so a million patients make 20 rows |
| Four below each, instead of two | nobody is more urgent than the one above, as before, but now four are below each |
| Somebody very urgent | a 1 comes in at the end and climbs: 2 moves, 2 comparisons |
| The first is called in | 1 leaves, and the last one takes the empty place and sinks |
| How many ways are best? | 1,000 patients in a mixed order: |
| Any element with an order | GenericRecursiveDAryHeap&lt;Patient>, ordered by urgency: Ben 2, then Cat 4, then Ann 6 |
| Good days and bad days | four ways, 1,000 patients in a mixed order, each put in: best 0, average 0.5, worst 4 moves |

- **[The story, step by step](docs/d-ary-heap-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `GenericRecursiveDAryHeap` | A heap of all these values at once: every place that has something below it sinks, from the last to the first. O(n). |
| `insert` | Insertion: at the end, and then up. Best and average O(1), worst O(log n), and O(n) when the array has to grow, which is rare. |
| `first` | The smallest element, which stays in the heap. O(1). |
| `removeFirst` | Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(d x log n / log d). |
| `toString` | The elements row by row, with a stroke between two rows. O(n). |

The demo measures it, and prints:

```text
four ways, 1,000 patients in a mixed order, each put in: best 0, average 0.5, worst 4 moves
and each called in: best 0, average 4.0, worst 5 moves
first: O(1); insert, with d ways: O(1) on average, O(log n / log d) at worst
removeFirst: O(d x log n / log d), since d patients are compared in each row
space: O(n), one array and no pointers
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `GenericRecursiveDAryHeap`

```java
/** A heap of all these values at once: every place that has something below it sinks, from the last to the first. O(n). */
public GenericRecursiveDAryHeap(int ways, E[] values) {
    this(ways);
    arr = newArray(Math.max(8, values.length));
    size = values.length;
    for (int i = 0; i < size; i++) {
        arr[i] = values[i];
    }
    for (int place = (size - 2 + ways) / ways - 1; place >= 0; place--) {
        sink(place, arr[place]);
    }
}
```

From [GenericRecursiveDAryHeap.java](src/main/java/com/jk/explore/daryheapgenericrecursive/GenericRecursiveDAryHeap.java).

### `insert`

```java
/** Insertion: at the end, and then up. Best and average O(1), worst O(log n), and O(n) when the array has to grow, which is rare. */
public void insert(E value) {
    if (size == arr.length) {
        E[] bigger = newArray(2 * arr.length);
        for (int i = 0; i < size; i++) {
            bigger[i] = arr[i];
        }
        arr = bigger;
    }
    size++;
    climb(size - 1, value);
}
```

From [GenericRecursiveDAryHeap.java](src/main/java/com/jk/explore/daryheapgenericrecursive/GenericRecursiveDAryHeap.java).

### `first`

```java
/**
 * The smallest element, which stays in the heap. O(1).
 *
 * @throws IllegalStateException "underflow" when the heap is empty
 */
public E first() {
    if (size == 0) {
        throw new IllegalStateException("underflow: the heap is empty");
    }
    return arr[0];
}
```

From [GenericRecursiveDAryHeap.java](src/main/java/com/jk/explore/daryheapgenericrecursive/GenericRecursiveDAryHeap.java).

### `removeFirst`

```java
/**
 * Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(d x log n / log d).
 *
 * @throws IllegalStateException "underflow" when the heap is empty
 */
public E removeFirst() {
    E first = first();
    size--;
    E last = arr[size];
    arr[size] = null;                       // so the heap does not keep it alive
    if (size > 0) {
        sink(0, last);
    }
    return first;
}
```

From [GenericRecursiveDAryHeap.java](src/main/java/com/jk/explore/daryheapgenericrecursive/GenericRecursiveDAryHeap.java).

### `toString`

```java
/** The elements row by row, with a stroke between two rows. O(n). */
@Override
public String toString() {
    StringBuilder out = new StringBuilder();
    int newRow = 1;                         // with 4 ways down, the places 1, 5, 21 ... begin a row
    for (int i = 0; i < size; i++) {
        out.append(i == 0 ? "" : i == newRow ? " / " : " ").append(arr[i]);
        newRow = i == newRow ? ways * i + 1 : newRow;
    }
    return out.toString();
}
```

From [GenericRecursiveDAryHeap.java](src/main/java/com/jk/explore/daryheapgenericrecursive/GenericRecursiveDAryHeap.java).

### The functions they use

```java
/** An empty heap in which up to this many elements are below each one: 2 makes it a binary heap. */
public GenericRecursiveDAryHeap(int ways) {
    if (ways < 2) {
        throw new IllegalArgumentException("a heap needs at least 2 ways down, not " + ways);
    }
    this.ways = ways;
    arr = newArray(8);
}
```

```java
/** The place of the smallest element just below a place, or -1 when nothing is below it. */
private int smallestBelow(int place) {
    int first = ways * place + 1;
    int smallest = first;
    for (int next = first + 1; next <= first + ways - 1 && next < size; next++) {
        smallest = smaller(arr[next], arr[smallest]) ? next : smallest;
    }
    return first < size ? smallest : -1;
}
```

```java
/** Finds the place for a value that starts at the given place, on the way up. */
private void climb(int place, E value) {
    steps.enter();
    int above = (place - 1) / ways;
    if (place == 0 || !smaller(value, arr[above])) {
        arr[place] = value;                 // base case: nothing larger is above it
    } else {
        arr[place] = arr[above];
        steps.move();
        climb(above, value);
    }
    steps.exit();
}
```

```java
/** Finds the place for a value that starts at the given place, on the way down. */
private void sink(int place, E value) {
    steps.enter();
    int below = smallestBelow(place);
    if (below < 0 || !smaller(arr[below], value)) {
        arr[place] = value;                 // base case: nothing smaller is below it
    } else {
        arr[place] = arr[below];
        steps.move();
        sink(below, value);
    }
    steps.exit();
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/daryheapgenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveDAryHeap.java](src/main/java/com/jk/explore/daryheapgenericrecursive/GenericRecursiveDAryHeap.java) | A d-ary heap: a heap in which every element has up to d others below it, where a binary heap has two. |
| [GenericRecursiveDAryHeapDemo.java](src/main/java/com/jk/explore/daryheapgenericrecursive/GenericRecursiveDAryHeapDemo.java) | Follows a big emergency department, where a heap with more ways down has fewer rows to climb. |
| [Lines.java](src/main/java/com/jk/explore/daryheapgenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/daryheapgenericrecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Patient.java](src/main/java/com/jk/explore/daryheapgenericrecursive/Patient.java) | A patient and how urgent the case is: a type of our own, ordered by the urgency, where 1 is the most urgent. |
| [StepCounter.java](src/main/java/com/jk/explore/daryheapgenericrecursive/StepCounter.java) | Counts what a d-ary heap operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/daryheapgenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveDAryHeapTest.java](src/test/java/com/jk/explore/daryheapgenericrecursive/GenericRecursiveDAryHeapTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-d-ary-heap-v1](../02-d-ary-heap-v1) | with loops, for one type of element |
| [02-d-ary-heap-v2](../02-d-ary-heap-v2) | recursively, for one type of element |
| [02-d-ary-heap-v3](../02-d-ary-heap-v3) | with loops, for any type of element |
| **02-d-ary-heap-v4** | recursively, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Binary Heap](../../heaps/01-binary-heap-v1) · Next: [Indexed Priority Queue](../../heaps/03-indexed-priority-queue-v1) · [All projects](../../index.md)

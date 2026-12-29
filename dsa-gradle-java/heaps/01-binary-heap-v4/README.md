# Binary Heap in Java

**An emergency department: only the most urgent patient has to be found at once, so a little order is enough.**

![Binary Heap](docs/images/structure.svg)

A binary heap: the smallest element is always at the front, and nothing else is promised.

It is a binary tree in which no element is smaller than the one above it. Every row is full, except that the last one may still be filling from the left. Such a tree has no gaps, so it needs no pointers and is kept in an array, row after row: the element above place i is at (i - 1) / 2, and the two below it are at 2i + 1 and 2i + 2.

A new element starts at the end and climbs while it is smaller than the one above. When the first one is taken, the last takes its place and sinks while one below it is smaller. Both ways are at most as long as the tree is high. Climbing and sinking are written recursively, one call for each row.

## The example

A hospital emergency department: the most urgent first. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Who is seen next? | in an emergency department, every patient gets a number: 1 is the most urgent, 9 can wait |
| Only the front has to be right | nobody asks who is fifth; only who is first has to be known, so a little order is enough |
| A tree without pointers | every row is full before the next begins, so the rows fit in an array without gaps: [3, 4, 7, 6, 5, 8] |
| Somebody very urgent | a 1 comes in at the end, below the 7, and climbs while it is more urgent than the one above |
| The first is called in | 1 leaves, and the last one, 7, takes the empty place at the front |
| A whole bus at once | seven people from one accident, as they come: 9 / 5 7 / 2 6 1 4 |
| Any element with an order | GenericRecursiveBinaryHeap&lt;Patient>, ordered by urgency: Ben 2, then Cat 4, then Ann 6 |
| Good days and bad days | 1,000 patients in a mixed order, each put in: best 0, average 1.2, worst 8 moves |

- **[The story, step by step](docs/binary-heap-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `GenericRecursiveBinaryHeap` | A heap of all these values at once: every place that has something below it sinks, from the last to the first. O(n). |
| `insert` | Insertion: at the end, and then up. Best and average O(1), worst O(log n), and O(n) when the array has to grow, which is rare. |
| `first` | The smallest element, which stays in the heap. O(1). |
| `removeFirst` | Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(log n). |
| `toString` | The elements row by row, with a stroke between two rows. O(n). |

The demo measures it, and prints:

```text
1,000 patients in a mixed order, each put in: best 0, average 1.2, worst 8 moves
and each called in: best 0, average 7.3, worst 9 moves
first: O(1); insert: O(1) on average, O(log n) at worst; removeFirst: O(log n); all at once: O(n)
finding any other patient: O(n), because only the front is in order
space: O(n), one array and no pointers
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `GenericRecursiveBinaryHeap`

```java
/** A heap of all these values at once: every place that has something below it sinks, from the last to the first. O(n). */
public GenericRecursiveBinaryHeap(E[] values) {
    arr = newArray(Math.max(8, values.length));
    size = values.length;
    for (int i = 0; i < size; i++) {
        arr[i] = values[i];
    }
    for (int place = size / 2 - 1; place >= 0; place--) {
        sink(place, arr[place]);
    }
}
```

From [GenericRecursiveBinaryHeap.java](src/main/java/com/jk/explore/binaryheapgenericrecursive/GenericRecursiveBinaryHeap.java).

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

From [GenericRecursiveBinaryHeap.java](src/main/java/com/jk/explore/binaryheapgenericrecursive/GenericRecursiveBinaryHeap.java).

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

From [GenericRecursiveBinaryHeap.java](src/main/java/com/jk/explore/binaryheapgenericrecursive/GenericRecursiveBinaryHeap.java).

### `removeFirst`

```java
/**
 * Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(log n).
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

From [GenericRecursiveBinaryHeap.java](src/main/java/com/jk/explore/binaryheapgenericrecursive/GenericRecursiveBinaryHeap.java).

### `toString`

```java
/** The elements row by row, with a stroke between two rows. O(n). */
@Override
public String toString() {
    StringBuilder out = new StringBuilder();
    for (int i = 0; i < size; i++) {
        boolean newRow = (i & (i + 1)) == 0;        // places 1, 3, 7, 15 ... begin a row
        out.append(i == 0 ? "" : newRow ? " / " : " ").append(arr[i]);
    }
    return out.toString();
}
```

From [GenericRecursiveBinaryHeap.java](src/main/java/com/jk/explore/binaryheapgenericrecursive/GenericRecursiveBinaryHeap.java).

### The functions they use

```java
/** Finds the place for a value that starts at the given place, on the way up. */
private void climb(int place, E value) {
    steps.enter();
    int above = (place - 1) / 2;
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
    int below = 2 * place + 1;
    if (below + 1 < size && smaller(arr[below + 1], arr[below])) {
        below++;                            // the smaller of the two below
    }
    if (below >= size || !smaller(arr[below], value)) {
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
| [Costs.java](src/main/java/com/jk/explore/binaryheapgenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveBinaryHeap.java](src/main/java/com/jk/explore/binaryheapgenericrecursive/GenericRecursiveBinaryHeap.java) | A binary heap: the smallest element is always at the front, and nothing else is promised. |
| [GenericRecursiveBinaryHeapDemo.java](src/main/java/com/jk/explore/binaryheapgenericrecursive/GenericRecursiveBinaryHeapDemo.java) | Follows a hospital's emergency department, where the most urgent patient is always seen first. |
| [Lines.java](src/main/java/com/jk/explore/binaryheapgenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/binaryheapgenericrecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Patient.java](src/main/java/com/jk/explore/binaryheapgenericrecursive/Patient.java) | A patient and how urgent the case is: a type of our own, ordered by the urgency, where 1 is the most urgent. |
| [StepCounter.java](src/main/java/com/jk/explore/binaryheapgenericrecursive/StepCounter.java) | Counts what a binary heap operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/binaryheapgenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveBinaryHeapTest.java](src/test/java/com/jk/explore/binaryheapgenericrecursive/GenericRecursiveBinaryHeapTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-binary-heap-v1](../01-binary-heap-v1) | with loops, for one type of element |
| [01-binary-heap-v2](../01-binary-heap-v2) | recursively, for one type of element |
| [01-binary-heap-v3](../01-binary-heap-v3) | with loops, for any type of element |
| **01-binary-heap-v4** | recursively, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Quadtree](../../trees/16-quadtree-v1) · Next: [d-ary Heap](../../heaps/02-d-ary-heap-v1) · [All projects](../../index.md)

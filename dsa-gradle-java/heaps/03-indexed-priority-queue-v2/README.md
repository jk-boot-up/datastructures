# Indexed Priority Queue in Java

**An airport board: the next flight is always in front, and a delayed flight is found at once and moved.**

![Indexed Priority Queue](docs/images/structure.svg)

An indexed priority queue: a binary heap in which every item can be found, so its priority can be changed.

The items are numbered from 0. The heap keeps the numbers of the items, with the smallest priority at the front. A second array says, for each item, at which place of the heap it is now. Whenever an item moves, both are changed. So an item is found in one step, and after a change it only has to climb or sink.

## The example

An airport board where a flight's delay changes its place. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A board that keeps changing | an airport wants to know which flight leaves next, and a heap has that one always at the front |
| Every flight knows its place | the heap, row by row: Rome 9:05 / Lima 9:10, Delhi 9:20 / Oslo 9:30, Paris 9:40, Cairo 9:50 |
| A flight is delayed | Rome is now at 9:45; it is found at place 0 in one step, and sinks: 2 moves |
| A flight is brought forward | Cairo is now at 9:00; it is found at place 5, and climbs: 2 moves |
| A flight is cancelled | Oslo is taken out of place 1, and the last flight in the heap, Delhi, goes there |
| One after another they leave | Cairo 9:00, Lima 9:10, Delhi 9:20, Paris 9:40, Rome 9:45 |
| Any priority with an order | GenericIndexedPriorityQueue&lt;Departure>: Cairo was first, and is moved to day 3 at 6 |
| Good days and bad days | 1,000 flights, and each gets a new time: best 0, average 1.2, worst 9 moves |

- **[The story, step by step](docs/indexed-priority-queue-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `GenericIndexedPriorityQueue` | An empty queue for the items 0 to items - 1. O(items). |
| `placeOf` | The place of an item in the heap, or -1 when it is not in. O(1). |
| `insert` | Insertion: at the end, and then up. Average O(1), worst O(log n). |
| `change` | Gives an item a new priority, smaller or larger. O(log n). |
| `first` | The item with the smallest priority, which stays in the queue. O(1). |
| `removeFirst` | Takes the item with the smallest priority out. O(log n). |
| `remove` | Takes any item out: the last one goes to its place, and then up or down. O(log n). |

The demo measures it, and prints:

```text
1,000 flights, and each gets a new time: best 0, average 1.2, worst 9 moves
first, contains and placeOf: O(1); insert: O(1) on average, O(log n) at worst
change, remove and removeFirst: O(log n) at worst
in a plain heap, a change is O(n), because the flight has to be looked for
space: O(n), three arrays with one place for each flight
```

## The operations in code

### `GenericIndexedPriorityQueue`

```java
/** An empty queue for the items 0 to items - 1. O(items). */
@SuppressWarnings("unchecked")
public GenericIndexedPriorityQueue(int items) {
    heap = new int[items];
    places = new int[items];
    priorities = (E[]) new Comparable<?>[items];
    for (int item = 0; item < items; item++) {
        places[item] = NOT_IN;
    }
}
```

From [GenericIndexedPriorityQueue.java](src/main/java/com/jk/explore/indexedpriorityqueuegeneric/GenericIndexedPriorityQueue.java).

### `placeOf`

```java
/** The place of an item in the heap, or -1 when it is not in. O(1). */
public int placeOf(int item) {
    return places[item];
}
```

From [GenericIndexedPriorityQueue.java](src/main/java/com/jk/explore/indexedpriorityqueuegeneric/GenericIndexedPriorityQueue.java).

### `insert`

```java
/** Insertion: at the end, and then up. Average O(1), worst O(log n). @return false if the item was in already */
public boolean insert(int item, E priority) {
    if (contains(item)) {
        return false;
    }
    priorities[item] = priority;
    set(size, item);
    size++;
    climb(item);
    return true;
}
```

From [GenericIndexedPriorityQueue.java](src/main/java/com/jk/explore/indexedpriorityqueuegeneric/GenericIndexedPriorityQueue.java).

### `change`

```java
/** Gives an item a new priority, smaller or larger. O(log n). @return false if the item is not in */
public boolean change(int item, E priority) {
    if (!contains(item)) {
        return false;
    }
    priorities[item] = priority;
    climb(item);                            // only one of the two does anything
    sink(item);
    return true;
}
```

From [GenericIndexedPriorityQueue.java](src/main/java/com/jk/explore/indexedpriorityqueuegeneric/GenericIndexedPriorityQueue.java).

### `first`

```java
/**
 * The item with the smallest priority, which stays in the queue. O(1).
 *
 * @throws IllegalStateException "underflow" when the queue is empty
 */
public int first() {
    if (size == 0) {
        throw new IllegalStateException("underflow: the queue is empty");
    }
    return heap[0];
}
```

From [GenericIndexedPriorityQueue.java](src/main/java/com/jk/explore/indexedpriorityqueuegeneric/GenericIndexedPriorityQueue.java).

### `removeFirst`

```java
/**
 * Takes the item with the smallest priority out. O(log n).
 *
 * @throws IllegalStateException "underflow" when the queue is empty
 */
public int removeFirst() {
    int item = first();
    remove(item);
    return item;
}
```

From [GenericIndexedPriorityQueue.java](src/main/java/com/jk/explore/indexedpriorityqueuegeneric/GenericIndexedPriorityQueue.java).

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/indexedpriorityqueuegeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Departure.java](src/main/java/com/jk/explore/indexedpriorityqueuegeneric/Departure.java) | When a flight leaves: a type of our own, ordered by the day and then by the hour. |
| [GenericIndexedPriorityQueue.java](src/main/java/com/jk/explore/indexedpriorityqueuegeneric/GenericIndexedPriorityQueue.java) | An indexed priority queue: a binary heap in which every item can be found, so its priority can be changed. |
| [GenericIndexedPriorityQueueDemo.java](src/main/java/com/jk/explore/indexedpriorityqueuegeneric/GenericIndexedPriorityQueueDemo.java) | Follows the board of an airport, where the next flight to leave is on top and every delay changes the order. |
| [Lines.java](src/main/java/com/jk/explore/indexedpriorityqueuegeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/indexedpriorityqueuegeneric/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [StepCounter.java](src/main/java/com/jk/explore/indexedpriorityqueuegeneric/StepCounter.java) | Counts what a priority queue operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/indexedpriorityqueuegeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericIndexedPriorityQueueTest.java](src/test/java/com/jk/explore/indexedpriorityqueuegeneric/GenericIndexedPriorityQueueTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-indexed-priority-queue-v1](../03-indexed-priority-queue-v1) | with loops, for one type of element |
| **03-indexed-priority-queue-v2** | with loops, for any type of element (this project) |

---

Heaps and priority queues. Before this: [d-ary Heap](../../heaps/02-d-ary-heap-v1) · Next: [Leftist Heap](../../heaps/04-leftist-heap-v1) · [All projects](../../index.md)

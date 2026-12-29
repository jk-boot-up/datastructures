# Deque in Java

**A doctor's waiting room where an urgent patient may join at the front: a line with two open ends.**

![Deque](docs/images/structure.svg)

A deque (double-ended queue) of any type of object: elements join and leave at both ends.

The elements sit in a circular array: `front` is the index of the first one, and position `i` is `arr[(front + i) % capacity]`. Inserting at the front steps front back one place, wrapping from index 0 to the last index, so nothing is shifted at either end. A full array is replaced by one twice as big: that insert is O(n), but it is rare, so an insert is O(1) amortised.

## The example

A hospital waiting room where urgent cases join at the front. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Someone urgent arrives | waiting: Ann, Ben, Cara; then Dev arrives and cannot wait |
| A line with two open ends | three join at the rear: \| Ann (34) \| Ben (61) \| Cara (8) \| - \|, front at index 0 |
| The room is full | Eve needs a fifth place: 4 copies into an array of 8 |
| Seen, and gone home | deleteFront() = Dev (70): the doctor calls the next patient |
| A stack and a queue in one | insertRear with deleteRear is a stack: 1, 2, 3 go in and 3 comes out |
| Good days and bad days | 1,024 inserts at both ends, starting from room for 1 |

- **[The story, step by step](docs/deque-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insertFront` | Insertion at the front: step front back one place and write there. O(1) amortised; O(n) when it has to grow. |
| `insertRear` | Insertion at the rear: write in the place after the last element. O(1) amortised; O(n) when it has to grow. |
| `deleteFront` | Deletion at the front: front moves on one place. O(1) in every case. |
| `deleteRear` | Deletion at the rear: there is one element fewer. O(1) in every case. |
| `front` | The element at the front, left where it is. O(1). |
| `rear` | The element at the rear, left where it is. O(1). |
| `display` | Display: every element from the front to the rear. O(n). |
| `growIfFull` | Replaces a full array with one twice as big, copying the elements in order from index 0. O(n). |

The demo measures it, and prints:

```text
insert: best 1, average 2.0, worst 513 writes and copies
delete, front and rear: 1 step in the best, average and worst case
space: O(n), with at most about half of the places empty while it only grows
```

## The operations in code

### `insertFront`

```java
/** Insertion at the front: step front back one place and write there. O(1) amortised; O(n) when it has to grow. */
public void insertFront(T value) {
    growIfFull();
    front = (front - 1 + arr.length) % arr.length;      // + length: Java's % keeps a minus sign
    arr[front] = value;
    steps.write();
    size++;
}
```

From [GenericDeque.java](src/main/java/com/jk/explore/dequegeneric/GenericDeque.java).

### `insertRear`

```java
/** Insertion at the rear: write in the place after the last element. O(1) amortised; O(n) when it has to grow. */
public void insertRear(T value) {
    growIfFull();
    arr[(front + size) % arr.length] = value;
    steps.write();
    size++;
}
```

From [GenericDeque.java](src/main/java/com/jk/explore/dequegeneric/GenericDeque.java).

### `deleteFront`

```java
/** Deletion at the front: front moves on one place. O(1) in every case. */
@SuppressWarnings("unchecked")
public T deleteFront() {
    checkNotEmpty();
    T value = (T) arr[front];
    arr[front] = null;
    front = (front + 1) % arr.length;
    size--;
    return value;
}
```

From [GenericDeque.java](src/main/java/com/jk/explore/dequegeneric/GenericDeque.java).

### `deleteRear`

```java
/** Deletion at the rear: there is one element fewer. O(1) in every case. */
@SuppressWarnings("unchecked")
public T deleteRear() {
    checkNotEmpty();
    int rear = (front + size - 1) % arr.length;
    T value = (T) arr[rear];
    arr[rear] = null;
    size--;
    return value;
}
```

From [GenericDeque.java](src/main/java/com/jk/explore/dequegeneric/GenericDeque.java).

### `front`

```java
/** The element at the front, left where it is. O(1). */
public T front() {
    checkNotEmpty();
    return at(0);
}
```

From [GenericDeque.java](src/main/java/com/jk/explore/dequegeneric/GenericDeque.java).

### `rear`

```java
/** The element at the rear, left where it is. O(1). */
public T rear() {
    checkNotEmpty();
    return at(size - 1);
}
```

From [GenericDeque.java](src/main/java/com/jk/explore/dequegeneric/GenericDeque.java).

### The functions they use

```java
/** @throws IllegalArgumentException if {@code capacity} is less than 1 */
public GenericDeque(int capacity) {
    if (capacity < 1) {
        throw new IllegalArgumentException("capacity must be at least 1: " + capacity);
    }
    arr = new Object[capacity];
}
```

```java
/** The array as it lies in memory, "-" for an empty place. */
public String places() {
    StringBuilder s = new StringBuilder("|");
    for (int i = 0; i < arr.length; i++) {
        s.append(' ').append(arr[i] == null ? "-" : arr[i]).append(" |");
    }
    return s.toString();
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/dequegeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericDeque.java](src/main/java/com/jk/explore/dequegeneric/GenericDeque.java) | A deque (double-ended queue) of any type of object: elements join and leave at both ends. |
| [GenericDequeDemo.java](src/main/java/com/jk/explore/dequegeneric/GenericDequeDemo.java) | Follows a hospital waiting room through an evening: most people join at the back, urgent cases at the front. |
| [Lines.java](src/main/java/com/jk/explore/dequegeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Patient.java](src/main/java/com/jk/explore/dequegeneric/Patient.java) | Someone waiting to be seen: a type of our own, to show that the deque holds any type of object. |
| [StepCounter.java](src/main/java/com/jk/explore/dequegeneric/StepCounter.java) | Counts what a deque operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/dequegeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericDequeTest.java](src/test/java/com/jk/explore/dequegeneric/GenericDequeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-deque-v1](../04-deque-v1) | with loops, for one type of element |
| **04-deque-v2** | with loops, for any type of element (this project) |

---

Stacks and queues. Before this: [Circular Buffer](../../stacks-and-queues/03-circular-buffer-v1) · Next: [Hash Table with Separate Chaining](../../hashing/01-hash-table-separate-chaining-v1) · [All projects](../../index.md)

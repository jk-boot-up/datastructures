# Circular Buffer in Java

**A dash camera keeps only the newest clips: when the memory card is full, the oldest clip is written over.**

![Circular Buffer](docs/images/structure.svg)

A circular buffer of any type of object: a fixed array whose end joins back to its beginning, so when it is full each new element replaces the oldest one.

`head` is the index of the oldest element and `size` says how many are in use. The element at position `i` from the oldest is in `arr[(head + i) % capacity]`: the remainder turns the place after the last one into place 0. Nothing is ever shifted and the array never grows, so writing and reading are O(1) in every case and the memory never changes.

## The example

A dashcam that keeps only the last minute of footage. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A memory card that fills up | one clip a second is 3,600 clips an hour, and nearly all are never watched |
| Joining the end to the beginning | five clips in five places: \| 8:01@41 \| 8:02@42 \| 8:03@43 \| 8:04@44 \| 8:05@45 \| |
| One more clip than there is room for | write(8:06@46) replaces 8:01@41: 1 step, 0 shifts |
| A bump in the road | what happened just before? get(4) = 8:07@47 |
| Saving the clips | read() takes the oldest first: 8:03@43 8:04@44 8:05@45 8:06@46 8:07@47 |
| One buffer, any type | GenericCircularBuffer&lt;Integer> keeps the last three speeds: [50, 51, 52] |
| Good days and bad days | 1,000 writes into 100 places |

- **[The story, step by step](docs/circular-buffer-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `write` | Write: stores the element after the newest one. In a full buffer that place holds the oldest element, which is replaced. O(1) in every case. |
| `read` | Read: takes the oldest element out. O(1) in every case. |
| `get` | The element `i` places after the oldest, left where it is. O(1): the index is computed. |
| `display` | Display: the elements from the oldest to the newest. O(n). |

The demo measures it, and prints:

```text
write: best 1, average 1.0, worst 1 step
get: best 1, average 1.0, worst 1 step
space: the 100 places it began with, O(capacity), however much is written
```

## The operations in code

### `write`

```java
/**
 * Write: stores the element after the newest one. In a full buffer that place holds the oldest
 * element, which is replaced. O(1) in every case.
 *
 * @return the element that was replaced, or null if there was room
 */
@SuppressWarnings("unchecked")
public T write(T value) {
    int at = tail();
    T replaced = (T) arr[at];
    arr[at] = value;
    steps.step();
    if (isFull()) {
        head = (head + 1) % arr.length;     // the second oldest is now the oldest
    } else {
        size++;
    }
    return replaced;
}
```

From [GenericCircularBuffer.java](src/main/java/com/jk/explore/circularbuffergeneric/GenericCircularBuffer.java).

### `read`

```java
/**
 * Read: takes the oldest element out. O(1) in every case.
 *
 * @throws IllegalStateException "underflow" when the buffer is empty
 */
@SuppressWarnings("unchecked")
public T read() {
    if (isEmpty()) {
        throw new IllegalStateException("underflow: the buffer is empty");
    }
    T value = (T) arr[head];
    arr[head] = null;
    head = (head + 1) % arr.length;
    size--;
    steps.step();
    return value;
}
```

From [GenericCircularBuffer.java](src/main/java/com/jk/explore/circularbuffergeneric/GenericCircularBuffer.java).

### `get`

```java
/** The element {@code i} places after the oldest, left where it is. O(1): the index is computed. */
@SuppressWarnings("unchecked")
public T get(int i) {
    if (i < 0 || i >= size) {
        throw new IndexOutOfBoundsException("Index " + i + " out of bounds for length " + size);
    }
    steps.step();
    return (T) arr[(head + i) % arr.length];
}
```

From [GenericCircularBuffer.java](src/main/java/com/jk/explore/circularbuffergeneric/GenericCircularBuffer.java).

### `display`

```java
/** Display: the elements from the oldest to the newest. O(n). */
public String display() {
    StringBuilder s = new StringBuilder("[");
    for (int i = 0; i < size; i++) {
        s.append(i > 0 ? ", " : "").append(get(i));
    }
    return s.append(']').toString();
}
```

From [GenericCircularBuffer.java](src/main/java/com/jk/explore/circularbuffergeneric/GenericCircularBuffer.java).

### The functions they use

```java
/** @throws IllegalArgumentException if {@code capacity} is less than 1 */
public GenericCircularBuffer(int capacity) {
    if (capacity < 1) {
        throw new IllegalArgumentException("capacity must be at least 1: " + capacity);
    }
    arr = new Object[capacity];
}
```

```java
/** The array as it lies in memory, "-" for an empty place: not in time order once it has wrapped. */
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
| [Clip.java](src/main/java/com/jk/explore/circularbuffergeneric/Clip.java) | One second of video: a type of our own, to show that the buffer holds any type of object. |
| [Costs.java](src/main/java/com/jk/explore/circularbuffergeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericCircularBuffer.java](src/main/java/com/jk/explore/circularbuffergeneric/GenericCircularBuffer.java) | A circular buffer of any type of object: a fixed array whose end joins back to its beginning, so when it is full each new element replaces the oldest one. |
| [GenericCircularBufferDemo.java](src/main/java/com/jk/explore/circularbuffergeneric/GenericCircularBufferDemo.java) | Follows a dashcam that keeps only its last few clips, up to the moment they are needed. |
| [Lines.java](src/main/java/com/jk/explore/circularbuffergeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [StepCounter.java](src/main/java/com/jk/explore/circularbuffergeneric/StepCounter.java) | Counts what a circular-buffer operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/circularbuffergeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericCircularBufferTest.java](src/test/java/com/jk/explore/circularbuffergeneric/GenericCircularBufferTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-circular-buffer-v1](../03-circular-buffer-v1) | with loops, for one type of element |
| **03-circular-buffer-v2** | with loops, for any type of element (this project) |

---

Stacks and queues. Before this: [Queue](../../stacks-and-queues/02-queue-v1) · Next: [Deque](../../stacks-and-queues/04-deque-v1) · [All projects](../../index.md)

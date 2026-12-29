# Queue in Java

**Documents wait for a printer: the first one in is the first one out, and nobody else has to move.**

![Queue](docs/images/structure.svg)

A queue of any type of object on a linked list: elements join at the rear and leave from the front.

The queue keeps two pointers. `front` is the node that leaves next, and `rear` is the node that joined last. Enqueue links a new node after rear; dequeue moves front on to the next node. Neither walks along the line, so both take one step whatever the length. The first element in is the first out (FIFO), and the queue is never full while there is memory.

## The example

Documents waiting at an office printer. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A line where everyone keeps moving up | 1,000 documents in an array, and the first one prints: 999 shifts |
| Documents joining at the rear | enqueue, three times: 3 steps |
| Printing from the front | dequeue() = report (12p): 1 step, and nobody shifts |
| How long until mine? | search(ticket): 2 ahead of it, 3 nodes visited |
| The last document prints | dequeue() = poster (1p) |
| One queue, any type | GenericQueue&lt;Integer> for the ticket machine: front -> 41 -> 42 -> 43 <- rear |
| Good days and bad days | with up to 1,000 documents waiting |

- **[The story, step by step](docs/queue-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `leave` | Takes the front and shifts everyone else one place forward. O(n). |
| `enqueue` | Enqueue: a new node joins after rear and becomes rear. O(1) in every case. |
| `dequeue` | Dequeue: takes the front element, and the node behind it becomes front. O(1) in every case. |
| `front` | The element that leaves next, left where it is. O(1). |
| `rear` | The element that joined last, left where it is. O(1). |
| `search` | Search: how many are ahead of the first element equal to `key`, or -1. Best O(1), average and worst O(n). |
| `display` | Display: every element from the front to the rear. O(n). |

The demo measures it, and prints:

```text
enqueue: best 1, average 1.0, worst 1 step
dequeue: best 1, average 1.0, worst 1 step
search: best 1, average 500.5, worst 1,000 steps
space: one node for each document waiting, O(n), and nothing kept in reserve
```

## The operations in code

### `leave`

```java
/** Takes the front and shifts everyone else one place forward. O(n). */
String leave() {
    String first = arr[0];
    for (int i = 0; i < n - 1; i++) {
        arr[i] = arr[i + 1];
        shifts++;
    }
    n--;
    arr[n] = null;
    return first;
}
```

From [ArrayLine.java](src/main/java/com/jk/explore/queuegeneric/ArrayLine.java).

### `enqueue`

```java
/** Enqueue: a new node joins after rear and becomes rear. O(1) in every case. */
public void enqueue(T value) {
    Node<T> node = new Node<>(value);
    if (rear == null) {
        front = node;           // the first in an empty queue is both front and rear
    } else {
        rear.next = node;
    }
    rear = node;
    size++;
    steps.step();
}
```

From [GenericQueue.java](src/main/java/com/jk/explore/queuegeneric/GenericQueue.java).

### `dequeue`

```java
/**
 * Dequeue: takes the front element, and the node behind it becomes front. O(1) in every case.
 *
 * @throws IllegalStateException "underflow" when the queue is empty
 */
public T dequeue() {
    checkNotEmpty();
    T value = front.data;
    front = front.next;
    if (front == null) {
        rear = null;            // the queue is empty: rear must not keep the old node
    }
    size--;
    steps.step();
    return value;
}
```

From [GenericQueue.java](src/main/java/com/jk/explore/queuegeneric/GenericQueue.java).

### `front`

```java
/** The element that leaves next, left where it is. O(1). */
public T front() {
    checkNotEmpty();
    steps.step();
    return front.data;
}
```

From [GenericQueue.java](src/main/java/com/jk/explore/queuegeneric/GenericQueue.java).

### `rear`

```java
/** The element that joined last, left where it is. O(1). */
public T rear() {
    checkNotEmpty();
    steps.step();
    return rear.data;
}
```

From [GenericQueue.java](src/main/java/com/jk/explore/queuegeneric/GenericQueue.java).

### `search`

```java
/** Search: how many are ahead of the first element equal to {@code key}, or -1. Best O(1), average and worst O(n). */
public int search(T key) {
    int ahead = 0;
    for (Node<T> node = front; node != null; node = node.next) {
        steps.step();
        if (node.data.equals(key)) {
            return ahead;
        }
        ahead++;
    }
    return -1;
}
```

From [GenericQueue.java](src/main/java/com/jk/explore/queuegeneric/GenericQueue.java).

## The files

| File | What is in it |
| --- | --- |
| [ArrayLine.java](src/main/java/com/jk/explore/queuegeneric/ArrayLine.java) | The line kept in a plain array, front at index 0: what a queue is an improvement on. |
| [Costs.java](src/main/java/com/jk/explore/queuegeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericQueue.java](src/main/java/com/jk/explore/queuegeneric/GenericQueue.java) | A queue of any type of object on a linked list: elements join at the rear and leave from the front. |
| [GenericQueueDemo.java](src/main/java/com/jk/explore/queuegeneric/GenericQueueDemo.java) | Follows an office printer through a morning: documents arrive, wait their turn, and print. |
| [Lines.java](src/main/java/com/jk/explore/queuegeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/queuegeneric/Node.java) | A node of the queue: an element of any type, and a pointer to the node behind it in the line. |
| [PrintJob.java](src/main/java/com/jk/explore/queuegeneric/PrintJob.java) | A document waiting to be printed: a type of our own, to show that the queue holds any type of object. |
| [StepCounter.java](src/main/java/com/jk/explore/queuegeneric/StepCounter.java) | Counts what a queue operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/queuegeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericQueueTest.java](src/test/java/com/jk/explore/queuegeneric/GenericQueueTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-queue-v1](../02-queue-v1) | with loops, for one type of element |
| **02-queue-v2** | with loops, for any type of element (this project) |

---

Stacks and queues. Before this: [Stack](../../stacks-and-queues/01-stack-v1) · Next: [Circular Buffer](../../stacks-and-queues/03-circular-buffer-v1) · [All projects](../../index.md)

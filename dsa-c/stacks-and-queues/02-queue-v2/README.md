# Queue in C

**Documents wait for a printer: the first one in is the first one out, and nobody else has to move.**

![Queue](docs/images/structure.svg)

A queue of any type on a linked list: elements join at the rear and leave from the front.

front is the node that leaves next and rear is the node that joined last. Enqueue links a new node after rear; dequeue moves front on to the next node. Neither walks along the line, so both take one step whatever the length. The first element in is the first out (FIFO).

Any type is held through void *: each node stores the address of an element the caller keeps.

## The example

Documents waiting at an office printer. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A line where everyone keeps moving up | 1,000 documents in an array, and the first one prints: 999 shifts |
| Documents joining at the rear | after three enqueues: front -> report (12p) -> poster (1p) -> invoice (2p) <- rear |
| Printing from the front | dequeue gives report (12p): one pointer moves, and nobody shifts |
| How long until mine? | search for the ticket: 2 ahead of it |
| The last document prints | dequeue gives poster (1p) |
| One queue, any type | the same queue for the ticket machine, given addresses of ints: front -> 41 -> 42 -> 43 <- rear |
| Good days and bad days | enqueue and dequeue: 1 step in the best, average and worst case |

- **[The story, step by step](docs/queue-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `enqueue` | Enqueue: a new node joins after rear and becomes rear. O(1) in every case. |
| `dequeue` | Dequeue: takes the front element, and the node behind it becomes front. O(1) in every case. |
| `front` | The element that leaves next, left where it is. O(1). |
| `rear` | The element that joined last, left where it is. O(1). |
| `search` | Search from the front. Best case O(1); average and worst case O(n). |
| `display` | Display: every element from the front to the rear. O(n). |

The demo measures it, and prints:

```text
enqueue and dequeue: 1 step in the best, average and worst case
search among 1,000: best 1, average 500.5, worst 1000 nodes visited
space: one node for each document waiting, O(n), and nothing kept in reserve
```

## The operations in code

### `enqueue`

```c
/** Enqueue: a new node joins after rear and becomes rear. O(1) in every case. */
Status enqueue(Queue *q, const void *value) {
    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    node->data = value;
    node->next = NULL;
    if (q->rear == NULL) {
        q->front = node;            /* the first in an empty queue is both front and rear */
    } else {
        q->rear->next = node;
    }
    q->rear = node;
    q->size++;
    return STATUS_OK;
}
```

From [queue.c](src/queue.c).

### `dequeue`

```c
/** Dequeue: takes the front element, and the node behind it becomes front. O(1) in every case. */
Status dequeue(Queue *q, const void **value) {
    if (is_empty(q)) {
        return STATUS_UNDERFLOW;
    }
    Node *old = q->front;
    *value = old->data;
    q->front = old->next;
    if (q->front == NULL) {
        q->rear = NULL;             /* rear must not point at a freed node */
    }
    free(old);
    q->size--;
    return STATUS_OK;
}
```

From [queue.c](src/queue.c).

### `front`

```c
/** The element that leaves next, left where it is. O(1). */
Status front(const Queue *q, const void **value) {
    if (is_empty(q)) {
        return STATUS_UNDERFLOW;
    }
    *value = q->front->data;
    return STATUS_OK;
}
```

From [queue.c](src/queue.c).

### `rear`

```c
/** The element that joined last, left where it is. O(1). */
Status rear(const Queue *q, const void **value) {
    if (is_empty(q)) {
        return STATUS_UNDERFLOW;
    }
    *value = q->rear->data;
    return STATUS_OK;
}
```

From [queue.c](src/queue.c).

### `search`

```c
/** Search from the front. Best case O(1); average and worst case O(n). */
int search(const Queue *q, const void *key, EqualFn equal) {
    int ahead = 0;
    for (const Node *node = q->front; node != NULL; node = node->next) {
        if (equal(node->data, key)) {
            return ahead;
        }
        ahead++;
    }
    return -1;
}
```

From [queue.c](src/queue.c).

### `display`

```c
/** Display: every element from the front to the rear. O(n). */
void display(const Queue *q, PrintFn print) {
    printf("front");
    for (const Node *node = q->front; node != NULL; node = node->next) {
        printf(" -> ");
        print(node->data);
    }
    printf(is_empty(q) ? " and rear: empty" : " <- rear");
}
```

From [queue.c](src/queue.c).

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows an office printer through a morning: documents arrive, wait their turn, and print. |
| [queue.c](src/queue.c) | The queue's operations. |
| [queue.h](src/queue.h) | A queue of any type on a linked list: elements join at the rear and leave from the front. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_queue.c](tests/test_queue.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-queue-v1](../02-queue-v1) | with loops, for one type of element |
| **02-queue-v2** | with loops, for any type of element (this project) |

---

Stacks and queues. Before this: [Stack](../../stacks-and-queues/01-stack-v1) · Next: [Circular Buffer](../../stacks-and-queues/03-circular-buffer-v1) · [All projects](../../index.md)

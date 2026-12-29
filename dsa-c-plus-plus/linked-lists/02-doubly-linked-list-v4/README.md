# Doubly Linked List in C++

**A photo viewer that goes forwards and backwards, because every photo knows both of its neighbours.**

![Doubly Linked List](docs/images/structure.svg)

A doubly linked list of any type: each node points at the node after it and the node before it.

The list keeps head, the first node, and tail, the last. The second pointer in each node costs memory and one more change per operation, and buys two things: the list can be walked backwards, and the last node can be deleted in one step.

The walks are written recursively: deal with one node, then call the same function for the rest. Each waiting call keeps a frame on the call stack, so a walk over n nodes needs O(n) extra space.

## The example

A photo viewer with Previous and Next. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A viewer that can only go forwards | beach, harbour, blurry, sunset: next is one step |
| A pointer each way | null <- beach (4MB) <-> harbour (5MB) <-> blurry (3MB) <-> sunset (6MB) -> null |
| The bad photo goes | harbour and sunset now point at each other: null <- beach (4MB) <-> harbour (5MB) <-> sunset (6MB) -> null |
| Photos added anywhere | airport first, lunch at position 2: null <- airport (2MB) <-> beach (4MB) <-> lunch (1MB) <-> harbour (5MB) -> null |
| The last photo | one photo is both head and tail: null <- airport (2MB) -> null |
| How deep the calls go | a walk keeps one call waiting for each node; inserting and deleting at the ends keeps none |
| One list, any type | DoublyLinkedList&lt;int> for the sizes: null <- 4 <-> 5 <-> 6 -> null |
| Good days and bad days | insert or delete at either end: 1 step in the best, average and worst case |

- **[The story, step by step](docs/doubly-linked-list-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `count` | Count: visits every node once. O(n). |
| `insert_at_beginning` | Insertion at the beginning. O(1) in every case. |
| `insert_at_end` | Insertion at the end: tail is already known, so there is no walk. O(1) in every case. |
| `insert_at_position` | Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). |
| `delete_at_beginning` | Deletion at the beginning. O(1) in every case. |
| `delete_at_end` | Deletion at the end: tail->prev is the new tail, with no walk. O(1) in every case. |
| `delete_by_key` | Deletes the first element equal to key. Best O(1), average and worst O(n). Returns false if absent. |
| `search` | Search: the position of the first element equal to key, or -1. Best O(1), average and worst O(n). |
| `reverse` | Reverse: each node's two pointers change places, and so do head and tail. O(n). |
| `display` | Display from head to tail. O(n). |
| `display_backward` | Display from tail to head, along the prev pointers. O(n). |
| `unlink` | Makes a node's neighbours point past it, then deletes it. O(1): both neighbours are known. |

The demo measures it, and prints:

```text
insert or delete at either end: 1 step in the best, average and worst case
search, and delete by key, among 1,000: best 1, average 500.5, worst 1000 nodes
space: two pointers for each element instead of one, O(n); and O(n) of call stack for each walk
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `count`

```cpp
/** Count: visits every node once. O(n). */
int count() const {
    return count(head);
}
```

From [doubly_linked_list.hpp](src/doubly_linked_list.hpp).

### `insert_at_beginning`

```cpp
/** Insertion at the beginning. O(1) in every case. */
void insert_at_beginning(const T &value) {
    insert_between(nullptr, head, value);
}
```

From [doubly_linked_list.hpp](src/doubly_linked_list.hpp).

### `insert_at_end`

```cpp
/** Insertion at the end: tail is already known, so there is no walk. O(1) in every case. */
void insert_at_end(const T &value) {
    insert_between(tail, nullptr, value);
}
```

From [doubly_linked_list.hpp](src/doubly_linked_list.hpp).

### `insert_at_position`

```cpp
/** Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). */
void insert_at_position(int pos, const T &value) {
    if (pos < 0) {
        throw std::out_of_range("no such position");
    }
    insert_at_position(nullptr, head, pos, value);
}
```

From [doubly_linked_list.hpp](src/doubly_linked_list.hpp).

### `delete_at_beginning`

```cpp
/** Deletion at the beginning. O(1) in every case. */
T delete_at_beginning() {
    return unlink(head);
}
```

From [doubly_linked_list.hpp](src/doubly_linked_list.hpp).

### `delete_at_end`

```cpp
/** Deletion at the end: tail->prev is the new tail, with no walk. O(1) in every case. */
T delete_at_end() {
    return unlink(tail);
}
```

From [doubly_linked_list.hpp](src/doubly_linked_list.hpp).

### The functions they use

```cpp
/** Runs work that may overflow the call stack, in a child process. */
#include "child.hpp"

#include <csignal>
#include <cstdio>
#include <sys/wait.h>
#include <unistd.h>

const char *run_in_child(void (*work)(void)) {
    std::fflush(stdout);                 /* so the child does not print the parent's buffered text again */
    pid_t child = fork();
    if (child == 0) {
        work();
        _exit(0);
    }
    int status;
    waitpid(child, &status, 0);
    if (WIFSIGNALED(status)) {
        int sig = WTERMSIG(status);
        return sig == SIGSEGV || sig == SIGBUS
             ? "the call stack overflowed and the operating system stopped the process"
             : "the process was stopped by a signal";
    }
    return "finished";
}
```

```cpp
const char *run_in_child(void (*work)(void)) {
    std::fflush(stdout);                 /* so the child does not print the parent's buffered text again */
    pid_t child = fork();
    if (child == 0) {
        work();
        _exit(0);
    }
    int status;
    waitpid(child, &status, 0);
    if (WIFSIGNALED(status)) {
        int sig = WTERMSIG(status);
        return sig == SIGSEGV || sig == SIGBUS
             ? "the call stack overflowed and the operating system stopped the process"
             : "the process was stopped by a signal";
    }
    return "finished";
}
```

```cpp
/** Links a new node between two neighbours; nullptr on a side means that end of the list. */
void insert_between(Node *before, Node *after, const T &value) {
    Node *node = new Node{value, before, after};
    (before == nullptr ? head : before->next) = node;
    (after == nullptr ? tail : after->prev) = node;
}
```

## The files

| File | What is in it |
| --- | --- |
| [child.cpp](src/child.cpp) | Runs work that may overflow the call stack, in a child process. |
| [child.hpp](src/child.hpp) | Runs work that may overflow the call stack, without losing the demo. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows someone looking through holiday photos: next, previous, and deleting the bad ones. |
| [doubly_linked_list.hpp](src/doubly_linked_list.hpp) | A doubly linked list of any type: each node points at the node after it and the node before it. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_doubly_linked_list.cpp](tests/test_doubly_linked_list.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-doubly-linked-list-v1](../02-doubly-linked-list-v1) | with loops, for one type of element |
| [02-doubly-linked-list-v2](../02-doubly-linked-list-v2) | recursively, for one type of element |
| [02-doubly-linked-list-v3](../02-doubly-linked-list-v3) | with loops, for any type of element |
| **02-doubly-linked-list-v4** | recursively, for any type of element (this project) |

---

Linked lists. Before this: [Singly Linked List](../../linked-lists/01-singly-linked-list-v1) · Next: [Circular Linked List](../../linked-lists/03-circular-linked-list-v1) · [All projects](../../index.md)

# Singly Linked List in C++

**A treasure hunt in which every clue only knows the next one, so a new clue needs two changes and nothing else moves.**

![Singly Linked List](docs/images/structure.svg)

A singly linked list of any type: each node holds one element and a pointer to the next node.

The list keeps one pointer, head, to the first node; the last node's next is nullptr. Inserting or deleting at a known place changes one or two pointers and shifts nothing, but reaching a place means walking there from head.

## The example

A treasure hunt: each clue says where the next one is. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A route that keeps changing | the clues are at the oak, the bridge and the barn, in that order |
| Each clue points at the next | oak (40m) -> bridge (120m) -> barn (75m) -> null |
| A new place to start | the gate goes first, 2 pointers set and nothing shifted: gate (10m) -> oak (40m) -> bridge (120m) -> barn (75m) -> null |
| Where is the barn? | search(barn) = 4: 5 nodes looked at, one after another |
| Clues taken away | the bridge is closed; the well now points past it: gate (10m) -> oak (40m) -> well (60m) -> barn (75m) -> null |
| The hunt in reverse | every pointer turned round: barn (75m) -> well (60m) -> oak (40m) -> null |
| One list, any type | SinglyLinkedList&lt;int> for the distances: 10 -> 60 -> 75 -> null |
| Good days and bad days | insert or delete at the beginning: 1 step in the best, average and worst case |

- **[The story, step by step](docs/singly-linked-list-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `first` | The first element. O(1). |
| `count` | Count: visits every node once. O(n) time. |
| `insert_at_beginning` | Insertion at the beginning: the new node points at the old head. O(1) in every case. |
| `insert_at_end` | Insertion at the end: walk to the last node, then link one more. O(n). |
| `insert_at_position` | Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). |
| `delete_at_beginning` | Deletion at the beginning: head moves on to the second node. O(1) in every case. |
| `delete_at_end` | Deletion at the end: walk to the last node. O(n): nothing points backwards. |
| `delete_by_key` | Deletes the first element equal to key. Best O(1), average and worst O(n). Returns false if absent. |
| `search` | Search: the position of the first element equal to key, or -1. Best O(1), average and worst O(n). |
| `reverse` | Reverse: every next pointer is turned round to point at the node before. O(n). |
| `display` | Display: every element in order. O(n). |

The demo measures it, and prints:

```text
insert or delete at the beginning: 1 step in the best, average and worst case
search among 1,000: best 1, average 500.5, worst 1000 nodes
insert or delete at the end: the whole walk, O(n), every time
space: one node and one pointer for each element, O(n); a walk needs O(1) more
```

## The operations in code

### `first`

```cpp
/** The first element. O(1). */
const T &first() const {
    if (is_empty()) {
        throw std::underflow_error("underflow: the list is empty");
    }
    return head->data;
}
```

From [singly_linked_list.hpp](src/singly_linked_list.hpp).

### `count`

```cpp
/** Count: visits every node once. O(n) time. */
int count() const {
    int n = 0;
    for (const Node *node = head; node != nullptr; node = node->next) {
        n++;
    }
    return n;
}
```

From [singly_linked_list.hpp](src/singly_linked_list.hpp).

### `insert_at_beginning`

```cpp
/** Insertion at the beginning: the new node points at the old head. O(1) in every case. */
void insert_at_beginning(const T &value) {
    head = new Node{value, head};
}
```

From [singly_linked_list.hpp](src/singly_linked_list.hpp).

### `insert_at_end`

```cpp
/** Insertion at the end: walk to the last node, then link one more. O(n). */
void insert_at_end(const T &value) {
    Node **link = &head;                /* the pointer that will point at the new node */
    while (*link != nullptr) {
        link = &(*link)->next;
    }
    *link = new Node{value, nullptr};
}
```

From [singly_linked_list.hpp](src/singly_linked_list.hpp).

### `insert_at_position`

```cpp
/** Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). */
void insert_at_position(int pos, const T &value) {
    Node **link = link_at(pos);
    *link = new Node{value, *link};
}
```

From [singly_linked_list.hpp](src/singly_linked_list.hpp).

### `delete_at_beginning`

```cpp
/** Deletion at the beginning: head moves on to the second node. O(1) in every case. */
T delete_at_beginning() {
    return remove(head);
}
```

From [singly_linked_list.hpp](src/singly_linked_list.hpp).

### The functions they use

```cpp
/** Unlinks and deletes the node that link points at, and returns its element. */
static T remove(Node *&link) {
    if (link == nullptr) {
        throw std::underflow_error("underflow: the list is empty");
    }
    Node *old = link;
    T value = old->data;
    link = old->next;
    delete old;
    return value;
}
```

```cpp
/** The pointer that points at position pos: head itself, or some node's next. */
Node **link_at(int pos) {
    if (pos < 0) {
        throw std::out_of_range("no such position");
    }
    Node **link = &head;
    for (int i = 0; i < pos; i++) {
        if (*link == nullptr) {
            throw std::out_of_range("no such position");
        }
        link = &(*link)->next;
    }
    return link;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a treasure hunt: each clue says where the next one is, and the organiser changes the route. |
| [singly_linked_list.hpp](src/singly_linked_list.hpp) | A singly linked list of any type: each node holds one element and a pointer to the next node. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_singly_linked_list.cpp](tests/test_singly_linked_list.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-singly-linked-list-v1](../01-singly-linked-list-v1) | with loops, for one type of element |
| [01-singly-linked-list-v2](../01-singly-linked-list-v2) | recursively, for one type of element |
| **01-singly-linked-list-v3** | with loops, for any type of element (this project) |
| [01-singly-linked-list-v4](../01-singly-linked-list-v4) | recursively, for any type of element |

---

Linked lists. Before this: [Dynamic Array](../../arrays/02-dynamic-array-v1) · Next: [Doubly Linked List](../../linked-lists/02-doubly-linked-list-v1) · [All projects](../../index.md)

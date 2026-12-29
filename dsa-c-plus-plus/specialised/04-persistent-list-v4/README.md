# Persistent List in C++

**A list that never changes: each edit gives a new one, and nearly everything is shared.**

![Persistent List](docs/images/structure.svg)

A list that never changes. Each change gives a new list, and the old one stays as it was.

The two share all nodes behind the change. Only the nodes in front of it have to be made again, because the first of them has to lead to something new, and so has the one before it, up to the front. A node counts who leads to it, and goes when nobody does any more.

The changes are written recursively: each call makes one node, and leaves the rest of the list to the next call.

## The example

Every earlier version of a document, kept for free. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Going back to yesterday | a letter is changed again and again, and we want to be able to go back to every earlier state |
| A list that never changes | so never change a list, but make a new one that uses as much as it can of the old one |
| One more line at the front | second: Monday / Dear Ben, / how are you? / Yours, Ann |
| Changing a line | third:  Monday / Dear Ben, / come to tea! / Yours, Ann |
| Taking a line out, and putting one in | fourth: Dear Ben, / come to tea! / Yours, Ann |
| Everything is still there | first:  Dear Ben, / how are you? / Yours, Ann |
| Any type of value | PersistentList&lt;Line>: Hello! by Ben, then Hello you! by Cat |
| How deep the calls go | changing the last of 1,000,000 lines: the call stack overflowed and the operating system stopped the process, one waiting call for each node |
| Good days and bad days | 1,000 lines, and each is changed once: best 1, average 500.5, worst 1000 nodes made |

- **[The story, step by step](docs/persistent-list-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `get` | O(1) at the front, O(n) at the end. |
| `with_first` | A list with one more value at the front. Always O(1): one new node, and all others are shared. |
| `without_first` | The list behind the first value. Always O(1), and nothing is made. |
| `with` | A list with another value at a place. Best O(1), average and worst O(n). |
| `with_inserted` | A list with one more value at a place, and all from there on come behind it. Best O(1), average and worst O(n). |
| `without` | A list without the value at a place. Best O(1), average and worst O(n). |

The demo measures it, and prints:

```text
1,000 lines, and each is changed once: best 1, average 500.5, worst 1000 nodes made
with_first and without_first: always O(1)
get, with, with_inserted and without: best O(1) at the front, average and worst O(n)
space: O(n) for the first list, and for each change only the nodes that it makes
and O(n) of call stack while a node at the end is changed
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `get`

```cpp
/** O(1) at the front, O(n) at the end. */
const V &get(int place) const {
    check(place, count - 1);
    const Node *node = first.get();
    for (int i = 0; i < place; i++) {
        node = node->next.get();
    }
    return node->value;
}
```

From [persistent_list.hpp](src/persistent_list.hpp).

### `with_first`

```cpp
/** A list with one more value at the front. Always O(1): one new node, and all others are shared. */
PersistentList with_first(const V &value) const {
    return PersistentList(new_node(value, first), count + 1);
}
```

From [persistent_list.hpp](src/persistent_list.hpp).

### `without_first`

```cpp
/** The list behind the first value. Always O(1), and nothing is made. */
PersistentList without_first() const {
    if (count == 0) {
        throw std::underflow_error("the list is empty");
    }
    return PersistentList(first->next, count - 1);
}
```

From [persistent_list.hpp](src/persistent_list.hpp).

### `with`

```cpp
/** A list with another value at a place. Best O(1), average and worst O(n). */
PersistentList with(int place, const V &value) const {
    check(place, count - 1);
    return PersistentList(changed(first, place, value), count);
}
```

From [persistent_list.hpp](src/persistent_list.hpp).

### `with_inserted`

```cpp
/** A list with one more value at a place, and all from there on come behind it. Best O(1), average and worst O(n). */
PersistentList with_inserted(int place, const V &value) const {
    check(place, count);
    return PersistentList(inserted(first, place, value), count + 1);
}
```

From [persistent_list.hpp](src/persistent_list.hpp).

### `without`

```cpp
/** A list without the value at a place. Best O(1), average and worst O(n). */
PersistentList without(int place) const {
    check(place, count - 1);
    return PersistentList(taken_out(first, place), count - 1);
}
```

From [persistent_list.hpp](src/persistent_list.hpp).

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
/** Lets go of the nodes in a loop, for one inside the other would be too deep for a long list. */
~PersistentList() {
    while (first != nullptr && first.use_count() == 1) {
        std::shared_ptr<Node> next = std::move(first->next);
        first = std::move(next);
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [child.cpp](src/child.cpp) | Runs work that may overflow the call stack, in a child process. |
| [child.hpp](src/child.hpp) | Runs work that may overflow the call stack, without losing the demo. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows somebody who writes a letter, and wants to be able to go back to every earlier state of it. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [persistent_list.hpp](src/persistent_list.hpp) | A list that never changes. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_persistent_list.cpp](tests/test_persistent_list.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-persistent-list-v1](../04-persistent-list-v1) | with loops, for one type of element |
| [04-persistent-list-v2](../04-persistent-list-v2) | recursively, for one type of element |
| [04-persistent-list-v3](../04-persistent-list-v3) | with loops, for any type of element |
| **04-persistent-list-v4** | recursively, for any type of element (this project) |

---

Specialised. Before this: [Sparse Table](../../specialised/03-sparse-table-v1) · [All projects](../../index.md)

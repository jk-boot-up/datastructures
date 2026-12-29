# Skip List in C++

**A railway line with express trains above it: ride the fastest one as far as you can, then change to a slower one.**

![Skip List](docs/images/structure.svg)

A skip list: a sorted linked list with extra levels of forward pointers that skip over many nodes.

Every node is on level 0, the ordinary sorted list. About half are also on level 1, a quarter on level 2, and so on: a coin decides. A search starts on the highest level, moves forward while the next key is smaller, then drops one level, and repeats: about log2(n) steps on average, and n in the worst case, when the coin is unlucky.

The search is written recursively, and each call makes one move: forward to the next node, or down one level.

## The example

A train line with stopping and express services. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A train that stops everywhere | 16 stations in order of kilometre, in one sorted linked list |
| Express lines above it | level 4: Hailey Pinner |
| Ride the express, then change | find km 57: Marden after 3 steps, 6 calls deep: each call is one move, forward or down |
| A station opens, and one closes | insert Quarry at km 50: the coin puts it on 1 level, 2 pointers set |
| Any key that has an order | SkipList&lt;std::string, int>, from a name to its kilometre: Marden is at 57 |
| An unlucky coin | every toss is tails, so there is 1 level and no express: 13 steps to Marden again |
| Good days and bad days | find among 1,000: best 1, average 9.7, worst 24 steps |

- **[The story, step by step](docs/skip-list-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `find` | Search: the address of the value stored for key, or nullptr. Best O(1), average O(log n), worst O(n). |
| `insert` | Insertion: the coin decides how many levels the node is on; returns that. Average O(log n), worst O(n). |
| `remove` | Deletion: unlinks the node from every level it is on. True if it was there. Average O(log n), worst O(n). |

The demo measures it, and prints:

```text
find among 1,000: best 1, average 9.7, worst 24 steps
one sorted linked list: best 1, average 500.5, worst 1000 steps
find, insert and remove: O(log n) on average, O(n) if every toss is tails, which hardly ever happens
call stack: at most 34 calls deep, one for each move; the loop needs O(1)
space: 2031 forward pointers for 1,000 stations, about 2 each: O(n)
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `find`

```cpp
/** Search: the address of the value stored for key, or nullptr. Best O(1), average O(log n), worst O(n). */
const V *find(const K &key) const {
    const Node *found = find(top, level - 1, key);
    return holds(found, key) ? &found->value : nullptr;
}
```

From [skip_list.hpp](src/skip_list.hpp).

### `insert`

```cpp
/** Insertion: the coin decides how many levels the node is on; returns that. Average O(log n), worst O(n). */
int insert(const K &key, const V &value) {
    int height = 1;
    while (height < MAX_LEVEL && coin.heads()) {
        height++;
    }
    insert_with_levels(key, value, height);
    return height;
}
```

From [skip_list.hpp](src/skip_list.hpp).

### `remove`

```cpp
/** Deletion: unlinks the node from every level it is on. True if it was there. Average O(log n), worst O(n). */
bool remove(const K &key) {
    Node *removed = unlink(top, level - 1, key);
    while (level > 1 && top->forward[level - 1] == nullptr) {
        level--;
    }
    if (removed == nullptr) {
        return false;
    }
    delete removed;
    count--;
    return true;
}
```

From [skip_list.hpp](src/skip_list.hpp).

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
/** Insertion with a chosen number of levels. The same key twice is refused. */
void insert_with_levels(const K &key, const V &value, int height) {
    if (find(key) != nullptr) {
        throw std::invalid_argument("duplicate key");
    }
    if (height > level) {
        level = height;
    }
    Node *node = new Node(key, value, height);
    insert(top, level - 1, node);
    count++;
}
```

```cpp
/** The first node on the bottom level whose key is not smaller. */
static const Node *find(const Node *x, int i, const K &key) {
    if (is_before(x->forward[i], key)) {
        return find(x->forward[i], i, key);         /* forward on this level */
    }
    if (i > 0) {
        return find(x, i - 1, key);                 /* down one level */
    }
    return x->forward[0];                           /* base case: nowhere further to go */
}
```

## The files

| File | What is in it |
| --- | --- |
| [child.cpp](src/child.cpp) | Runs work that may overflow the call stack, in a child process. |
| [child.hpp](src/child.hpp) | Runs work that may overflow the call stack, without losing the demo. |
| [coin.hpp](src/coin.hpp) | A coin to toss when deciding how many levels a new node is on. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a train line whose express trains skip most stations, and what that does for a search. |
| [skip_list.hpp](src/skip_list.hpp) | A skip list: a sorted linked list with extra levels of forward pointers that skip over many nodes. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_skip_list.cpp](tests/test_skip_list.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-skip-list-v1](../04-skip-list-v1) | with loops, for one type of element |
| [04-skip-list-v2](../04-skip-list-v2) | recursively, for one type of element |
| [04-skip-list-v3](../04-skip-list-v3) | with loops, for any type of element |
| **04-skip-list-v4** | recursively, for any type of element (this project) |

---

Linked lists. Before this: [Circular Linked List](../../linked-lists/03-circular-linked-list-v1) · Next: [Stack](../../stacks-and-queues/01-stack-v1) · [All projects](../../index.md)

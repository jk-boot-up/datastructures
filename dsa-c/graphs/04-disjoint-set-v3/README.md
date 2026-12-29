# Disjoint Set (Union-Find) in C

**Islands get bridges, and we want to know at once: can I walk from this one to that one?**

![Disjoint Set (Union-Find)](docs/images/structure.svg)

Elements in groups that never overlap, for two questions: are these two in the same group, and make one group of these two.

Each element points at one above it, and the one at the top stands for the whole group. Two rules keep the way to the top short. When two groups are joined, the top of the smaller one goes below the top of the larger one. And after each search, all elements on the way point straight at the top. The set stores the addresses of the elements, which may be anything, and which the caller keeps.

## The example

Islands joined by bridges: are these two towns connected?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Eight islands without a bridge | each island is a group of its own: Ash \| Bay \| Cove \| Dale \| Elm \| Fern \| Glen \| Hill |
| Bridges are built | Ash and Bay get a bridge, and Bay goes below Ash, as top(those below): Ash(Bay) \| Cove \| Dale \| Elm \| Fern \| Glen \| Hill |
| Can I walk there | from Bay to Dale? go up from both: Ash and Ash, so yes |
| The smaller group goes below | a bridge from Elm to Bay: Elm is alone, and the other group has 4, so Elm goes below Ash |
| The way gets shorter | the same islands, but all bridges were built between groups of the same size: Ash(Bay Cove(Dale) Elm(Fern Glen(Hill))) |
| Any type of element | a set of structs: the top of Bay (7 beaches) is Ash (3 beaches) |
| Good days and bad days | 1,024 islands, always joined in groups of the same size, which is the worst that can happen |

- **[The story, step by step](docs/disjoint-set-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add` | Adds an element, which is a group of its own; its number is the size before. O(1). |
| `find_top` | The top of an element's group. Average almost O(1) over many searches, worst O(log n) for a single one. |
| `join` | Makes one group of two. Costs two searches, and O(1) after that. |

The demo measures it, and prints:

```text
each island looks for its top: best 0, average 2.0, worst 10 steps up
and once more: best 0, average 1.0, worst 1 steps up
find_top, connected and join: average almost O(1) over many, worst O(log n) for a single one
without the two rules, the islands could stand in one long line, and then it would be O(n)
space: O(n), two numbers for each island
```

## The operations in code

### `add`

```c
/** Adds an element, which is a group of its own; its number is the size before. O(1). */
Status add(DisjointSet *set, const void *element) {
    if (set->size == set->capacity) {
        return STATUS_OVERFLOW;
    }
    set->elements[set->size] = element;
    set->above[set->size] = set->size;
    set->members[set->size] = 1;
    set->size++;
    set->groups++;
    return STATUS_OK;
}
```

From [disjoint_set.c](src/disjoint_set.c).

### `find_top`

```c
/** The top of an element's group. Average almost O(1) over many searches, worst O(log n) for a single one. */
int find_top(DisjointSet *set, int number) {
    if (number < 0 || number >= set->size) {
        return NO_SUCH_ELEMENT;
    }
    int *above = set->above;
    int top = number;
    while (above[top] != top) {
        top = above[top];
    }
    while (above[number] != top) {              /* the same way again: all on it now point straight at the top */
        int next = above[number];
        above[number] = top;
        number = next;
    }
    return top;
}
```

From [disjoint_set.c](src/disjoint_set.c).

### `join`

```c
/** Makes one group of two. Costs two searches, and O(1) after that. */
Status join(DisjointSet *set, int a, int b) {
    int top = find_top(set, a), other = find_top(set, b);
    if (top == NO_SUCH_ELEMENT || other == NO_SUCH_ELEMENT) {
        return STATUS_NOT_FOUND;
    }
    if (top == other) {
        return STATUS_ALREADY_JOINED;
    }
    if (set->members[top] < set->members[other]) {
        int smaller = top;
        top = other;
        other = smaller;
    }
    set->above[other] = top;
    set->members[top] += set->members[other];
    set->groups--;
    return STATUS_OK;
}
```

From [disjoint_set.c](src/disjoint_set.c).

### The functions they use

```c
/** The operations on the groups, with the search written as two loops. */
#include "disjoint_set.h"

#include <stdlib.h>

Status create(DisjointSet *set, int capacity) {
    set->capacity = capacity;
    set->size = set->groups = 0;
    set->elements = malloc((size_t) capacity * sizeof *set->elements);
    set->above = malloc((size_t) capacity * sizeof *set->above);
    set->members = malloc((size_t) capacity * sizeof *set->members);
    if (set->elements == NULL || set->above == NULL || set->members == NULL) {
        destroy(set);
        return STATUS_NO_MEMORY;
    }
    return STATUS_OK;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows eight islands that get more and more bridges. |
| [disjoint_set.c](src/disjoint_set.c) | The operations on the groups, with the search written as two loops. |
| [disjoint_set.h](src/disjoint_set.h) | Elements in groups that never overlap, for two questions: are these two in the same group, and make one group of these two. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_disjoint_set.c](tests/test_disjoint_set.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-disjoint-set-v1](../04-disjoint-set-v1) | with loops, for one type of element |
| [04-disjoint-set-v2](../04-disjoint-set-v2) | recursively, for one type of element |
| **04-disjoint-set-v3** | with loops, for any type of element (this project) |
| [04-disjoint-set-v4](../04-disjoint-set-v4) | recursively, for any type of element |

---

Graphs. Before this: [Edge List](../../graphs/03-edge-list-v1) · Next: [Gap Buffer](../../strings/01-gap-buffer) · [All projects](../../index.md)

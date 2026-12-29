# Adjacency List in C++

**A city of one-way streets: each place keeps a list of the streets that begin there.**

![Adjacency List](docs/images/structure.svg)

A graph that keeps, for each vertex, a linked list of the edges that begin there.

The vertices are numbered from 0 in the order they come in. The edges have a direction: an edge from a to b says nothing about the way from b to a. Only edges that exist take up space.

The vertex type needs a default value, because new V[n] fills every place.

## The example

A city's one-way streets. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| One-way streets | each place has a list of the streets that begin there |
| Is there a street | from the Station to the Museum? yes, after 2 looks into the list of the Station |
| Where can I drive | from the Station, always straight on, and back only at a dead end: Station, Market, Park, Harbour, Museum |
| How far is it | first all places one street away, then two, then three: Station 0, Market 1, Museum 1, Park 2, Harbour 3, Castle never |
| A street is closed | no way from the Market to the Park now, so the drive is Station, Market, Museum, Park, Harbour |
| Any type of vertex | AdjacencyList&lt;Place>: Castle (900 visitors) -> Harbour (400 visitors) |
| Good days and bad days | 1,000 crossings with 3 streets each: is there a street?: best 1, average 2.0, worst 3 looks |

- **[The story, step by step](docs/adjacency-list-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add_vertex` | Adds a vertex without edges, and returns its number. Average O(1), worst O(n) when the arrays have to grow. |
| `add_edge` | Adds an edge at the end of a list. False if it was there already. O(d) for d edges that begin there. |
| `has_edge` | Best O(1), average and worst O(d) for d edges that begin there. |
| `remove_edge` | False if there was no such edge. O(d) for d edges that begin there. |
| `reachable_from` | All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and back only when there is none. Their numbers are written to order, which needs room for size() of them; returns how many there are. Each vertex and each edge is met once, so O(n + e) for n vertices and e edges. |
| `distances_from` | Writes to distance the fewest edges from a vertex to each other one, or -1 where no way leads: a breadth-first search, which looks at all vertices one edge away, then two, then three. The queue is an array, since each vertex enters it only once. O(n + e). |

The demo measures it, and prints:

```text
1,000 crossings with 3 streets each: is there a street?: best 1, average 2.0, worst 3 looks
add_vertex: O(1) on average; add_edge, has_edge and remove_edge: best O(1), worst O(d) for d streets that begin there
reachable_from and distances_from: O(n + e), for n places and e streets
space: O(n + e), only for streets that exist
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `add_vertex`

```cpp
/** Adds a vertex without edges, and returns its number. Average O(1), worst O(n) when the arrays have to grow. */
int add_vertex(const V &vertex) {
    if (count == capacity) {
        int more = capacity == 0 ? 4 : 2 * capacity;
        V *more_vertices = new V[more];
        Edge **more_first = new Edge *[more]();
        for (int i = 0; i < count; i++) {
            more_vertices[i] = vertices[i];
            more_first[i] = first[i];
        }
        delete[] vertices;
        delete[] first;
        vertices = more_vertices;
        first = more_first;
        capacity = more;
    }
    vertices[count] = vertex;
    return count++;
}
```

From [adjacency_list.hpp](src/adjacency_list.hpp).

### `add_edge`

```cpp
/** Adds an edge at the end of a list. False if it was there already. O(d) for d edges that begin there. */
bool add_edge(int from, int to) {
    Edge **place = find(from, to);
    if (*place != nullptr) {
        return false;
    }
    *place = new Edge{to};
    edge_count++;
    return true;
}
```

From [adjacency_list.hpp](src/adjacency_list.hpp).

### `has_edge`

```cpp
/** Best O(1), average and worst O(d) for d edges that begin there. */
bool has_edge(int from, int to) const {
    return *find(from, to) != nullptr;
}
```

From [adjacency_list.hpp](src/adjacency_list.hpp).

### `remove_edge`

```cpp
/** False if there was no such edge. O(d) for d edges that begin there. */
bool remove_edge(int from, int to) {
    Edge **place = find(from, to);
    Edge *gone = *place;
    if (gone == nullptr) {
        return false;
    }
    *place = gone->next;
    delete gone;
    edge_count--;
    return true;
}
```

From [adjacency_list.hpp](src/adjacency_list.hpp).

### `reachable_from`

```cpp
/**
 * All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and
 * back only when there is none. Their numbers are written to order, which needs room for size() of them; returns
 * how many there are. Each vertex and each edge is met once, so O(n + e) for n vertices and e edges.
 */
int reachable_from(int start, int *order) const {
    check(start);
    bool *seen = new bool[count]();
    int visited = visit(start, seen, order, 0);
    delete[] seen;
    return visited;
}
```

From [adjacency_list.hpp](src/adjacency_list.hpp).

### `distances_from`

```cpp
/**
 * Writes to distance the fewest edges from a vertex to each other one, or -1 where no way leads: a breadth-first
 * search, which looks at all vertices one edge away, then two, then three. The queue is an array, since each
 * vertex enters it only once. O(n + e).
 */
void distances_from(int start, int *distance) const {
    check(start);
    for (int i = 0; i < count; i++) {
        distance[i] = -1;
    }
    int *queue = new int[count];
    int in = 0;
    distance[start] = 0;
    queue[in++] = start;
    for (int out = 0; out < in; out++) {
        for (const Edge *e = first[queue[out]]; e != nullptr; e = e->next) {
            if (distance[e->to] == -1) {
                distance[e->to] = distance[queue[out]] + 1;
                queue[in++] = e->to;
            }
        }
    }
    delete[] queue;
}
```

From [adjacency_list.hpp](src/adjacency_list.hpp).

### The functions they use

```cpp
/** The pointer that points at an edge, or the empty one at the end of the list. */
Edge **find(int from, int to) const {
    check(from);
    check(to);
    Edge **place = &first[from];
    while (*place != nullptr && (*place)->to != to) {
        place = &(*place)->next;
    }
    return place;
}
```

```cpp
/** Visits a vertex and then each new one that an edge leads to, and returns how many have been visited by now. */
int visit(int vertex, bool *seen, int *order, int visited) const {
    seen[vertex] = true;
    order[visited++] = vertex;
    for (const Edge *e = first[vertex]; e != nullptr; e = e->next) {
        if (!seen[e->to]) {
            visited = visit(e->to, seen, order, visited);
        }
    }
    return visited;
}
```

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

## The files

| File | What is in it |
| --- | --- |
| [adjacency_list.hpp](src/adjacency_list.hpp) | A graph that keeps, for each vertex, a linked list of the edges that begin there. |
| [child.cpp](src/child.cpp) | Runs work that may overflow the call stack, in a child process. |
| [child.hpp](src/child.hpp) | Runs work that may overflow the call stack, without losing the demo. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a car through a city where every street is a one-way street. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_adjacency_list.cpp](tests/test_adjacency_list.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-adjacency-list-v1](../02-adjacency-list-v1) | with loops, for one type of element |
| [02-adjacency-list-v2](../02-adjacency-list-v2) | recursively, for one type of element |
| [02-adjacency-list-v3](../02-adjacency-list-v3) | with loops, for any type of element |
| **02-adjacency-list-v4** | recursively, for any type of element (this project) |

---

Graphs. Before this: [Adjacency Matrix](../../graphs/01-adjacency-matrix-v1) · Next: [Edge List](../../graphs/03-edge-list-v1) · [All projects](../../index.md)

# Adjacency List in C

**A city of one-way streets: each place keeps a list of the streets that begin there.**

![Adjacency List](docs/images/structure.svg)

A graph that keeps, for each vertex, a linked list of the edges that begin there.

The vertices are numbered from 0 in the order they come in. The edges have a direction: an edge from a to b says nothing about the way from b to a. Only edges that exist take up space. The graph stores the addresses of the vertices, which may be anything, and which the caller keeps.

## The example

A city's one-way streets. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| One-way streets | each place has a list of the streets that begin there |
| Is there a street | from the Station to the Museum? yes, after 2 looks into the list of the Station |
| Where can I drive | from the Station, always straight on, and back only at a dead end: Station, Market, Park, Harbour, Museum |
| How far is it | first all places one street away, then two, then three: Station 0, Market 1, Museum 1, Park 2, Harbour 3, Castle never |
| A street is closed | no way from the Market to the Park now, so the drive is Station, Market, Museum, Park, Harbour |
| Any type of vertex | a graph of structs: Castle (900 visitors) -> Harbour (400 visitors) |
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
| `add_vertex` | Adds a vertex without edges; its number is the size before. Average O(1), worst O(n) when the arrays grow. |
| `add_edge` | Adds an edge at the end of a list. O(d) for d edges that begin there. |
| `has_edge` | Best O(1), average and worst O(d) for d edges that begin there. |
| `remove_edge` | O(d) for d edges that begin there. |
| `reachable_from` | All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and back only when there is none. Each vertex and each edge is met once, so O(n + e) for n vertices and e edges. |
| `distances_from` | The fewest edges from a vertex to each other one, or -1 where no way leads: a breadth-first search, which looks at all vertices one edge away, then two, then three. The queue is an array, since each vertex enters it only once. O(n + e). |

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

```c
/** Adds a vertex without edges; its number is the size before. Average O(1), worst O(n) when the arrays grow. */
Status add_vertex(AdjacencyList *graph, const void *vertex) {
    if (graph->size == graph->capacity) {
        int more = graph->capacity == 0 ? 4 : 2 * graph->capacity;
        const void **vertices = realloc(graph->vertices, (size_t) more * sizeof *vertices);
        if (vertices == NULL) {
            return STATUS_NO_MEMORY;
        }
        graph->vertices = vertices;
        struct edge **first = realloc(graph->first, (size_t) more * sizeof *first);
        if (first == NULL) {
            return STATUS_NO_MEMORY;
        }
        graph->first = first;
        graph->capacity = more;
    }
    graph->vertices[graph->size] = vertex;
    graph->first[graph->size] = NULL;
    graph->size++;
    return STATUS_OK;
}
```

From [adjacency_list.c](src/adjacency_list.c).

### `add_edge`

```c
/** Adds an edge at the end of a list. O(d) for d edges that begin there. */
Status add_edge(AdjacencyList *graph, int from, int to) {
    if (!is_vertex(graph, from) || !is_vertex(graph, to)) {
        return STATUS_NO_SUCH_VERTEX;
    }
    struct edge **place = find(graph, from, to);
    if (*place != NULL) {
        return STATUS_ALREADY_IN;
    }
    struct edge *fresh = malloc(sizeof *fresh);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    fresh->to = to;
    fresh->next = NULL;
    *place = fresh;
    graph->edges++;
    return STATUS_OK;
}
```

From [adjacency_list.c](src/adjacency_list.c).

### `has_edge`

```c
/** Best O(1), average and worst O(d) for d edges that begin there. */
int has_edge(const AdjacencyList *graph, int from, int to) {
    return is_vertex(graph, from) && is_vertex(graph, to) && *find(graph, from, to) != NULL;
}
```

From [adjacency_list.c](src/adjacency_list.c).

### `remove_edge`

```c
/** O(d) for d edges that begin there. */
Status remove_edge(AdjacencyList *graph, int from, int to) {
    if (!has_edge(graph, from, to)) {
        return STATUS_NOT_FOUND;
    }
    struct edge **place = find(graph, from, to);
    struct edge *gone = *place;
    *place = gone->next;
    free(gone);
    graph->edges--;
    return STATUS_OK;
}
```

From [adjacency_list.c](src/adjacency_list.c).

### `reachable_from`

```c
/**
 * All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and
 * back only when there is none. Each vertex and each edge is met once, so O(n + e) for n vertices and e edges.
 */
Status reachable_from(const AdjacencyList *graph, int start, int *order, int *n) {
    *n = 0;
    if (!is_vertex(graph, start)) {
        return STATUS_NO_SUCH_VERTEX;
    }
    size_t size = (size_t) graph->size;
    unsigned char *seen = calloc(size, sizeof *seen);
    if (seen == NULL) {
        return STATUS_NO_MEMORY;
    }
    visit(graph, start, seen, order, n);
    free(seen);
    return STATUS_OK;
}
```

From [adjacency_list.c](src/adjacency_list.c).

### `distances_from`

```c
/**
 * The fewest edges from a vertex to each other one, or -1 where no way leads: a breadth-first search, which looks at
 * all vertices one edge away, then two, then three. The queue is an array, since each vertex enters it only once.
 * O(n + e).
 */
Status distances_from(const AdjacencyList *graph, int start, int *distance) {
    if (!is_vertex(graph, start)) {
        return STATUS_NO_SUCH_VERTEX;
    }
    int *queue = malloc((size_t) graph->size * sizeof *queue);
    if (queue == NULL) {
        return STATUS_NO_MEMORY;
    }
    for (int i = 0; i < graph->size; i++) {
        distance[i] = -1;
    }
    int in = 0;
    distance[start] = 0;
    queue[in++] = start;
    for (int out = 0; out < in; out++) {
        for (const struct edge *e = graph->first[queue[out]]; e != NULL; e = e->next) {
            if (distance[e->to] == -1) {
                distance[e->to] = distance[queue[out]] + 1;
                queue[in++] = e->to;
            }
        }
    }
    free(queue);
    return STATUS_OK;
}
```

From [adjacency_list.c](src/adjacency_list.c).

### The functions they use

```c
/** The graph's operations, with a recursive depth-first search. */
#include "adjacency_list.h"

#include <stdlib.h>

void create(AdjacencyList *graph) {
    graph->capacity = graph->size = graph->edges = 0;
    graph->vertices = NULL;
    graph->first = NULL;
}
```

```c
/** Visits a vertex and then each new one that an edge leads to. */
static void visit(const AdjacencyList *graph, int vertex, unsigned char *seen, int *order, int *n) {
    seen[vertex] = 1;
    order[(*n)++] = vertex;
    for (const struct edge *e = graph->first[vertex]; e != NULL; e = e->next) {
        if (!seen[e->to]) {
            visit(graph, e->to, seen, order, n);
        }
    }
}
```

```c
/** Runs work that may overflow the call stack, in a child process. */
#define _POSIX_C_SOURCE 200809L    /* for fork and waitpid */
#include "child.h"

#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

const char *run_in_child(void (*work)(void)) {
    fflush(stdout);                 /* so the child does not print the parent's buffered text again */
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

```c
const char *run_in_child(void (*work)(void)) {
    fflush(stdout);                 /* so the child does not print the parent's buffered text again */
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
| [adjacency_list.c](src/adjacency_list.c) | The graph's operations, with a recursive depth-first search. |
| [adjacency_list.h](src/adjacency_list.h) | A graph that keeps, for each vertex, a linked list of the edges that begin there. |
| [child.c](src/child.c) | Runs work that may overflow the call stack, in a child process. |
| [child.h](src/child.h) | Runs work that may overflow the call stack, without losing the demo. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a car through a city where every street is a one-way street. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_adjacency_list.c](tests/test_adjacency_list.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-adjacency-list-v1](../02-adjacency-list-v1) | with loops, for one type of element |
| [02-adjacency-list-v2](../02-adjacency-list-v2) | recursively, for one type of element |
| [02-adjacency-list-v3](../02-adjacency-list-v3) | with loops, for any type of element |
| **02-adjacency-list-v4** | recursively, for any type of element (this project) |

---

Graphs. Before this: [Adjacency Matrix](../../graphs/01-adjacency-matrix-v1) · Next: [Edge List](../../graphs/03-edge-list-v1) · [All projects](../../index.md)

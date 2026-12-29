# Adjacency Matrix in C

**Five friends in a table: one look tells whether two of them know each other.**

![Adjacency Matrix](docs/images/structure.svg)

A graph as a table: one row and one column for each vertex, and a mark in each cell whose two vertices have an edge between them.

The vertices are numbered from 0 in the order they come in. The edges have no direction, so each one is marked twice: in the row of the one vertex and in the row of the other. The graph stores the addresses of the vertices, which may be anything, and which the caller keeps.

## The example

Which of five friends know each other. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Who knows whom | five people, with a row and a column for each, and an x where two know each other |
| One look is enough | does Ann know Cat? row Ann, column Cat: yes |
| Every x is there twice | Dan meets Eve, so there is an x in row Dan and one in row Eve |
| All friends of one | Cat knows Ann, Ben, Dan |
| How news travels | Ann hears some news, and everybody tells it on: Ann, Ben, Cat, Dan, Eve |
| Any type of vertex | a graph of structs: Ann from Oslo knows Ben from Rome |
| Good days and bad days | 1,000 people with 10 friends each: do these two know each other? always 1 look |

- **[The story, step by step](docs/adjacency-matrix-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `create` | A graph without vertices, and with room for a fixed number of them. O(capacity squared). |
| `add_vertex` | Adds a vertex without edges; its number is the size before. O(1). |
| `add_edge` | O(1). |
| `remove_edge` | O(1). |
| `has_edge` | A single look into the table. O(1). |
| `neighbours` | All vertices that have an edge with this one. The whole row is read, so O(n). |
| `reachable_from` | All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and back only when there is none. Each row is read once, so O(n squared). |

The demo measures it, and prints:

```text
has_edge, add_edge and remove_edge: O(1), always
neighbours: O(n), and reachable_from: O(n squared), for n people
space: O(n squared), 1,000,000 cells here, and only 10,000 of them have an x
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `create`

```c
/** A graph without vertices, and with room for a fixed number of them. O(capacity squared). */
Status create(AdjacencyMatrix *graph, int capacity) {
    graph->capacity = capacity;
    graph->size = 0;
    graph->edge = calloc((size_t) capacity * (size_t) capacity, sizeof *graph->edge);
    graph->vertices = malloc((size_t) capacity * sizeof *graph->vertices);
    if (graph->edge == NULL || graph->vertices == NULL) {
        destroy(graph);
        return STATUS_NO_MEMORY;
    }
    return STATUS_OK;
}
```

From [adjacency_matrix.c](src/adjacency_matrix.c).

### `add_vertex`

```c
/** Adds a vertex without edges; its number is the size before. O(1). */
Status add_vertex(AdjacencyMatrix *graph, const void *vertex) {
    if (graph->size == graph->capacity) {
        return STATUS_OVERFLOW;
    }
    graph->vertices[graph->size++] = vertex;
    return STATUS_OK;
}
```

From [adjacency_matrix.c](src/adjacency_matrix.c).

### `add_edge`

```c
/** O(1). */
Status add_edge(AdjacencyMatrix *graph, int a, int b) {
    return set(graph, a, b, 1);
}
```

From [adjacency_matrix.c](src/adjacency_matrix.c).

### `remove_edge`

```c
/** O(1). */
Status remove_edge(AdjacencyMatrix *graph, int a, int b) {
    return set(graph, a, b, 0);
}
```

From [adjacency_matrix.c](src/adjacency_matrix.c).

### `has_edge`

```c
/** A single look into the table. O(1). */
int has_edge(const AdjacencyMatrix *graph, int a, int b) {
    return is_vertex(graph, a) && is_vertex(graph, b) && *cell(graph, a, b);
}
```

From [adjacency_matrix.c](src/adjacency_matrix.c).

### `neighbours`

```c
/** All vertices that have an edge with this one. The whole row is read, so O(n). */
Status neighbours(const AdjacencyMatrix *graph, int vertex, int *found, int *n) {
    *n = 0;
    if (!is_vertex(graph, vertex)) {
        return STATUS_NO_SUCH_VERTEX;
    }
    for (int other = 0; other < graph->size; other++) {
        if (*cell(graph, vertex, other)) {
            found[(*n)++] = other;
        }
    }
    return STATUS_OK;
}
```

From [adjacency_matrix.c](src/adjacency_matrix.c).

### The functions they use

```c
/** The graph's operations, with a recursive search. */
#include "adjacency_matrix.h"

#include <stdlib.h>

/** A graph without vertices, and with room for a fixed number of them. O(capacity squared). */
Status create(AdjacencyMatrix *graph, int capacity) {
    graph->capacity = capacity;
    graph->size = 0;
    graph->edge = calloc((size_t) capacity * (size_t) capacity, sizeof *graph->edge);
    graph->vertices = malloc((size_t) capacity * sizeof *graph->vertices);
    if (graph->edge == NULL || graph->vertices == NULL) {
        destroy(graph);
        return STATUS_NO_MEMORY;
    }
    return STATUS_OK;
}
```

```c
/** Visits a vertex and then each new neighbour. */
static void visit(const AdjacencyMatrix *graph, int vertex, unsigned char *seen, int *order, int *n) {
    seen[vertex] = 1;
    order[(*n)++] = vertex;
    for (int other = 0; other < graph->size; other++) {
        if (*cell(graph, vertex, other) && !seen[other]) {
            visit(graph, other, seen, order, n);
        }
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [adjacency_matrix.c](src/adjacency_matrix.c) | The graph's operations, with a recursive search. |
| [adjacency_matrix.h](src/adjacency_matrix.h) | A graph as a table: one row and one column for each vertex, and a mark in each cell whose two vertices have an edge between them. |
| [demo.c](src/demo.c) | Follows five friends, who knows whom, and how a piece of news travels between them. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_adjacency_matrix.c](tests/test_adjacency_matrix.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-adjacency-matrix-v1](../01-adjacency-matrix-v1) | with loops, for one type of element |
| [01-adjacency-matrix-v2](../01-adjacency-matrix-v2) | recursively, for one type of element |
| [01-adjacency-matrix-v3](../01-adjacency-matrix-v3) | with loops, for any type of element |
| **01-adjacency-matrix-v4** | recursively, for any type of element (this project) |

---

Graphs. Before this: [Fibonacci Heap](../../heaps/07-fibonacci-heap-v1) · Next: [Adjacency List](../../graphs/02-adjacency-list-v1) · [All projects](../../index.md)

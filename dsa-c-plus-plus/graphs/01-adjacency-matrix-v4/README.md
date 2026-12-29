# Adjacency Matrix in C++

**Five friends in a table: one look tells whether two of them know each other.**

![Adjacency Matrix](docs/images/structure.svg)

A graph as a table: one row and one column for each vertex, and a mark in each cell whose two vertices have an edge between them.

The vertices are numbered from 0 in the order they come in. The edges have no direction, so each one is marked twice: in the row of the one vertex and in the row of the other.

The vertex type needs a default value, because new V[capacity] fills every place.

## The example

Which of five friends know each other. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Who knows whom | five people, with a row and a column for each, and an x where two know each other |
| One look is enough | does Ann know Cat? row Ann, column Cat: yes |
| Every x is there twice | Dan meets Eve, so there is an x in row Dan and one in row Eve |
| All friends of one | Cat knows Ann, Ben, Dan |
| How news travels | Ann hears some news, and everybody tells it on: Ann, Ben, Cat, Dan, Eve |
| Any type of vertex | AdjacencyMatrix&lt;Person>: Ann from Oslo knows Ben from Rome |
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
| `AdjacencyMatrix` | A graph without vertices, and with room for a fixed number of them. O(capacity squared). |
| `add_vertex` | Adds a vertex without edges, and returns its number. O(1). |
| `add_edge` | O(1). |
| `remove_edge` | O(1). |
| `has_edge` | A single look into the table. O(1). |
| `neighbours` | Writes the numbers of all vertices that have an edge with this one to found, which needs room for size() of them, and returns how many there are. The whole row is read, so O(n). |
| `reachable_from` | All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and back only when there is none. Written to order as in neighbours. Each row is read once, so O(n squared). |

The demo measures it, and prints:

```text
has_edge, add_edge and remove_edge: O(1), always
neighbours: O(n), and reachable_from: O(n squared), for n people
space: O(n squared), 1,000,000 cells here, and only 10,000 of them have an x
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `AdjacencyMatrix`

```cpp
/** A graph without vertices, and with room for a fixed number of them. O(capacity squared). */
explicit AdjacencyMatrix(int capacity)
    : capacity(capacity), edge(new bool[static_cast<size_t>(capacity) * capacity]()), vertices(new V[capacity]) {
}
```

From [adjacency_matrix.hpp](src/adjacency_matrix.hpp).

### `add_vertex`

```cpp
/** Adds a vertex without edges, and returns its number. O(1). */
int add_vertex(const V &vertex) {
    if (count == capacity) {
        throw std::overflow_error("overflow: the table has no more rows");
    }
    vertices[count] = vertex;
    return count++;
}
```

From [adjacency_matrix.hpp](src/adjacency_matrix.hpp).

### `add_edge`

```cpp
/** O(1). */
void add_edge(int a, int b) {
    set(a, b, true);
}
```

From [adjacency_matrix.hpp](src/adjacency_matrix.hpp).

### `remove_edge`

```cpp
/** O(1). */
void remove_edge(int a, int b) {
    set(a, b, false);
}
```

From [adjacency_matrix.hpp](src/adjacency_matrix.hpp).

### `has_edge`

```cpp
/** A single look into the table. O(1). */
bool has_edge(int a, int b) const {
    check(a);
    check(b);
    return cell(a, b);
}
```

From [adjacency_matrix.hpp](src/adjacency_matrix.hpp).

### `neighbours`

```cpp
/**
 * Writes the numbers of all vertices that have an edge with this one to found, which needs room for size() of
 * them, and returns how many there are. The whole row is read, so O(n).
 */
int neighbours(int vertex, int *found) const {
    check(vertex);
    int n = 0;
    for (int other = 0; other < count; other++) {
        if (cell(vertex, other)) {
            found[n++] = other;
        }
    }
    return n;
}
```

From [adjacency_matrix.hpp](src/adjacency_matrix.hpp).

### The functions they use

```cpp
/** Visits a vertex and then each new neighbour, and returns how many have been visited by now. */
int visit(int vertex, bool *seen, int *order, int visited) const {
    seen[vertex] = true;
    order[visited++] = vertex;
    for (int other = 0; other < count; other++) {
        if (cell(vertex, other) && !seen[other]) {
            visited = visit(other, seen, order, visited);
        }
    }
    return visited;
}
```

## The files

| File | What is in it |
| --- | --- |
| [adjacency_matrix.hpp](src/adjacency_matrix.hpp) | A graph as a table: one row and one column for each vertex, and a mark in each cell whose two vertices have an edge between them. |
| [demo.cpp](src/demo.cpp) | Follows five friends, who knows whom, and how a piece of news travels between them. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_adjacency_matrix.cpp](tests/test_adjacency_matrix.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-adjacency-matrix-v1](../01-adjacency-matrix-v1) | with loops, for one type of element |
| [01-adjacency-matrix-v2](../01-adjacency-matrix-v2) | recursively, for one type of element |
| [01-adjacency-matrix-v3](../01-adjacency-matrix-v3) | with loops, for any type of element |
| **01-adjacency-matrix-v4** | recursively, for any type of element (this project) |

---

Graphs. Before this: [Fibonacci Heap](../../heaps/07-fibonacci-heap-v1) · Next: [Adjacency List](../../graphs/02-adjacency-list-v1) · [All projects](../../index.md)

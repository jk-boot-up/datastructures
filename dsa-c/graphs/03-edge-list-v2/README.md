# Edge List in C

**All roads in one list, sorted by length, to plan the shortest cable for five villages.**

![Edge List](docs/images/structure.svg)

A graph as one list of all its edges, each with its length.

The vertices are numbered from 0 in the order they come in. The edges have no direction, and stand in one array, in no special order until they are sorted by their length. The graph stores the addresses of the vertices, which may be anything, and which the caller keeps.

## The example

Every road with its length, sorted for planning cables. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Every road with its length | five villages and 7 roads, each with its length in kilometres, just one after another: |
| Is there a road | from Elm to Dale? yes, at place 4, after 5 looks from the front |
| The shortest road first | now the list is sorted by the length: Ash-Cove 3, Bay-Cove 4, Ash-Bay 5, Dale-Elm 6, Bay-Dale 7, Cove-Dale 8, Cove-Elm 9 |
| The cable gets planned | each village needs the cable, and it should be as short as possible |
| A road is closed | the road from Ash to Cove is taken out, and the last one in the list goes to its place |
| Any type of vertex | a graph of structs: Ash (300 people) and Bay (120 people), 5 km |
| Good days and bad days | 1,000 roads, and each is looked for once: best 1, average 500.5, worst 1000 looks |

- **[The story, step by step](docs/edge-list-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add_vertex` | One more vertex; its number is the size before. Average O(1), worst O(n) when the array has to grow. |
| `add_edge` | One more entry at the end. Average O(1), worst O(e) when the array has to grow. |
| `find_edge` | The place of an edge in the list, or -1. The list is read from the front, so O(e). |
| `remove_edge` | The last edge takes the empty place. O(e) to find it, then O(1). |
| `sort_by_length` | Puts the shortest edge first: a heap sort. The list is made a heap with the longest edge in front, which then changes places with the last one, again and again. O(e log e), without extra space. |
| `shortest_network` | The shortest edges that connect everything that can be connected. The list is sorted, and then each edge is taken whose two ends are not connected yet. Every vertex has the number of its group, and when two groups are connected, one of them gets the number of the other. O(e log e + n squared). |

The demo measures it, and prints:

```text
1,000 roads, and each is looked for once: best 1, average 500.5, worst 1000 looks
add_edge: O(1) on average, for the entry goes to the end
find_edge, remove_edge and all roads of one village: best O(1), average and worst O(e) for e roads
sort_by_length: O(e log e); shortest_network: O(e log e + n squared) for n villages
space: O(n + e), just one entry for each road, and nothing is simpler
```

## The operations in code

### `add_vertex`

```c
/** One more vertex; its number is the size before. Average O(1), worst O(n) when the array has to grow. */
Status add_vertex(EdgeList *graph, const void *vertex) {
    if (graph->size == graph->capacity) {
        int more = graph->capacity == 0 ? 4 : 2 * graph->capacity;
        const void **vertices = realloc(graph->vertices, (size_t) more * sizeof *vertices);
        if (vertices == NULL) {
            return STATUS_NO_MEMORY;
        }
        graph->vertices = vertices;
        graph->capacity = more;
    }
    graph->vertices[graph->size++] = vertex;
    return STATUS_OK;
}
```

From [edge_list.c](src/edge_list.c).

### `add_edge`

```c
/** One more entry at the end. Average O(1), worst O(e) when the array has to grow. */
Status add_edge(EdgeList *graph, int a, int b, int length) {
    if (a < 0 || a >= graph->size || b < 0 || b >= graph->size) {
        return STATUS_NO_SUCH_VERTEX;
    }
    if (graph->edge_count == graph->edge_capacity) {
        int more = graph->edge_capacity == 0 ? 4 : 2 * graph->edge_capacity;
        Edge *edges = realloc(graph->edges, (size_t) more * sizeof *edges);
        if (edges == NULL) {
            return STATUS_NO_MEMORY;
        }
        graph->edges = edges;
        graph->edge_capacity = more;
    }
    graph->edges[graph->edge_count++] = (Edge) {a, b, length};
    return STATUS_OK;
}
```

From [edge_list.c](src/edge_list.c).

### `find_edge`

```c
/** The place of an edge in the list, or -1. The list is read from the front, so O(e). */
int find_edge(const EdgeList *graph, int a, int b) {
    for (int i = 0; i < graph->edge_count; i++) {
        Edge e = graph->edges[i];
        if ((e.a == a && e.b == b) || (e.a == b && e.b == a)) {
            return i;
        }
    }
    return -1;
}
```

From [edge_list.c](src/edge_list.c).

### `remove_edge`

```c
/** The last edge takes the empty place. O(e) to find it, then O(1). */
Status remove_edge(EdgeList *graph, int a, int b) {
    int place = find_edge(graph, a, b);
    if (place == -1) {
        return STATUS_NOT_FOUND;
    }
    graph->edges[place] = graph->edges[--graph->edge_count];
    return STATUS_OK;
}
```

From [edge_list.c](src/edge_list.c).

### `sort_by_length`

```c
/**
 * Puts the shortest edge first: a heap sort. The list is made a heap with the longest edge in front, which then
 * changes places with the last one, again and again. O(e log e), without extra space.
 */
void sort_by_length(EdgeList *graph) {
    Edge *edges = graph->edges;
    for (int i = graph->edge_count / 2 - 1; i >= 0; i--) {
        sink(edges, i, graph->edge_count);
    }
    for (int last = graph->edge_count - 1; last > 0; last--) {
        Edge longest = edges[0];
        edges[0] = edges[last];
        edges[last] = longest;
        sink(edges, 0, last);
    }
}
```

From [edge_list.c](src/edge_list.c).

### `shortest_network`

```c
/**
 * The shortest edges that connect everything that can be connected. The list is sorted, and then each edge is taken
 * whose two ends are not connected yet. Every vertex has the number of its group, and when two groups are connected,
 * one of them gets the number of the other. O(e log e + n squared).
 */
Status shortest_network(EdgeList *graph, Edge *network, int *n) {
    *n = 0;
    if (graph->size == 0) {
        return STATUS_OK;
    }
    int *group = malloc((size_t) graph->size * sizeof *group);
    if (group == NULL) {
        return STATUS_NO_MEMORY;
    }
    sort_by_length(graph);
    for (int i = 0; i < graph->size; i++) {
        group[i] = i;
    }
    for (int i = 0; i < graph->edge_count; i++) {
        int one = group[graph->edges[i].a], other = group[graph->edges[i].b];
        if (one == other) {
            continue;                           /* these two are connected already */
        }
        network[(*n)++] = graph->edges[i];
        for (int k = 0; k < graph->size; k++) {
            if (group[k] == other) {
                group[k] = one;
            }
        }
    }
    free(group);
    return STATUS_OK;
}
```

From [edge_list.c](src/edge_list.c).

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows the planning of a cable that runs along the roads and reaches five villages. |
| [edge_list.c](src/edge_list.c) | The graph's operations. |
| [edge_list.h](src/edge_list.h) | A graph as one list of all its edges, each with its length. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_edge_list.c](tests/test_edge_list.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-edge-list-v1](../03-edge-list-v1) | with loops, for one type of element |
| **03-edge-list-v2** | with loops, for any type of element (this project) |

---

Graphs. Before this: [Adjacency List](../../graphs/02-adjacency-list-v1) · Next: [Disjoint Set (Union-Find)](../../graphs/04-disjoint-set-v1) · [All projects](../../index.md)

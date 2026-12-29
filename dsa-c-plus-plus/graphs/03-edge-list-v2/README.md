# Edge List in C++

**All roads in one list, sorted by length, to plan the shortest cable for five villages.**

![Edge List](docs/images/structure.svg)

A graph as one list of all its edges, each with its length.

The vertices are numbered from 0 in the order they come in. The edges have no direction, and stand in one array, in no special order until they are sorted by their length.

The vertex type needs a default value, because new V[capacity] fills every place.

## The example

Every road with its length, sorted for planning cables. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Every road with its length | five villages and 7 roads, each with its length in kilometres, just one after another: |
| Is there a road | from Elm to Dale? yes, at place 4, after 5 looks from the front |
| The shortest road first | now the list is sorted by the length: Ash-Cove 3, Bay-Cove 4, Ash-Bay 5, Dale-Elm 6, Bay-Dale 7, Cove-Dale 8, Cove-Elm 9 |
| The cable gets planned | each village needs the cable, and it should be as short as possible |
| A road is closed | the road from Ash to Cove is taken out, and the last one in the list goes to its place |
| Any type of vertex | EdgeList&lt;Village>: Ash (300 people) and Bay (120 people), 5 km |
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
| `add_vertex` | Returns the number of the new vertex. O(1). |
| `add_edge` | One more entry at the end. Average O(1), worst O(e) when the array has to grow. |
| `find` | The place of an edge in the list, or -1. The list is read from the front, so O(e). |
| `remove_edge` | The last edge takes the empty place. False if there was no such edge. O(e) to find it, then O(1). |
| `sort_by_length` | Puts the shortest edge first: a heap sort. The list is made a heap with the longest edge in front, which then changes places with the last one, again and again. O(e log e), without extra space. |
| `shortest_network` | The shortest edges that connect everything that can be connected. They are written to network, which needs room for one less than there are vertices; returns how many there are. The list is sorted, and then each edge is taken whose two ends are not connected yet. Every vertex has the number of its group, and when two groups are connected, one of them gets the number of the other. O(e log e + n squared). |

The demo measures it, and prints:

```text
1,000 roads, and each is looked for once: best 1, average 500.5, worst 1000 looks
add_edge: O(1) on average, for the entry goes to the end
find, remove_edge and all roads of one village: best O(1), average and worst O(e) for e roads
sort_by_length: O(e log e); shortest_network: O(e log e + n squared) for n villages
space: O(n + e), just one entry for each road, and nothing is simpler
```

## The operations in code

### `add_vertex`

```cpp
/** Returns the number of the new vertex. O(1). */
int add_vertex(const V &vertex) {
    if (count == capacity) {
        throw std::overflow_error("overflow: there is no room for another vertex");
    }
    vertices[count] = vertex;
    return count++;
}
```

From [edge_list.hpp](src/edge_list.hpp).

### `add_edge`

```cpp
/** One more entry at the end. Average O(1), worst O(e) when the array has to grow. */
void add_edge(int a, int b, int length) {
    check(a, count);
    check(b, count);
    if (edge_count == room) {
        room = room == 0 ? 4 : 2 * room;
        Edge *more = new Edge[room];
        for (int i = 0; i < edge_count; i++) {
            more[i] = list[i];
        }
        delete[] list;
        list = more;
    }
    list[edge_count++] = {a, b, length};
}
```

From [edge_list.hpp](src/edge_list.hpp).

### `find`

```cpp
/** The place of an edge in the list, or -1. The list is read from the front, so O(e). */
int find(int a, int b) const {
    for (int i = 0; i < edge_count; i++) {
        const Edge &e = list[i];
        if ((e.a == a && e.b == b) || (e.a == b && e.b == a)) {
            return i;
        }
    }
    return -1;
}
```

From [edge_list.hpp](src/edge_list.hpp).

### `remove_edge`

```cpp
/** The last edge takes the empty place. False if there was no such edge. O(e) to find it, then O(1). */
bool remove_edge(int a, int b) {
    int place = find(a, b);
    if (place == -1) {
        return false;
    }
    list[place] = list[--edge_count];
    return true;
}
```

From [edge_list.hpp](src/edge_list.hpp).

### `sort_by_length`

```cpp
/**
 * Puts the shortest edge first: a heap sort. The list is made a heap with the longest edge in front, which then
 * changes places with the last one, again and again. O(e log e), without extra space.
 */
void sort_by_length() {
    for (int i = edge_count / 2 - 1; i >= 0; i--) {
        sink(i, edge_count);
    }
    for (int last = edge_count - 1; last > 0; last--) {
        Edge longest = list[0];
        list[0] = list[last];
        list[last] = longest;
        sink(0, last);
    }
}
```

From [edge_list.hpp](src/edge_list.hpp).

### `shortest_network`

```cpp
/**
 * The shortest edges that connect everything that can be connected. They are written to network, which needs room
 * for one less than there are vertices; returns how many there are. The list is sorted, and then each edge is
 * taken whose two ends are not connected yet. Every vertex has the number of its group, and when two groups are
 * connected, one of them gets the number of the other. O(e log e + n squared).
 */
int shortest_network(Edge *network) {
    sort_by_length();
    int *group = new int[count];
    for (int i = 0; i < count; i++) {
        group[i] = i;
    }
    int taken = 0;
    for (int i = 0; i < edge_count; i++) {
        int one = group[list[i].a], other = group[list[i].b];
        if (one == other) {
            continue;                       /* these two are connected already */
        }
        network[taken++] = list[i];
        for (int k = 0; k < count; k++) {
            if (group[k] == other) {
                group[k] = one;
            }
        }
    }
    delete[] group;
    return taken;
}
```

From [edge_list.hpp](src/edge_list.hpp).

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows the planning of a cable that runs along the roads and reaches five villages. |
| [edge_list.hpp](src/edge_list.hpp) | A graph as one list of all its edges, each with its length. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_edge_list.cpp](tests/test_edge_list.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-edge-list-v1](../03-edge-list-v1) | with loops, for one type of element |
| **03-edge-list-v2** | with loops, for any type of element (this project) |

---

Graphs. Before this: [Adjacency List](../../graphs/02-adjacency-list-v1) · Next: [Disjoint Set (Union-Find)](../../graphs/04-disjoint-set-v1) · [All projects](../../index.md)

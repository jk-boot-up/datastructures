# Edge List in Java

**All roads in one list, sorted by length, to plan the shortest cable for five villages.**

![Edge List](docs/images/structure.svg)

A graph as one list of all its edges, each with its length.

The vertices are numbered from 0 in the order they come in. The edges have no direction, and stand in one array, in no special order until they are sorted by their length.

## The example

Every road with its length, sorted for planning cables. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Every road with its length | five villages and 7 roads, each with its length in kilometres, just one after another: |
| Is there a road | from Elm to Dale? yes, at place 4, after 5 looks from the front |
| The shortest road first | now the list is sorted by the length: Ash-Cove 3, Bay-Cove 4, Ash-Bay 5, Dale-Elm 6, Bay-Dale 7, Cove-Dale 8, Cove-Elm 9 |
| The cable gets planned | each village needs the cable, and it should be as short as possible |
| A road is closed | the road from Ash to Cove is taken out, and the last one in the list goes to its place |
| Any type of vertex | GenericEdgeList&lt;Village>: Ash (300 people) and Bay (120 people), 5 km |
| Good days and bad days | 1,000 roads, and each is looked for once: best 1, average 500.5, worst 1,000 looks |

- **[The story, step by step](docs/edge-list-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `addVertex` | O(1). |
| `addEdge` | One more entry at the end. Average O(1), worst O(e) when the array has to grow. |
| `find` | The place of an edge in the list, or -1. The list is read from the front, so O(e). |
| `removeEdge` | The last edge takes the empty place. O(e) to find it, then O(1). |
| `sortByLength` | Puts the shortest edge first: a heap sort. The list is made a heap with the longest edge in front, which then changes places with the last one, again and again. O(e log e), without extra space. |
| `shortestNetwork` | The shortest edges that connect everything that can be connected. The list is sorted, and then each edge is taken whose two ends are not connected yet. Every vertex has the number of its group, and when two groups are connected, one of them gets the number of the other. O(e log e + n squared). |

The demo measures it, and prints:

```text
1,000 roads, and each is looked for once: best 1, average 500.5, worst 1,000 looks
addEdge: O(1) on average, for the entry goes to the end
find, removeEdge and all roads of one village: best O(1), average and worst O(e) for e roads
sortByLength: O(e log e); shortestNetwork: O(e log e + n squared) for n villages
space: O(n + e), just one entry for each road, and nothing is simpler
```

## The operations in code

### `addVertex`

```java
/** O(1). @return the number of the new vertex */
public int addVertex(V vertex) {
    if (size == vertices.length) {
        throw new IllegalStateException("overflow: there is only room for " + size + " vertices");
    }
    vertices[size] = vertex;
    return size++;
}
```

From [GenericEdgeList.java](src/main/java/com/jk/explore/edgelistgeneric/GenericEdgeList.java).

### `addEdge`

```java
/** One more entry at the end. Average O(1), worst O(e) when the array has to grow. */
public void addEdge(int a, int b, int length) {
    check(a, size);
    check(b, size);
    if (edgeCount == edges.length) {
        Edge[] more = new Edge[2 * edgeCount];
        for (int i = 0; i < edgeCount; i++) {
            more[i] = edges[i];
        }
        edges = more;
    }
    edges[edgeCount++] = new Edge(a, b, length);
}
```

From [GenericEdgeList.java](src/main/java/com/jk/explore/edgelistgeneric/GenericEdgeList.java).

### `find`

```java
/** The place of an edge in the list, or -1. The list is read from the front, so O(e). */
public int find(int a, int b) {
    for (int i = 0; i < edgeCount; i++) {
        steps.look();
        Edge e = edges[i];
        if (e.a() == a && e.b() == b || e.a() == b && e.b() == a) {
            return i;
        }
    }
    return -1;
}
```

From [GenericEdgeList.java](src/main/java/com/jk/explore/edgelistgeneric/GenericEdgeList.java).

### `removeEdge`

```java
/** The last edge takes the empty place. O(e) to find it, then O(1). @return false if there was no such edge */
public boolean removeEdge(int a, int b) {
    int place = find(a, b);
    if (place == -1) {
        return false;
    }
    edges[place] = edges[--edgeCount];
    edges[edgeCount] = null;
    return true;
}
```

From [GenericEdgeList.java](src/main/java/com/jk/explore/edgelistgeneric/GenericEdgeList.java).

### `sortByLength`

```java
/**
 * Puts the shortest edge first: a heap sort. The list is made a heap with the longest edge in front, which then
 * changes places with the last one, again and again. O(e log e), without extra space.
 */
public void sortByLength() {
    for (int i = edgeCount / 2 - 1; i >= 0; i--) {
        sink(i, edgeCount);
    }
    for (int last = edgeCount - 1; last > 0; last--) {
        Edge longest = edges[0];
        edges[0] = edges[last];
        edges[last] = longest;
        sink(0, last);
    }
}
```

From [GenericEdgeList.java](src/main/java/com/jk/explore/edgelistgeneric/GenericEdgeList.java).

### `shortestNetwork`

```java
/**
 * The shortest edges that connect everything that can be connected. The list is sorted, and then each edge is taken
 * whose two ends are not connected yet. Every vertex has the number of its group, and when two groups are
 * connected, one of them gets the number of the other. O(e log e + n squared).
 */
public Edge[] shortestNetwork() {
    sortByLength();
    int[] group = new int[size];
    for (int i = 0; i < size; i++) {
        group[i] = i;
    }
    Edge[] taken = new Edge[size];
    int n = 0;
    for (int i = 0; i < edgeCount; i++) {
        int one = group[edges[i].a()];
        int other = group[edges[i].b()];
        if (one == other) {
            continue;                       // these two are connected already
        }
        taken[n++] = edges[i];
        for (int k = 0; k < size; k++) {
            if (group[k] == other) {
                group[k] = one;
            }
        }
    }
    Edge[] network = new Edge[n];
    for (int i = 0; i < n; i++) {
        network[i] = taken[i];
    }
    return network;
}
```

From [GenericEdgeList.java](src/main/java/com/jk/explore/edgelistgeneric/GenericEdgeList.java).

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/edgelistgeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Edge.java](src/main/java/com/jk/explore/edgelistgeneric/Edge.java) | An edge between two vertices, which are given by their numbers, and its length. |
| [GenericEdgeList.java](src/main/java/com/jk/explore/edgelistgeneric/GenericEdgeList.java) | A graph as one list of all its edges, each with its length. |
| [GenericEdgeListDemo.java](src/main/java/com/jk/explore/edgelistgeneric/GenericEdgeListDemo.java) | Follows the planning of a cable that runs along the roads and reaches five villages. |
| [Lines.java](src/main/java/com/jk/explore/edgelistgeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/edgelistgeneric/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [StepCounter.java](src/main/java/com/jk/explore/edgelistgeneric/StepCounter.java) | Counts what a graph operation costs, so the demo prints real numbers instead of claims. |
| [Village.java](src/main/java/com/jk/explore/edgelistgeneric/Village.java) | A village: a type of our own. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/edgelistgeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericEdgeListTest.java](src/test/java/com/jk/explore/edgelistgeneric/GenericEdgeListTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-edge-list-v1](../03-edge-list-v1) | with loops, for one type of element |
| **03-edge-list-v2** | with loops, for any type of element (this project) |

---

Graphs. Before this: [Adjacency List](../../graphs/02-adjacency-list-v1) · Next: [Disjoint Set (Union-Find)](../../graphs/04-disjoint-set-v1) · [All projects](../../index.md)

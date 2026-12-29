# Adjacency List in Java

**A city of one-way streets: each place keeps a list of the streets that begin there.**

![Adjacency List](docs/images/structure.svg)

A graph that keeps, for each vertex, a linked list of the edges that begin there.

The vertices are numbered from 0 in the order they come in. The edges have a direction: an edge from a to b says nothing about the way from b to a. Only edges that exist take up space.

## The example

A city's one-way streets. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| One-way streets | each place has a list of the streets that begin there |
| Is there a street | from the Station to the Museum? yes, after 2 looks into the list of the Station |
| Where can I drive | from the Station, always straight on, and back only at a dead end: Station, Market, Park, Harbour, Museum |
| How far is it | first all places one street away, then two, then three: Station 0, Market 1, Museum 1, Park 2, Harbour 3, Castle never |
| A street is closed | no way from the Market to the Park now, so the drive is Station, Market, Museum, Park, Harbour |
| Any type of vertex | GenericRecursiveAdjacencyList&lt;Place>: Castle (900 visitors) -> Harbour (400 visitors) |
| Good days and bad days | 1,000 crossings with 3 streets each: is there a street? best 1, average 2.0, worst 3 looks |

- **[The story, step by step](docs/adjacency-list-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `addVertex` | Adds a vertex without edges. Average O(1), worst O(n) when the arrays have to grow. |
| `addEdge` | Adds an edge at the end of a list. O(d) for d edges that begin there. |
| `hasEdge` | Best O(1), average and worst O(d) for d edges that begin there. |
| `removeEdge` | O(d) for d edges that begin there. |
| `reachableFrom` | All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and back only when there is none. Each vertex and each edge is met once, so O(n + e) for n vertices and e edges. |
| `distancesFrom` | The fewest edges from a vertex to each other one, or -1 where no way leads: a breadth-first search, which looks at all vertices one edge away, then two, then three. The queue is an array, since each vertex enters it only once. O(n + e). |

The demo measures it, and prints:

```text
1,000 crossings with 3 streets each: is there a street? best 1, average 2.0, worst 3 looks
addVertex: O(1) on average; addEdge, hasEdge and removeEdge: best O(1), worst O(d) for d streets that begin there
reachableFrom and distancesFrom: O(n + e), for n places and e streets
space: O(n + e), only for streets that exist
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `addVertex`

```java
/** Adds a vertex without edges. Average O(1), worst O(n) when the arrays have to grow. @return its number */
public int addVertex(V vertex) {
    if (size == vertices.length) {
        V[] moreVertices = array(2 * size);
        Edge[] moreFirst = new Edge[2 * size];
        for (int i = 0; i < size; i++) {
            moreVertices[i] = vertices[i];
            moreFirst[i] = first[i];
        }
        vertices = moreVertices;
        first = moreFirst;
    }
    vertices[size] = vertex;
    return size++;
}
```

From [GenericRecursiveAdjacencyList.java](src/main/java/com/jk/explore/adjacencylistgenericrecursive/GenericRecursiveAdjacencyList.java).

### `addEdge`

```java
/** Adds an edge at the end of a list. O(d) for d edges that begin there. @return false if it was there already */
public boolean addEdge(int from, int to) {
    check(from);
    check(to);
    Edge last = null;
    for (Edge e = first[from]; e != null; e = e.next) {
        if (look(e).to == to) {
            return false;
        }
        last = e;
    }
    if (last == null) {
        first[from] = new Edge(to);
    } else {
        last.next = new Edge(to);
    }
    edges++;
    return true;
}
```

From [GenericRecursiveAdjacencyList.java](src/main/java/com/jk/explore/adjacencylistgenericrecursive/GenericRecursiveAdjacencyList.java).

### `hasEdge`

```java
/** Best O(1), average and worst O(d) for d edges that begin there. */
public boolean hasEdge(int from, int to) {
    check(from);
    check(to);
    for (Edge e = first[from]; e != null; e = e.next) {
        if (look(e).to == to) {
            return true;
        }
    }
    return false;
}
```

From [GenericRecursiveAdjacencyList.java](src/main/java/com/jk/explore/adjacencylistgenericrecursive/GenericRecursiveAdjacencyList.java).

### `removeEdge`

```java
/** O(d) for d edges that begin there. @return false if there was no such edge */
public boolean removeEdge(int from, int to) {
    check(from);
    check(to);
    Edge before = null;
    for (Edge e = first[from]; e != null; e = e.next) {
        if (look(e).to == to) {
            if (before == null) {
                first[from] = e.next;
            } else {
                before.next = e.next;
            }
            edges--;
            return true;
        }
        before = e;
    }
    return false;
}
```

From [GenericRecursiveAdjacencyList.java](src/main/java/com/jk/explore/adjacencylistgenericrecursive/GenericRecursiveAdjacencyList.java).

### `reachableFrom`

```java
/**
 * All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and
 * back only when there is none. Each vertex and each edge is met once, so O(n + e) for n vertices and e edges.
 */
public int[] reachableFrom(int start) {
    check(start);
    boolean[] seen = new boolean[size];
    int[] order = new int[size];
    return firstOf(order, visit(start, seen, order, 0));
}
```

From [GenericRecursiveAdjacencyList.java](src/main/java/com/jk/explore/adjacencylistgenericrecursive/GenericRecursiveAdjacencyList.java).

### `distancesFrom`

```java
/**
 * The fewest edges from a vertex to each other one, or -1 where no way leads: a breadth-first search, which looks
 * at all vertices one edge away, then two, then three. The queue is an array, since each vertex enters it only once.
 * O(n + e).
 */
public int[] distancesFrom(int start) {
    check(start);
    int[] distance = new int[size];
    for (int i = 0; i < size; i++) {
        distance[i] = -1;
    }
    int[] queue = new int[size];
    int in = 0;
    distance[start] = 0;
    queue[in++] = start;
    for (int out = 0; out < in; out++) {
        for (Edge e = first[queue[out]]; e != null; e = e.next) {
            if (distance[look(e).to] == -1) {
                distance[e.to] = distance[queue[out]] + 1;
                queue[in++] = e.to;
            }
        }
    }
    return distance;
}
```

From [GenericRecursiveAdjacencyList.java](src/main/java/com/jk/explore/adjacencylistgenericrecursive/GenericRecursiveAdjacencyList.java).

### The functions they use

```java
/** Visits a vertex and then each new one that an edge leads to. @return how many have been visited by now */
private int visit(int vertex, boolean[] seen, int[] order, int visited) {
    steps.enter();
    seen[vertex] = true;
    order[visited++] = vertex;
    for (Edge e = first[vertex]; e != null; e = e.next) {
        if (!seen[look(e).to]) {
            visited = visit(e.to, seen, order, visited);
        }
    }
    steps.exit();
    return visited;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/adjacencylistgenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Edge.java](src/main/java/com/jk/explore/adjacencylistgenericrecursive/Edge.java) | An edge in the list of the vertex where it begins. |
| [GenericRecursiveAdjacencyList.java](src/main/java/com/jk/explore/adjacencylistgenericrecursive/GenericRecursiveAdjacencyList.java) | A graph that keeps, for each vertex, a linked list of the edges that begin there. |
| [GenericRecursiveAdjacencyListDemo.java](src/main/java/com/jk/explore/adjacencylistgenericrecursive/GenericRecursiveAdjacencyListDemo.java) | Follows a car through a city where every street is a one-way street. |
| [Lines.java](src/main/java/com/jk/explore/adjacencylistgenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Place.java](src/main/java/com/jk/explore/adjacencylistgenericrecursive/Place.java) | A place in the city: a type of our own. |
| [StepCounter.java](src/main/java/com/jk/explore/adjacencylistgenericrecursive/StepCounter.java) | Counts what a graph operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/adjacencylistgenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveAdjacencyListTest.java](src/test/java/com/jk/explore/adjacencylistgenericrecursive/GenericRecursiveAdjacencyListTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-adjacency-list-v1](../02-adjacency-list-v1) | with loops, for one type of element |
| [02-adjacency-list-v2](../02-adjacency-list-v2) | recursively, for one type of element |
| [02-adjacency-list-v3](../02-adjacency-list-v3) | with loops, for any type of element |
| **02-adjacency-list-v4** | recursively, for any type of element (this project) |

---

Graphs. Before this: [Adjacency Matrix](../../graphs/01-adjacency-matrix-v1) · Next: [Edge List](../../graphs/03-edge-list-v1) · [All projects](../../index.md)

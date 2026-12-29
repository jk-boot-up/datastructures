# Adjacency Matrix in Java

**Five friends in a table: one look tells whether two of them know each other.**

![Adjacency Matrix](docs/images/structure.svg)

A graph as a table: one row and one column for each vertex, and a mark in each cell whose two vertices have an edge between them.

The vertices are numbered from 0 in the order they come in. The edges have no direction, so each one is marked twice: in the row of the one vertex and in the row of the other.

## The example

Which of five friends know each other. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Who knows whom | five people, with a row and a column for each, and an x where two know each other |
| One look is enough | does Ann know Cat? row Ann, column Cat: yes |
| Every x is there twice | Dan meets Eve, so there is an x in row Dan and one in row Eve |
| All friends of one | Cat knows Ann, Ben, Dan |
| How news travels | Ann hears some news, and everybody tells it on: Ann, Ben, Cat, Dan, Eve |
| Any type of vertex | GenericRecursiveAdjacencyMatrix&lt;Person>: Ann from Oslo knows Ben from Rome |
| Good days and bad days | 1,000 people with 10 friends each: do these two know each other? always 1 look |

- **[The story, step by step](docs/adjacency-matrix-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `GenericRecursiveAdjacencyMatrix` | A graph without vertices, and with room for a fixed number of them. O(capacity squared). |
| `addVertex` | Adds a vertex without edges. O(1). |
| `addEdge` | O(1). |
| `removeEdge` | O(1). |
| `hasEdge` | A single look into the table. O(1). |
| `neighbours` | The numbers of all vertices that have an edge with this one. The whole row is read, so O(n). |
| `reachableFrom` | All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and back only when there is none. Each row is read once, so O(n squared). |

The demo measures it, and prints:

```text
hasEdge, addEdge and removeEdge: O(1), always
neighbours: O(n), and reachableFrom: O(n squared), for n people
space: O(n squared), 1,000,000 cells here, and only 10,000 of them have an x
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `GenericRecursiveAdjacencyMatrix`

```java
/** A graph without vertices, and with room for a fixed number of them. O(capacity squared). */
@SuppressWarnings("unchecked")
public GenericRecursiveAdjacencyMatrix(int capacity) {
    edge = new boolean[capacity][capacity];
    vertices = (V[]) new Object[capacity];
}
```

From [GenericRecursiveAdjacencyMatrix.java](src/main/java/com/jk/explore/adjacencymatrixgenericrecursive/GenericRecursiveAdjacencyMatrix.java).

### `addVertex`

```java
/**
 * Adds a vertex without edges. O(1).
 *
 * @return its number
 * @throws IllegalStateException "overflow" when there is no room left
 */
public int addVertex(V vertex) {
    if (size == vertices.length) {
        throw new IllegalStateException("overflow: the table has only " + size + " rows");
    }
    vertices[size] = vertex;
    return size++;
}
```

From [GenericRecursiveAdjacencyMatrix.java](src/main/java/com/jk/explore/adjacencymatrixgenericrecursive/GenericRecursiveAdjacencyMatrix.java).

### `addEdge`

```java
/** O(1). */
public void addEdge(int a, int b) {
    set(a, b, true);
}
```

From [GenericRecursiveAdjacencyMatrix.java](src/main/java/com/jk/explore/adjacencymatrixgenericrecursive/GenericRecursiveAdjacencyMatrix.java).

### `removeEdge`

```java
/** O(1). */
public void removeEdge(int a, int b) {
    set(a, b, false);
}
```

From [GenericRecursiveAdjacencyMatrix.java](src/main/java/com/jk/explore/adjacencymatrixgenericrecursive/GenericRecursiveAdjacencyMatrix.java).

### `hasEdge`

```java
/** A single look into the table. O(1). */
public boolean hasEdge(int a, int b) {
    check(a);
    check(b);
    return look(a, b);
}
```

From [GenericRecursiveAdjacencyMatrix.java](src/main/java/com/jk/explore/adjacencymatrixgenericrecursive/GenericRecursiveAdjacencyMatrix.java).

### `neighbours`

```java
/** The numbers of all vertices that have an edge with this one. The whole row is read, so O(n). */
public int[] neighbours(int vertex) {
    check(vertex);
    int[] found = new int[size];
    int n = 0;
    for (int other = 0; other < size; other++) {
        if (look(vertex, other)) {
            found[n++] = other;
        }
    }
    return firstOf(found, n);
}
```

From [GenericRecursiveAdjacencyMatrix.java](src/main/java/com/jk/explore/adjacencymatrixgenericrecursive/GenericRecursiveAdjacencyMatrix.java).

### The functions they use

```java
/** Visits a vertex and then each new neighbour. @return how many have been visited by now */
private int visit(int vertex, boolean[] seen, int[] order, int visited) {
    steps.enter();
    seen[vertex] = true;
    order[visited++] = vertex;
    for (int other = 0; other < size; other++) {
        if (look(vertex, other) && !seen[other]) {
            visited = visit(other, seen, order, visited);
        }
    }
    steps.exit();
    return visited;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/adjacencymatrixgenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveAdjacencyMatrix.java](src/main/java/com/jk/explore/adjacencymatrixgenericrecursive/GenericRecursiveAdjacencyMatrix.java) | A graph as a table: one row and one column for each vertex, and a mark in each cell whose two vertices have an edge between them. |
| [GenericRecursiveAdjacencyMatrixDemo.java](src/main/java/com/jk/explore/adjacencymatrixgenericrecursive/GenericRecursiveAdjacencyMatrixDemo.java) | Follows five friends, who knows whom, and how a piece of news travels between them. |
| [Lines.java](src/main/java/com/jk/explore/adjacencymatrixgenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Person.java](src/main/java/com/jk/explore/adjacencymatrixgenericrecursive/Person.java) | Somebody in the group: a type of our own. |
| [StepCounter.java](src/main/java/com/jk/explore/adjacencymatrixgenericrecursive/StepCounter.java) | Counts what a graph operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/adjacencymatrixgenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveAdjacencyMatrixTest.java](src/test/java/com/jk/explore/adjacencymatrixgenericrecursive/GenericRecursiveAdjacencyMatrixTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-adjacency-matrix-v1](../01-adjacency-matrix-v1) | with loops, for one type of element |
| [01-adjacency-matrix-v2](../01-adjacency-matrix-v2) | recursively, for one type of element |
| [01-adjacency-matrix-v3](../01-adjacency-matrix-v3) | with loops, for any type of element |
| **01-adjacency-matrix-v4** | recursively, for any type of element (this project) |

---

Graphs. Before this: [Fibonacci Heap](../../heaps/07-fibonacci-heap-v1) · Next: [Adjacency List](../../graphs/02-adjacency-list-v1) · [All projects](../../index.md)

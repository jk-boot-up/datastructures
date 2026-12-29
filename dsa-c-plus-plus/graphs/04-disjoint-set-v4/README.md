# Disjoint Set (Union-Find) in C++

**Islands get bridges, and we want to know at once: can I walk from this one to that one?**

![Disjoint Set (Union-Find)](docs/images/structure.svg)

Elements in groups that never overlap, for two questions: are these two in the same group, and make one group of these two.

Each element points at one above it, and the one at the top stands for the whole group. Two rules keep the way to the top short. When two groups are joined, the top of the smaller one goes below the top of the larger one. And after each search, all elements on the way point straight at the top.

The element type needs a default value, because new V[capacity] fills every place.

## The example

Islands joined by bridges: are these two towns connected?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Eight islands without a bridge | each island is a group of its own: Ash \| Bay \| Cove \| Dale \| Elm \| Fern \| Glen \| Hill |
| Bridges are built | Ash and Bay get a bridge, and Bay goes below Ash, as top(those below): Ash(Bay) \| Cove \| Dale \| Elm \| Fern \| Glen \| Hill |
| Can I walk there | from Bay to Dale? go up from both: Ash and Ash, so yes |
| The smaller group goes below | a bridge from Elm to Bay: Elm is alone, and the other group has 4, so Elm goes below Ash |
| The way gets shorter | the same islands, but all bridges were built between groups of the same size: Ash(Bay Cove(Dale) Elm(Fern Glen(Hill))) |
| Any type of element | DisjointSet&lt;Island>: the top of Bay (7 beaches) is Ash (3 beaches) |
| Good days and bad days | 1,024 islands, always joined in groups of the same size, which is the worst that can happen |

- **[The story, step by step](docs/disjoint-set-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add` | Adds an element, which is a group of its own, and returns its number. O(1). |
| `find` | The top of an element's group. Average almost O(1) over many searches, worst O(log n) for a single one. |
| `join` | Makes one group of two. False if they were in the same group. Costs two searches, and O(1) after that. |

The demo measures it, and prints:

```text
each island looks for its top: best 0, average 2.0, worst 10 steps up
and once more: best 0, average 1.0, worst 1 steps up
find, connected and join: average almost O(1) over many, worst O(log n) for a single one
without the two rules, the islands could stand in one long line, and then it would be O(n)
space: O(n), two numbers for each island
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `add`

```cpp
/** Adds an element, which is a group of its own, and returns its number. O(1). */
int add(const V &element) {
    if (count == capacity) {
        throw std::overflow_error("overflow: there is no room for another element");
    }
    elements[count] = element;
    aboves[count] = count;
    counts[count] = 1;
    group_count++;
    return count++;
}
```

From [disjoint_set.hpp](src/disjoint_set.hpp).

### `find`

```cpp
/** The top of an element's group. Average almost O(1) over many searches, worst O(log n) for a single one. */
int find(int number) {
    check(number);
    if (aboves[number] != number) {         /* base case: the top points at itself */
        aboves[number] = find(aboves[number]);
    }
    return aboves[number];
}
```

From [disjoint_set.hpp](src/disjoint_set.hpp).

### `join`

```cpp
/** Makes one group of two. False if they were in the same group. Costs two searches, and O(1) after that. */
bool join(int a, int b) {
    int top = find(a), other = find(b);
    if (top == other) {
        return false;
    }
    if (counts[top] < counts[other]) {
        int smaller = top;
        top = other;
        other = smaller;
    }
    aboves[other] = top;
    counts[top] += counts[other];
    group_count--;
    return true;
}
```

From [disjoint_set.hpp](src/disjoint_set.hpp).

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows eight islands that get more and more bridges. |
| [disjoint_set.hpp](src/disjoint_set.hpp) | Elements in groups that never overlap, for two questions: are these two in the same group, and make one group of these two. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_disjoint_set.cpp](tests/test_disjoint_set.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-disjoint-set-v1](../04-disjoint-set-v1) | with loops, for one type of element |
| [04-disjoint-set-v2](../04-disjoint-set-v2) | recursively, for one type of element |
| [04-disjoint-set-v3](../04-disjoint-set-v3) | with loops, for any type of element |
| **04-disjoint-set-v4** | recursively, for any type of element (this project) |

---

Graphs. Before this: [Edge List](../../graphs/03-edge-list-v1) · Next: [Gap Buffer](../../strings/01-gap-buffer) · [All projects](../../index.md)

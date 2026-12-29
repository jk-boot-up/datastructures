# Sparse Table in Java

**The coldest day in any range of a year, always after two looks.**

![Sparse Table](docs/images/structure.svg)

The coldest day in any range of days, always after two looks.

The answers for all ranges of 1, 2, 4, 8, ... days are worked out before, each from two answers for half as many days. Any other range is covered by two of these ranges. They may overlap, for a day that is looked at twice is still the coldest one. The temperatures must not change after that.

The table is filled recursively, and each call makes one row out of the row before.

## The example

The coldest day in any range of a year's temperatures. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| The coldest day from here to there | eight days, 0 to 7, and their temperatures in degrees: 5 3 6 1 4 2 7 3 |
| Work out some answers before | the lowest temperature of each 1, 2, 4 and 8 days in a row: |
| Two answers are enough | day 1 to day 6 are six days, and there is no row for six, but there is one for four |
| A whole year | the coldest of the 91 days from day 90 to day 180: day 93 with 5 degrees, after 2 looks |
| Good days and bad days | 1,000 ranges of the year, with the table: best 2, average 2.0, worst 2 looks |

- **[The story, step by step](docs/sparse-table-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `RecursiveSparseTable` | Works out all rows. O(n log n) for n days. |
| `coldestDay` | The coldest day from one day to another, both included; the first one if there are several. Always O(1). |

The demo measures it, and prints:

```text
1,000 ranges of the year, with the table: best 2, average 2.0, worst 2 looks
and to read all days of these ranges: best 1, average 95.2, worst 346 looks
coldestDay: always O(1), however long the range is
to make the table: always O(n log n), and so is its space
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `RecursiveSparseTable`

```java
/** Works out all rows. O(n log n) for n days. */
public RecursiveSparseTable(int... temperatures) {
    this.temperatures = new int[temperatures.length];
    for (int day = 0; day < temperatures.length; day++) {
        this.temperatures[day] = temperatures[day];
    }
    coldest = new int[power(temperatures.length) + 1][];
    fill(0);
}
```

From [RecursiveSparseTable.java](src/main/java/com/jk/explore/sparsetablerecursive/RecursiveSparseTable.java).

### `coldestDay`

```java
/** The coldest day from one day to another, both included; the first one if there are several. Always O(1). */
public int coldestDay(int from, int to) {
    if (from < 0 || to < from || to >= temperatures.length) {
        throw new IndexOutOfBoundsException("days " + from + " to " + to + " of " + temperatures.length);
    }
    int[] row = coldest[power(to - from + 1)];
    int width = temperatures.length - row.length + 1;       // how many days each range of this row has
    steps.look();
    steps.look();
    return colder(row[from], row[to - width + 1]);          // from the first day on, and up to the last day
}
```

From [RecursiveSparseTable.java](src/main/java/com/jk/explore/sparsetablerecursive/RecursiveSparseTable.java).

### The functions they use

```java
/** Makes one row, and leaves the rows after it to the next call. */
private void fill(int k) {
    steps.enter();
    if (k < coldest.length) {
        coldest[k] = new int[temperatures.length - (1 << k) + 1];
        for (int day = 0; day < coldest[k].length; day++) {
            coldest[k][day] = k == 0 ? day : colder(coldest[k - 1][day], coldest[k - 1][day + (1 << k - 1)]);
        }
        fill(k + 1);
    }
    steps.exit();
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/sparsetablerecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/sparsetablerecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/sparsetablerecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [RecursiveSparseTable.java](src/main/java/com/jk/explore/sparsetablerecursive/RecursiveSparseTable.java) | The coldest day in any range of days, always after two looks. |
| [RecursiveSparseTableDemo.java](src/main/java/com/jk/explore/sparsetablerecursive/RecursiveSparseTableDemo.java) | Follows somebody who has written down the temperature of every day of a year. |
| [StepCounter.java](src/main/java/com/jk/explore/sparsetablerecursive/StepCounter.java) | Counts what a question costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/sparsetablerecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [RecursiveSparseTableTest.java](src/test/java/com/jk/explore/sparsetablerecursive/RecursiveSparseTableTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-sparse-table-v1](../03-sparse-table-v1) | with loops, for one type of element |
| **03-sparse-table-v2** | recursively, for one type of element (this project) |

---

Specialised. Before this: [Sparse Matrix](../../specialised/02-sparse-matrix) · Next: [Persistent List](../../specialised/04-persistent-list-v1) · [All projects](../../index.md)

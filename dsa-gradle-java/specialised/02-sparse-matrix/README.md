# Sparse Matrix in Java

**A huge table that is nearly all zeros, so only the other numbers are stored.**

![Sparse Matrix](docs/images/structure.svg)

A large table of numbers in which nearly all are zero, so only the others are stored.

The entries stand one row after another, and in each row in the order of the columns. A small list tells where each row begins. The matrix is made once, from all its entries, and does not change after that.

## The example

Who follows whom among a million users, mostly nobody. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Who follows whom | a row for each user, and a column for each one they may follow |
| Store only what is there | so write down only the entries, one row after another: Ben 1, Eve 2, Cat 1, Ann 1, Eve 1, Ann 2, Ben 1, Eve 1 |
| Whom does Fay follow? | the entries from 6 up to 8: Ben, Eve |
| Who follows Eve? | the entries of a column are all over the list, so change over the rows and the columns, once |
| How much is there to read? | posts each day: Ann 3, Ben 1, Cat 4, Dan 9, Eve 2, Fay 5 |
| Good days and bad days | 1,000 users who follow up to 63 others: 31,020 entries, and a full table would have a million places |

- **[The story, step by step](docs/sparse-matrix-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `of` | Makes a matrix from its entries, in any order. O(r + c + e) for e entries. |
| `get` | The number at a place, by halves in its row. O(log k) for k entries in the row. |
| `times` | For each row: every number times the number of its column, added up. Zeros add nothing. O(r + e). |
| `turned` | The matrix with rows and columns changed over. O(r + c + e). |

The demo measures it, and prints:

```text
1,000 times, does this one follow that one: best 0, average 4.2, worst 6 looks
get: best O(1), average and worst O(log k) for k entries in the row, and in a full table it is always O(1)
all entries of a row: O(k); times: always O(r + e) for r rows and e entries, not O(r c)
of and turned: always O(r + c + e)
space: O(r + e), and nothing for the zeros
```

## The operations in code

### `of`

```java
/** Makes a matrix from its entries, in any order. O(r + c + e) for e entries. */
public static SparseMatrix of(int rows, int columns, Entry... entries) {
    int[] starts = new int[columns + 1];
    for (Entry e : entries) {
        if (e.row() < 0 || e.row() >= rows || e.column() < 0 || e.column() >= columns) {
            throw new IndexOutOfBoundsException("no such place: " + e);
        }
        starts[e.column() + 1]++;
    }
    addUp(starts);
    int[] next = copyOf(starts);
    int[] rowOf = new int[entries.length];
    int[] values = new int[entries.length];
    for (Entry e : entries) {                               // one column after another
        int place = next[e.column()]++;
        rowOf[place] = e.row();
        values[place] = e.value();
    }
    SparseMatrix matrix = new SparseMatrix(columns, rows, starts, rowOf, values).turned();
    for (int r = 0; r < rows; r++) {
        for (int i = matrix.starts[r] + 1; i < matrix.starts[r + 1]; i++) {
            if (matrix.columnOf[i] == matrix.columnOf[i - 1]) {
                throw new IllegalArgumentException("two entries for row " + r + ", column " + matrix.columnOf[i]);
            }
        }
    }
    return matrix;
}
```

From [SparseMatrix.java](src/main/java/com/jk/explore/sparsematrix/SparseMatrix.java).

### `get`

```java
/** The number at a place, by halves in its row. O(log k) for k entries in the row. */
public int get(int row, int column) {
    if (row < 0 || row >= rows || column < 0 || column >= columns) {
        throw new IndexOutOfBoundsException("row " + row + ", column " + column);
    }
    int low = starts[row];
    int high = starts[row + 1] - 1;
    while (low <= high) {
        int middle = (low + high) / 2;
        steps.look();
        if (columnOf[middle] == column) {
            return values[middle];
        }
        if (columnOf[middle] < column) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return 0;
}
```

From [SparseMatrix.java](src/main/java/com/jk/explore/sparsematrix/SparseMatrix.java).

### `times`

```java
/** For each row: every number times the number of its column, added up. Zeros add nothing. O(r + e). */
public long[] times(int... numbers) {
    if (numbers.length != columns) {
        throw new IllegalArgumentException("one number for each column, please");
    }
    long[] sums = new long[rows];
    for (int r = 0; r < rows; r++) {
        for (int i = starts[r]; i < starts[r + 1]; i++) {
            steps.look();
            sums[r] += (long) values[i] * numbers[columnOf[i]];
        }
    }
    return sums;
}
```

From [SparseMatrix.java](src/main/java/com/jk/explore/sparsematrix/SparseMatrix.java).

### `turned`

```java
/** The matrix with rows and columns changed over. O(r + c + e). */
public SparseMatrix turned() {
    int[] turnedStarts = new int[columns + 1];
    for (int column : columnOf) {
        turnedStarts[column + 1]++;
    }
    addUp(turnedStarts);
    int[] next = copyOf(turnedStarts);
    int[] rowOf = new int[values.length];
    int[] turnedValues = new int[values.length];
    for (int r = 0; r < rows; r++) {
        for (int i = starts[r]; i < starts[r + 1]; i++) {
            steps.look();
            int place = next[columnOf[i]]++;                // the rows come in order, so they stay in order
            rowOf[place] = r;
            turnedValues[place] = values[i];
        }
    }
    return new SparseMatrix(columns, rows, turnedStarts, rowOf, turnedValues);
}
```

From [SparseMatrix.java](src/main/java/com/jk/explore/sparsematrix/SparseMatrix.java).

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/sparsematrix/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Entry.java](src/main/java/com/jk/explore/sparsematrix/Entry.java) | One number of the matrix that is not zero, and where it is. |
| [Lines.java](src/main/java/com/jk/explore/sparsematrix/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [SparseMatrix.java](src/main/java/com/jk/explore/sparsematrix/SparseMatrix.java) | A large table of numbers in which nearly all are zero, so only the others are stored. |
| [SparseMatrixDemo.java](src/main/java/com/jk/explore/sparsematrix/SparseMatrixDemo.java) | Follows a social network that stores who follows whom. |
| [StepCounter.java](src/main/java/com/jk/explore/sparsematrix/StepCounter.java) | Counts what a question costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/sparsematrix/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [SparseMatrixTest.java](src/test/java/com/jk/explore/sparsematrix/SparseMatrixTest.java) | The tests: every behaviour of the structure, and its edge cases |

---

Specialised. Before this: [Bit Set](../../specialised/01-bit-set) · Next: [Sparse Table](../../specialised/03-sparse-table-v1) · [All projects](../../index.md)

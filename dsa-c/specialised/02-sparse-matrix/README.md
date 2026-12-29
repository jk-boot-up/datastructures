# Sparse Matrix in C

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
| Good days and bad days | 1,000 users who follow up to 63 others: 31020 entries, and a full table would have a million places |

- **[The story, step by step](docs/sparse-matrix-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `create` | Makes a matrix from its entries, in any order. O(r + c + e) for e entries. |
| `get` | The number at a place, by halves in its row. O(log k) for k entries in the row. |
| `times` | For each row: every number times the number of its column, added up. Zeros add nothing. O(r + e). |
| `turn` | O(r + c + e). |

The demo measures it, and prints:

```text
1,000 times, does this one follow that one: best 0, average 4.2, worst 6 looks
get: best O(1), average and worst O(log k) for k entries in the row, and in a full table it is always O(1)
all entries of a row: O(k); times: always O(r + e) for r rows and e entries, not O(r c)
create and turn: always O(r + c + e)
space: O(r + e), and nothing for the zeros
```

## The operations in code

### `create`

```c
/** Makes a matrix from its entries, in any order. O(r + c + e) for e entries. */
Status create(SparseMatrix *matrix, int rows, int columns, const struct entry *entries, int count) {
    SparseMatrix by_column;
    Status status = make_room(&by_column, columns, rows, count);
    for (int i = 0; i < count && status == STATUS_OK; i++) {
        if (entries[i].row < 0 || entries[i].row >= rows || entries[i].column < 0 || entries[i].column >= columns) {
            status = STATUS_NO_SUCH_PLACE;
        } else {
            by_column.starts[entries[i].column + 1]++;
        }
    }
    if (status == STATUS_OK) {
        add_up(&by_column);
        for (int i = 0; i < count; i++) {               /* first one column after another, as if the matrix was turned */
            put(&by_column, entries[i].column, entries[i].row, entries[i].value);
        }
        move_back(&by_column);
        status = turn(&by_column, matrix);
        for (int r = 0; r < rows && status == STATUS_OK; r++) {
            for (int i = matrix->starts[r] + 1; i < matrix->starts[r + 1]; i++) {
                if (matrix->column_of[i] == matrix->column_of[i - 1]) {
                    status = STATUS_TWICE;
                }
            }
        }
        if (status == STATUS_TWICE) {
            destroy(matrix);
        }
    }
    destroy(&by_column);
    return status;
}
```

From [sparse_matrix.c](src/sparse_matrix.c).

### `get`

```c
/** The number at a place, by halves in its row. O(log k) for k entries in the row. */
int get(const SparseMatrix *matrix, int row, int column) {
    if (row < 0 || row >= matrix->rows) {
        return 0;
    }
    int low = matrix->starts[row], high = matrix->starts[row + 1] - 1;
    while (low <= high) {
        int middle = (low + high) / 2;
        if (matrix->column_of[middle] == column) {
            return matrix->values[middle];
        }
        if (matrix->column_of[middle] < column) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return 0;
}
```

From [sparse_matrix.c](src/sparse_matrix.c).

### `times`

```c
/** For each row: every number times the number of its column, added up. Zeros add nothing. O(r + e). */
void times(const SparseMatrix *matrix, const int *numbers, long *sums) {
    for (int r = 0; r < matrix->rows; r++) {
        sums[r] = 0;
        for (int i = matrix->starts[r]; i < matrix->starts[r + 1]; i++) {
            sums[r] += (long) matrix->values[i] * numbers[matrix->column_of[i]];
        }
    }
}
```

From [sparse_matrix.c](src/sparse_matrix.c).

### `turn`

```c
/** O(r + c + e). */
Status turn(const SparseMatrix *matrix, SparseMatrix *turned) {
    if (make_room(turned, matrix->columns, matrix->rows, matrix->entries) != STATUS_OK) {
        return STATUS_NO_MEMORY;
    }
    for (int i = 0; i < matrix->entries; i++) {
        turned->starts[matrix->column_of[i] + 1]++;
    }
    add_up(turned);
    for (int r = 0; r < matrix->rows; r++) {            /* the rows come in order, so they stay in order */
        for (int i = matrix->starts[r]; i < matrix->starts[r + 1]; i++) {
            put(turned, matrix->column_of[i], r, matrix->values[i]);
        }
    }
    move_back(turned);
    return STATUS_OK;
}
```

From [sparse_matrix.c](src/sparse_matrix.c).

### The functions they use

```c
/** Making a sparse matrix, and asking it. */
#include "sparse_matrix.h"

#include <stdlib.h>

/** A matrix with room for its entries, where every row begins at 0. */
static Status make_room(SparseMatrix *matrix, int rows, int columns, int entries) {
    matrix->rows = rows;
    matrix->columns = columns;
    matrix->entries = entries;
    matrix->starts = calloc((size_t) rows + 1, sizeof *matrix->starts);
    matrix->column_of = malloc(((size_t) entries + 1) * sizeof *matrix->column_of);
    matrix->values = malloc(((size_t) entries + 1) * sizeof *matrix->values);
    if (matrix->starts == NULL || matrix->column_of == NULL || matrix->values == NULL) {
        destroy(matrix);
        return STATUS_NO_MEMORY;
    }
    return STATUS_OK;
}
```

```c
/** A matrix with room for its entries, where every row begins at 0. */
static Status make_room(SparseMatrix *matrix, int rows, int columns, int entries) {
    matrix->rows = rows;
    matrix->columns = columns;
    matrix->entries = entries;
    matrix->starts = calloc((size_t) rows + 1, sizeof *matrix->starts);
    matrix->column_of = malloc(((size_t) entries + 1) * sizeof *matrix->column_of);
    matrix->values = malloc(((size_t) entries + 1) * sizeof *matrix->values);
    if (matrix->starts == NULL || matrix->column_of == NULL || matrix->values == NULL) {
        destroy(matrix);
        return STATUS_NO_MEMORY;
    }
    return STATUS_OK;
}
```

```c
/** Puts an entry at the start of its row, and moves this start on by one. */
static void put(SparseMatrix *matrix, int row, int column, int value) {
    int place = matrix->starts[row]++;
    matrix->column_of[place] = column;
    matrix->values[place] = value;
}
```

```c
/** When all entries are in, each start has moved to the next row, so all go back by one. */
static void move_back(SparseMatrix *matrix) {
    for (int r = matrix->rows; r > 0; r--) {
        matrix->starts[r] = matrix->starts[r - 1];
    }
    matrix->starts[0] = 0;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a social network that stores who follows whom. |
| [sparse_matrix.c](src/sparse_matrix.c) | Making a sparse matrix, and asking it. |
| [sparse_matrix.h](src/sparse_matrix.h) | A large table of numbers in which nearly all are zero, so only the others are stored. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_sparse_matrix.c](tests/test_sparse_matrix.c) | The tests: every behaviour of the structure, and its edge cases |

---

Specialised. Before this: [Bit Set](../../specialised/01-bit-set) · Next: [Sparse Table](../../specialised/03-sparse-table-v1) · [All projects](../../index.md)

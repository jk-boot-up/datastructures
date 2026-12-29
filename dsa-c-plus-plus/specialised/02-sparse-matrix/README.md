# Sparse Matrix in C++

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
| `SparseMatrix` | Makes a matrix from its entries, in any order. O(r + c + e) for e entries. |
| `get` | The number at a place, by halves in its row. O(log k) for k entries in the row. |
| `times` | For each row: every number times the number of its column, added up. Zeros add nothing. O(r + e). |
| `turned` | The matrix with rows and columns changed over. O(r + c + e). |

The demo measures it, and prints:

```text
1,000 times, does this one follow that one: best 0, average 4.2, worst 6 looks
get: best O(1), average and worst O(log k) for k entries in the row, and in a full table it is always O(1)
all entries of a row: O(k); times: always O(r + e) for r rows and e entries, not O(r c)
to make a matrix, and turned: always O(r + c + e)
space: O(r + e), and nothing for the zeros
```

## The operations in code

### `SparseMatrix`

```cpp
/** Makes a matrix from its entries, in any order. O(r + c + e) for e entries. */
SparseMatrix::SparseMatrix(int rows, int columns, const std::vector<Entry> &entries) {
    SparseMatrix by_column = with_room(columns, rows, entries.size());
    for (const Entry &e : entries) {
        if (e.row < 0 || e.row >= rows || e.column < 0 || e.column >= columns) {
            throw std::out_of_range("no such place in the matrix");
        }
        by_column.starts[at(e.column) + 1]++;
    }
    by_column.find_starts();
    std::vector<int> next = by_column.starts;
    for (const Entry &e : entries) {                    /* first one column after another, as if the matrix was turned */
        size_t place = at(next[at(e.column)]++);
        by_column.column_of[place] = e.row;
        by_column.values[place] = e.value;
    }
    *this = by_column.turned();
    for (int r = 0; r < rows; r++) {
        for (int i = start(r) + 1; i < start(r + 1); i++) {
            if (column(i) == column(i - 1)) {
                throw std::invalid_argument("two entries for the same place");
            }
        }
    }
}
```

From [sparse_matrix.cpp](src/sparse_matrix.cpp).

### `get`

```cpp
/** The number at a place, by halves in its row. O(log k) for k entries in the row. */
int SparseMatrix::get(int row, int column) const {
    if (row < 0 || row >= row_count || column < 0 || column >= column_count) {
        throw std::out_of_range("no such place in the matrix");
    }
    int low = start(row), high = start(row + 1) - 1;
    while (low <= high) {
        int middle = (low + high) / 2;
        if (this->column(middle) == column) {
            return value(middle);
        }
        if (this->column(middle) < column) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return 0;
}
```

From [sparse_matrix.cpp](src/sparse_matrix.cpp).

### `times`

```cpp
/** For each row: every number times the number of its column, added up. Zeros add nothing. O(r + e). */
std::vector<long> SparseMatrix::times(const std::vector<int> &numbers) const {
    if (numbers.size() != at(column_count)) {
        throw std::invalid_argument("one number for each column, please");
    }
    std::vector<long> sums(at(row_count));
    for (int r = 0; r < row_count; r++) {
        for (int i = start(r); i < start(r + 1); i++) {
            sums[at(r)] += static_cast<long>(value(i)) * numbers[at(column(i))];
        }
    }
    return sums;
}
```

From [sparse_matrix.cpp](src/sparse_matrix.cpp).

### `turned`

```cpp
/** The matrix with rows and columns changed over. O(r + c + e). */
SparseMatrix SparseMatrix::turned() const {
    SparseMatrix turned = with_room(column_count, row_count, values.size());
    for (int column : column_of) {
        turned.starts[at(column) + 1]++;
    }
    turned.find_starts();
    std::vector<int> next = turned.starts;
    for (int r = 0; r < row_count; r++) {
        for (int i = start(r); i < start(r + 1); i++) {
            size_t place = at(next[at(column(i))]++);           /* the rows come in order, so they stay in order */
            turned.column_of[place] = r;
            turned.values[place] = value(i);
        }
    }
    return turned;
}
```

From [sparse_matrix.cpp](src/sparse_matrix.cpp).

### The functions they use

```cpp
/** A matrix with room for its entries. */
SparseMatrix SparseMatrix::with_room(int rows, int columns, size_t entries) {
    SparseMatrix matrix;
    matrix.row_count = rows;
    matrix.column_count = columns;
    matrix.starts.resize(at(rows) + 1);
    matrix.column_of.resize(entries);
    matrix.values.resize(entries);
    return matrix;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a social network that stores who follows whom. |
| [sparse_matrix.cpp](src/sparse_matrix.cpp) | Making a sparse matrix, and asking it. |
| [sparse_matrix.hpp](src/sparse_matrix.hpp) | A large table of numbers in which nearly all are zero, so only the others are stored. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_sparse_matrix.cpp](tests/test_sparse_matrix.cpp) | The tests: every behaviour of the structure, and its edge cases |

---

Specialised. Before this: [Bit Set](../../specialised/01-bit-set) · Next: [Sparse Table](../../specialised/03-sparse-table-v1) · [All projects](../../index.md)

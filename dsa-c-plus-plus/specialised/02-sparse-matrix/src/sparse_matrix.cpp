/** Making a sparse matrix, and asking it. */
#include "sparse_matrix.hpp"

#include <stdexcept>

static size_t at(int number) {
    return static_cast<size_t>(number);
}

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

/** From how many there are in each row, to where each row begins. */
void SparseMatrix::find_starts() {
    for (size_t r = 1; r < starts.size(); r++) {
        starts[r] += starts[r - 1];
    }
}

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

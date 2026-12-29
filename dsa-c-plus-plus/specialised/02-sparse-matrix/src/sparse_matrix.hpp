/**
 * A large table of numbers in which nearly all are zero, so only the others are stored.
 *
 * The entries stand one row after another, and in each row in the order of the columns. A small list tells where each
 * row begins. The matrix is made once, from all its entries, and does not change after that.
 */
#ifndef SPARSE_MATRIX_HPP
#define SPARSE_MATRIX_HPP

#include <vector>

/** One number of the matrix that is not zero, and where it is. */
struct Entry {
    int row;
    int column;
    int value;
};

class SparseMatrix {
public:
    SparseMatrix(int rows, int columns, const std::vector<Entry> &entries);

    int rows() const {
        return row_count;
    }

    int columns() const {
        return column_count;
    }

    int entries() const {
        return static_cast<int>(values.size());
    }

    /** Where the entries of a row begin, and for the number of rows, where all entries end. */
    int start(int row) const {
        return starts[static_cast<size_t>(row)];
    }

    int column(int entry) const {
        return column_of[static_cast<size_t>(entry)];
    }

    int value(int entry) const {
        return values[static_cast<size_t>(entry)];
    }

    int get(int row, int column) const;
    std::vector<long> times(const std::vector<int> &numbers) const;
    SparseMatrix turned() const;

private:
    SparseMatrix() = default;
    static SparseMatrix with_room(int rows, int columns, size_t entries);
    void find_starts();

    int row_count = 0;
    int column_count = 0;
    std::vector<int> starts;                /* row r is from starts[r] up to, but not including, starts[r + 1] */
    std::vector<int> column_of;
    std::vector<int> values;
};

#endif

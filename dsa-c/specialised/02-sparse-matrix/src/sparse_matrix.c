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

void destroy(SparseMatrix *matrix) {
    free(matrix->starts);
    free(matrix->column_of);
    free(matrix->values);
    matrix->starts = matrix->column_of = matrix->values = NULL;
    matrix->rows = matrix->columns = matrix->entries = 0;
}

/** From how many there are in each row, to where each row begins. */
static void add_up(SparseMatrix *matrix) {
    for (int r = 1; r <= matrix->rows; r++) {
        matrix->starts[r] += matrix->starts[r - 1];
    }
}

/** Puts an entry at the start of its row, and moves this start on by one. */
static void put(SparseMatrix *matrix, int row, int column, int value) {
    int place = matrix->starts[row]++;
    matrix->column_of[place] = column;
    matrix->values[place] = value;
}

/** When all entries are in, each start has moved to the next row, so all go back by one. */
static void move_back(SparseMatrix *matrix) {
    for (int r = matrix->rows; r > 0; r--) {
        matrix->starts[r] = matrix->starts[r - 1];
    }
    matrix->starts[0] = 0;
}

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

/** For each row: every number times the number of its column, added up. Zeros add nothing. O(r + e). */
void times(const SparseMatrix *matrix, const int *numbers, long *sums) {
    for (int r = 0; r < matrix->rows; r++) {
        sums[r] = 0;
        for (int i = matrix->starts[r]; i < matrix->starts[r + 1]; i++) {
            sums[r] += (long) matrix->values[i] * numbers[matrix->column_of[i]];
        }
    }
}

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

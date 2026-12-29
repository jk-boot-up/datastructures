/**
 * A large table of numbers in which nearly all are zero, so only the others are stored.
 *
 * The entries stand one row after another, and in each row in the order of the columns. A small list tells where each
 * row begins. The matrix is made once, from all its entries, and does not change after that.
 */
#ifndef SPARSE_MATRIX_H
#define SPARSE_MATRIX_H

typedef enum {
    STATUS_OK,
    STATUS_NO_SUCH_PLACE,
    STATUS_TWICE,
    STATUS_NO_MEMORY
} Status;

/** One number of the matrix that is not zero, and where it is. */
struct entry {
    int row;
    int column;
    int value;
};

typedef struct {
    int rows;
    int columns;
    int entries;
    int *starts;                    /* row r is from starts[r] up to, but not including, starts[r + 1] */
    int *column_of;
    int *values;
} SparseMatrix;

Status create(SparseMatrix *matrix, int rows, int columns, const struct entry *entries, int count);
void   destroy(SparseMatrix *matrix);
int    get(const SparseMatrix *matrix, int row, int column);            /* 0 outside, too */
void   times(const SparseMatrix *matrix, const int *numbers, long *sums);       /* one number for each column, one sum for each row */
Status turn(const SparseMatrix *matrix, SparseMatrix *turned);          /* rows and columns changed over */

#endif

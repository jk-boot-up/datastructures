/**
 * The coldest day in any range of days, always after two looks.
 *
 * The answers for all ranges of 1, 2, 4, 8, ... days are worked out before, each from two answers for half as many
 * days. Any other range is covered by two of these ranges. They may overlap, for a day that is looked at twice is still
 * the coldest one. The temperatures must not change after that.
 */
#ifndef SPARSE_TABLE_H
#define SPARSE_TABLE_H

typedef enum {
    STATUS_OK,
    STATUS_NO_MEMORY
} Status;

typedef struct {
    const int *temperatures;        /* the caller keeps them, and must not change them */
    int days;
    int rows;
    int *coldest;                   /* one row of days after another: row k is for ranges of 2 to the power of k days */
} SparseTable;

Status create(SparseTable *table, const int *temperatures, int days);
void   destroy(SparseTable *table);
int    ranges(const SparseTable *table, int row);               /* how many ranges a row has an answer for */
int    answer(const SparseTable *table, int row, int from);     /* the coldest day of the range from a day on */
int    coldest_day(const SparseTable *table, int from, int to); /* both included, or -1 when there are no such days */

#endif

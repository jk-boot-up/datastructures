/**
 * A Fenwick tree, also called a binary indexed tree: running totals that are quick to correct.
 *
 * Entry i holds the sum of the last few days up to day i. How many days is the largest power of two that divides
 * i: one day for every odd i, two for 2, 6 and 10, four for 4 and 12, eight for 8. A total is made of a few
 * entries that lie end to end, and a day is covered by only a few entries.
 *
 * It needs one number for each day, half of what a segment tree needs or less. But it can only answer questions
 * where a part can be taken away again, as with sums. Days are counted from 1.
 */
#ifndef FENWICK_TREE_H
#define FENWICK_TREE_H

typedef enum {
    STATUS_OK,
    STATUS_OUT_OF_BOUNDS,
    STATUS_NO_MEMORY,
    STATUS_BAD_SIZE                 /* the number of days must not be negative */
} Status;

typedef struct {
    long long *entries;             /* entry 0 is not used */
    int size;                       /* the number of days */
} FenwickTree;

/** A tree for some days, with nothing in any of them. */
Status create(FenwickTree *tree, int days);
void   destroy(FenwickTree *tree);

/** The largest power of two that divides i: the number of days that entry i covers. */
int covers(int i);

/** Adds to one day, which may be less than nothing. O(log n). */
Status add(FenwickTree *tree, int day, long long amount);

/** The total of all days up to this one; 0 for day 0. O(log n). */
Status total(const FenwickTree *tree, int day, long long *out);

/** The sum from one day to another, both included. O(log n). */
Status sum(const FenwickTree *tree, int from, int to, long long *out);

/**
 * The first day on which the total is at least the goal, or size + 1 if it never is. O(log n).
 * No day may hold less than nothing.
 */
int day_of_reaching(const FenwickTree *tree, long long goal);

#endif

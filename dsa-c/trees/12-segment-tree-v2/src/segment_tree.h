/**
 * A segment tree: the sum of every pair of neighbours, of every pair of those pairs, and so on up to one sum
 * for everything.
 *
 * Any stretch of values is made of a few of these ready sums, so a question about it never reads all the
 * values. A new value changes only the sums above it, one in each row. The same tree also keeps the largest
 * value of each stretch, which running totals cannot do.
 *
 * The nodes are in an array: the top is node 1, and below node i are nodes 2i and 2i + 1.
 *
 * Written recursively: a node asks the two halves below it. Every call goes one row down, so the calls are only
 * as deep as the tree has rows, and cannot overflow the call stack.
 */
#ifndef SEGMENT_TREE_H
#define SEGMENT_TREE_H

typedef enum {
    STATUS_OK,
    STATUS_OUT_OF_BOUNDS,
    STATUS_NO_MEMORY,
    STATUS_NO_VALUES                /* a segment tree needs at least one value */
} Status;

struct node {
    long long sum;
    int largest;
};

typedef struct {
    struct node *nodes;
    int size;                       /* the number of values */
    int leaves;                     /* the places in the lowest row: a power of two, at least size */
} SegmentTree;

/** Builds the tree from the values, which it copies. O(n). */
Status create(SegmentTree *tree, const int *values, int size);
void   destroy(SegmentTree *tree);

/** Puts a new value in place i, and corrects one sum in each row above. O(log n). */
Status set(SegmentTree *tree, int i, int value);

/** The sum of the values from one place to another, both included. O(log n). */
Status sum(const SegmentTree *tree, int from, int to, long long *out);

/** The largest of the values from one place to another, both included. O(log n). */
Status largest(const SegmentTree *tree, int from, int to, int *out);

#endif

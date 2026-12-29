/**
 * A small table of counters that tells about how often each element has come, without storing the elements.
 *
 * Each row has one counter for every element, but many elements share it. So a counter may be too large, because of
 * the others, but it is never too small. The smallest of an element's counters is the best guess.
 *
 * The table works for any type of element: it only needs a function that makes a hash of one.
 */
#ifndef COUNT_MIN_SKETCH_H
#define COUNT_MIN_SKETCH_H

typedef enum {
    STATUS_OK,
    STATUS_BAD_SIZE,
    STATUS_NO_MEMORY
} Status;

typedef unsigned (*HashFn)(const void *element);

typedef struct {
    long *counters;                 /* one row after another */
    int rows;
    int columns;
    HashFn hash;
} CountMinSketch;

/* Start at 0, then for each letter multiply by 31 and add the letter's code. */
unsigned hash_string(const void *element);

Status create(CountMinSketch *table, int rows, int columns, HashFn hash);
void   destroy(CountMinSketch *table);
long   counter(const CountMinSketch *table, int row, int column);
int    column_of(const CountMinSketch *table, const void *element, int row);
long   add(CountMinSketch *table, const void *element);              /* returns the new count */
long   count(const CountMinSketch *table, const void *element);      /* right or too large, never too small */
Status merge(CountMinSketch *table, const CountMinSketch *other);

#endif

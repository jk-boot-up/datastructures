/**
 * A small table of counters that tells about how often each element has come, without storing the elements.
 *
 * Each row has one counter for every element, but many elements share it. So a counter may be too large, because of
 * the others, but it is never too small. The smallest of an element's counters is the best guess.
 */
#ifndef COUNT_MIN_SKETCH_H
#define COUNT_MIN_SKETCH_H

typedef enum {
    STATUS_OK,
    STATUS_BAD_SIZE,
    STATUS_NO_MEMORY
} Status;

typedef struct {
    long *counters;                 /* one row after another */
    int rows;
    int columns;
} CountMinSketch;

/* Start at 0, then for each letter multiply by 31 and add the letter's code. */
unsigned hash_string(const char *element);

Status create(CountMinSketch *table, int rows, int columns);
void   destroy(CountMinSketch *table);
long   counter(const CountMinSketch *table, int row, int column);
int    column_of(const CountMinSketch *table, const char *element, int row);
long   add(CountMinSketch *table, const char *element);              /* returns the new count */
long   count(const CountMinSketch *table, const char *element);      /* right or too large, never too small */
Status merge(CountMinSketch *table, const CountMinSketch *other);

#endif

/** Counting in a small table. */
#include "count_min_sketch.h"

#include <stdint.h>
#include <stdlib.h>

unsigned hash_string(const void *element) {
    unsigned hash = 0;
    for (const char *letter = element; *letter != '\0'; letter++) {
        hash = 31 * hash + (unsigned char) *letter;
    }
    return hash;
}

Status create(CountMinSketch *table, int rows, int columns, HashFn hash) {
    table->counters = NULL;
    if (rows < 1 || columns < 1) {
        return STATUS_BAD_SIZE;
    }
    table->rows = rows;
    table->columns = columns;
    table->hash = hash;
    table->counters = calloc((size_t) rows * (size_t) columns, sizeof *table->counters);
    return table->counters == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}

void destroy(CountMinSketch *table) {
    free(table->counters);
    table->counters = NULL;
}

long counter(const CountMinSketch *table, int row, int column) {
    return table->counters[row * table->columns + column];
}

/** The column of an element in a row. The hash is mixed well, and in another way for each row, so it looks like chance. */
int column_of(const CountMinSketch *table, const void *element, int row) {
    uint32_t h = table->hash(element) + (uint32_t) row * 0x9e3779b9u;
    h = (h ^ h >> 16) * 0x7feb352du;
    h = (h ^ h >> 15) * 0x846ca68bu;
    return (int) ((h ^ h >> 16) % (uint32_t) table->columns);
}

/** Counts an element once more. O(d) for d rows. */
long add(CountMinSketch *table, const void *element) {
    for (int row = 0; row < table->rows; row++) {
        table->counters[row * table->columns + column_of(table, element, row)]++;
    }
    return count(table, element);
}

/** The smallest of the counters of an element. O(d) for d rows. */
long count(const CountMinSketch *table, const void *element) {
    long least = counter(table, 0, column_of(table, element, 0));
    for (int row = 1; row < table->rows; row++) {
        long next = counter(table, row, column_of(table, element, row));
        least = next < least ? next : least;
    }
    return least;
}

/** Adds the counters of another table of the same size, as if this one had seen its elements too. O(w d). */
Status merge(CountMinSketch *table, const CountMinSketch *other) {
    if (other->rows != table->rows || other->columns != table->columns) {
        return STATUS_BAD_SIZE;
    }
    for (int i = 0; i < table->rows * table->columns; i++) {
        table->counters[i] += other->counters[i];
    }
    return STATUS_OK;
}

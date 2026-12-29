/** Filling the table, and asking it. */
#include "sparse_table.h"

#include <stdlib.h>

/** How often a number can be halved until 1 is left: 0 for 1, 1 for 2 and 3, 2 for 4 to 7, and so on. */
static int power(int number) {
    int power = 0;
    for (; number > 1; number /= 2) {
        power++;
    }
    return power;
}

int ranges(const SparseTable *table, int row) {
    return table->days - (1 << row) + 1;
}

int answer(const SparseTable *table, int row, int from) {
    return table->coldest[row * table->days + from];
}

/** The first one, if both are as cold. */
static int colder(const SparseTable *table, int day, int later) {
    return table->temperatures[later] < table->temperatures[day] ? later : day;
}

/** Works out all rows. O(n log n) for n days. */
Status create(SparseTable *table, const int *temperatures, int days) {
    table->temperatures = temperatures;
    table->days = days;
    table->rows = days == 0 ? 0 : power(days) + 1;
    table->coldest = malloc(((size_t) table->rows * (size_t) days + 1) * sizeof *table->coldest);
    if (table->coldest == NULL) {
        return STATUS_NO_MEMORY;
    }
    for (int day = 0; day < days; day++) {
        table->coldest[day] = day;                      /* one day alone is the coldest of itself */
    }
    for (int k = 1; k < table->rows; k++) {
        int half = 1 << (k - 1), *row = table->coldest + k * days;
        for (int day = 0; day < ranges(table, k); day++) {
            row[day] = colder(table, answer(table, k - 1, day), answer(table, k - 1, day + half));
        }
    }
    return STATUS_OK;
}

void destroy(SparseTable *table) {
    free(table->coldest);
    table->coldest = NULL;
    table->days = table->rows = 0;
}

/** The first one if there are several. Always O(1). */
int coldest_day(const SparseTable *table, int from, int to) {
    if (from < 0 || to < from || to >= table->days) {
        return -1;
    }
    int row = power(to - from + 1);
    return colder(table, answer(table, row, from), answer(table, row, to - (1 << row) + 1));    /* from the first day on, and up to the last */
}

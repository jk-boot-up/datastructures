/** The Fenwick tree's operations. */
#include "fenwick_tree.h"

#include <stdlib.h>

Status create(FenwickTree *tree, int days) {
    *tree = (FenwickTree) {0};
    if (days < 0) {
        return STATUS_BAD_SIZE;
    }
    tree->entries = calloc((size_t) days + 1, sizeof *tree->entries);
    if (tree->entries == NULL) {
        return STATUS_NO_MEMORY;
    }
    tree->size = days;
    return STATUS_OK;
}

void destroy(FenwickTree *tree) {
    free(tree->entries);
    *tree = (FenwickTree) {0};
}

int covers(int i) {
    return i & -i;
}

Status add(FenwickTree *tree, int day, long long amount) {
    if (day < 1 || day > tree->size) {
        return STATUS_OUT_OF_BOUNDS;
    }
    for (int i = day; i <= tree->size; i += covers(i)) {    /* on to the next entry that covers the day */
        tree->entries[i] += amount;
    }
    return STATUS_OK;
}

Status total(const FenwickTree *tree, int day, long long *out) {
    if (day < 0 || day > tree->size) {
        return STATUS_OUT_OF_BOUNDS;
    }
    *out = 0;
    for (int i = day; i > 0; i -= covers(i)) {              /* back to the day before this entry begins */
        *out += tree->entries[i];
    }
    return STATUS_OK;
}

Status sum(const FenwickTree *tree, int from, int to, long long *out) {
    if (from < 1 || to < from || to > tree->size) {
        return STATUS_OUT_OF_BOUNDS;
    }
    long long before = 0;
    total(tree, from - 1, &before);
    total(tree, to, out);
    *out -= before;
    return STATUS_OK;
}

int day_of_reaching(const FenwickTree *tree, long long goal) {
    if (goal <= 0) {
        return 1;
    }
    int width = 1;
    while (width <= tree->size / 2) {
        width *= 2;
    }
    int day = 0;                                /* the goal is not yet reached on this day */
    for (; width > 0; width /= 2) {
        if (day + width <= tree->size && tree->entries[day + width] < goal) {
            day += width;
            goal -= tree->entries[day];
        }
    }
    return day + 1;
}

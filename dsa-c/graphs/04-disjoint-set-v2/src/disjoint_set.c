/** The operations on the groups, with a recursive search. */
#include "disjoint_set.h"

#include <stdlib.h>

Status create(DisjointSet *set, int capacity) {
    set->capacity = capacity;
    set->size = set->groups = 0;
    set->elements = malloc((size_t) capacity * sizeof *set->elements);
    set->above = malloc((size_t) capacity * sizeof *set->above);
    set->members = malloc((size_t) capacity * sizeof *set->members);
    if (set->elements == NULL || set->above == NULL || set->members == NULL) {
        destroy(set);
        return STATUS_NO_MEMORY;
    }
    return STATUS_OK;
}

void destroy(DisjointSet *set) {
    free(set->elements);
    free(set->above);
    free(set->members);
    set->elements = NULL;
    set->above = set->members = NULL;
    set->capacity = set->size = set->groups = 0;
}

/** Adds an element, which is a group of its own; its number is the size before. O(1). */
Status add(DisjointSet *set, const char *element) {
    if (set->size == set->capacity) {
        return STATUS_OVERFLOW;
    }
    set->elements[set->size] = element;
    set->above[set->size] = set->size;
    set->members[set->size] = 1;
    set->size++;
    set->groups++;
    return STATUS_OK;
}

/** The top of an element's group. Average almost O(1) over many searches, worst O(log n) for a single one. */
int find_top(DisjointSet *set, int number) {
    if (number < 0 || number >= set->size) {
        return NO_SUCH_ELEMENT;
    }
    int *above = set->above;
    if (above[number] != number) {              /* base case: the top points at itself */
        above[number] = find_top(set, above[number]);
    }
    return above[number];
}

int connected(DisjointSet *set, int a, int b) {
    int top = find_top(set, a);
    return top != NO_SUCH_ELEMENT && top == find_top(set, b);
}

int members_of(DisjointSet *set, int number) {
    int top = find_top(set, number);
    return top == NO_SUCH_ELEMENT ? 0 : set->members[top];
}

/** Makes one group of two. Costs two searches, and O(1) after that. */
Status join(DisjointSet *set, int a, int b) {
    int top = find_top(set, a), other = find_top(set, b);
    if (top == NO_SUCH_ELEMENT || other == NO_SUCH_ELEMENT) {
        return STATUS_NOT_FOUND;
    }
    if (top == other) {
        return STATUS_ALREADY_JOINED;
    }
    if (set->members[top] < set->members[other]) {
        int smaller = top;
        top = other;
        other = smaller;
    }
    set->above[other] = top;
    set->members[top] += set->members[other];
    set->groups--;
    return STATUS_OK;
}

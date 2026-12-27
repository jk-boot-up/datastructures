/** The hash set's operations, with every chain walked recursively. */
#include "hash_set.h"

#include <stdlib.h>
#include <string.h>

/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
unsigned hash_string(const void *element) {
    unsigned h = 0;
    for (const char *c = element; *c != '\0'; c++) {
        h = 31 * h + (unsigned char) *c;
    }
    return h;
}

int equal_strings(const void *a, const void *b) {
    return strcmp(a, b) == 0;
}

Status create(HashSet *set, HashFn hash, EqualFn equal) {
    set->capacity = 8;
    set->size = 0;
    set->buckets = calloc(8, sizeof *set->buckets);     /* calloc: every chain starts as NULL */
    set->hash = hash;
    set->equal = equal;
    return set->buckets == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}

void destroy(HashSet *set) {
    for (int b = 0; b < set->capacity; b++) {
        while (set->buckets[b] != NULL) {
            struct node *next = set->buckets[b]->next;
            free(set->buckets[b]);
            set->buckets[b] = next;
        }
    }
    free(set->buckets);
    set->buckets = NULL;
    set->capacity = set->size = 0;
}

int bucket_of(const HashSet *set, const void *element) {
    return (int) (set->hash(element) % (unsigned) set->capacity);
}

static int same(const HashSet *set, const void *a, const void *b) {
    return set->equal(a, b);
}

/** The address of the pointer to the element's node, or of the NULL at the end of its chain. */
static struct node **find(const HashSet *set, struct node **link, const void *element) {
    if (*link == NULL || same(set, (*link)->element, element)) {        /* base cases: the end, or found */
        return link;
    }
    return find(set, &(*link)->next, element);
}

/** Is the element in the set? Best and average O(1), worst O(n). */
int contains(const HashSet *set, const void *element) {
    return *find(set, &set->buckets[bucket_of(set, element)], element) != NULL;
}

/** Doubles the buckets and puts every node in the bucket it now belongs in. O(n). */
static Status grow(HashSet *set) {
    struct node **old = set->buckets;
    int old_capacity = set->capacity;
    struct node **bigger = calloc(2 * (size_t) old_capacity, sizeof *bigger);
    if (bigger == NULL) {
        return STATUS_NO_MEMORY;
    }
    set->buckets = bigger;
    set->capacity = 2 * old_capacity;
    for (int b = 0; b < old_capacity; b++) {
        for (struct node *node = old[b]; node != NULL;) {
            struct node *next = node->next;
            int to = bucket_of(set, node->element);
            node->next = bigger[to];
            bigger[to] = node;
            node = next;
        }
    }
    free(old);
    return STATUS_OK;
}

/** Puts the element in, if it is not in already. Average O(1), worst O(n). */
Status add(HashSet *set, const void *element) {
    if (contains(set, element)) {
        return STATUS_ALREADY_IN;
    }
    if (4 * (set->size + 1) > 3 * set->capacity && grow(set) != STATUS_OK) {
        return STATUS_NO_MEMORY;
    }
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    int b = bucket_of(set, element);
    node->element = element;
    node->next = set->buckets[b];
    set->buckets[b] = node;
    set->size++;
    return STATUS_OK;
}

/** Takes the element out: whatever pointed at its node now points past it. Average O(1), worst O(n). */
Status take_out(HashSet *set, const void *element) {
    struct node **link = find(set, &set->buckets[bucket_of(set, element)], element);
    struct node *gone = *link;
    if (gone == NULL) {
        return STATUS_NOT_FOUND;
    }
    *link = gone->next;
    free(gone);
    set->size--;
    return STATUS_OK;
}

/** Adds the elements of a chain, or only those that are also in filter when there is one. */
static Status add_chain(HashSet *set, const struct node *node, const HashSet *filter) {
    if (node == NULL) {
        return STATUS_OK;
    }
    if ((filter == NULL || contains(filter, node->element)) && add(set, node->element) == STATUS_NO_MEMORY) {
        return STATUS_NO_MEMORY;
    }
    return add_chain(set, node->next, filter);
}

/** Union: adds everything that is in the other set. O(m) on average. */
Status add_all(HashSet *set, const HashSet *other) {
    for (int b = 0; b < other->capacity; b++) {
        if (add_chain(set, other->buckets[b], NULL) != STATUS_OK) {
            return STATUS_NO_MEMORY;
        }
    }
    return STATUS_OK;
}

/** Intersection: adds everything that is in both a and b. O(n) on average: one look in b for each of a. */
Status add_common(HashSet *set, const HashSet *a, const HashSet *b) {
    for (int bucket = 0; bucket < a->capacity; bucket++) {
        if (add_chain(set, a->buckets[bucket], b) != STATUS_OK) {
            return STATUS_NO_MEMORY;
        }
    }
    return STATUS_OK;
}

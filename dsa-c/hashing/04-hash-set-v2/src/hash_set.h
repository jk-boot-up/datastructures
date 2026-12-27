/**
 * A hash set: a hash table that keeps only keys, so it answers one question, "is it in?", in O(1) on average.
 *
 * An element's hash gives its bucket, and elements in the same bucket are chained. Adding looks along the
 * chain first, which is why an element is never in the set twice. The buckets are doubled when there are
 * more than 3 elements for every 4 of them, so the chains stay short.
 *
 * Chains are walked recursively: look at one node, then call the same function for the rest.
 *
 * The set stores the addresses of the elements, which the caller keeps.
 */
#ifndef HASH_SET_H
#define HASH_SET_H

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_IN,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY
} Status;

struct node {
    const char *element;
    struct node *next;
};

typedef struct {
    struct node **buckets;
    int capacity;               /* the number of buckets */
    int size;
} HashSet;

unsigned hash_string(const char *element);
Status create(HashSet *set);
void   destroy(HashSet *set);
int    bucket_of(const HashSet *set, const char *element);
int    contains(const HashSet *set, const char *element);
Status add(HashSet *set, const char *element);
Status take_out(HashSet *set, const char *element);
Status add_all(HashSet *set, const HashSet *other);                         /* union */
Status add_common(HashSet *set, const HashSet *a, const HashSet *b);        /* intersection */

#endif

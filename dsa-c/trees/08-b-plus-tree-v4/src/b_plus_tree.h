/**
 * A B+ tree: a B-tree that keeps all its entries in the lowest row, where every page points to the next.
 *
 * The pages above hold only signposts: keys that say which page to open. To read everything between two keys,
 * go down once to the first, and then simply read on from page to page. A B-tree would have to climb up and
 * down between its rows for that.
 *
 * A full page is split in two. When it is one of the lowest, a copy of the first key of its right half goes up
 * as a signpost, and the entry itself stays below.
 *
 * Going down is written recursively, with one call for each row. Reading along the lowest row is a loop even
 * here, because a call for every page would need a call stack as long as the range.
 *
 * The tree stores the addresses of the keys and values, which the caller keeps, and orders the keys with the
 * caller's comparison function. A signpost may still use the address of a key that was deleted.
 */
#ifndef B_PLUS_TREE_H
#define B_PLUS_TREE_H

typedef enum {
    STATUS_OK,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY,
    STATUS_BAD_SIZE                 /* most must be an odd number, 3 or more */
} Status;

/** Below 0, 0 or above 0 when key a comes before, equals or comes after key b. */
typedef int (*CompareFn)(const void *a, const void *b);

/** A page: entries in order in the lowest row, or signposts to other pages in the rows above. */
struct node {
    int count;
    const void **keys;
    const void **values;                     /* in the lowest row: values[i] belongs to keys[i]; elsewhere NULL */
    struct node **below;            /* elsewhere: below[i] has the keys smaller than keys[i]; in the lowest row NULL */
    struct node *next;              /* the next page of the lowest row */
};

typedef struct {
    struct node *root;
    int size;
    int most;
    CompareFn compare;
} BPlusTree;

/** Called with each entry of a range, in order. context is whatever the caller passed in. */
typedef void (*VisitFn)(const void *key, const void *value, void *context);

Status create(BPlusTree *tree, int most, CompareFn compare);
void   destroy(BPlusTree *tree);
int    height(const BPlusTree *tree);
Status get(const BPlusTree *tree, const void *key, const void **value);
Status put(BPlusTree *tree, const void *key, const void *value);
Status delete_key(BPlusTree *tree, const void *key);
int    range(const BPlusTree *tree, const void *from, const void *to, VisitFn visit, void *context);

#endif

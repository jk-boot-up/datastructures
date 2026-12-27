/**
 * A skip list: a sorted linked list with extra levels of forward pointers that skip over many nodes.
 *
 * Every node is on level 0, the ordinary sorted list. About half are also on level 1, a quarter on
 * level 2, and so on: a coin decides. A search starts on the highest level, moves forward while the
 * next key is smaller, then drops one level, and repeats: about log2(n) steps on average, and n in the
 * worst case, when the coin is unlucky.
 *
 * The search is written recursively, and each call makes one move: forward to the next node, or down
 * one level.
 *
 * Keys and values are held through void *: the list stores addresses the caller keeps, and orders the
 * keys with the caller's comparison function.
 */
#ifndef SKIP_LIST_H
#define SKIP_LIST_H

#include "coin.h"

enum { MAX_LEVEL = 12 };

typedef enum {
    STATUS_OK,
    STATUS_DUPLICATE,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY
} Status;

/** Below 0, 0 or above 0 when key a comes before, equals or comes after key b. */
typedef int (*CompareFn)(const void *a, const void *b);

struct node {
    const void *key;
    const void *value;
    int levels;
    struct node *forward[];     /* one pointer for each level the node is on */
};

typedef struct {
    struct node *head;          /* a node before the first, on every level */
    int level;                  /* the number of levels in use */
    int size;
    Coin coin;
    CompareFn compare;
} SkipList;

Status create(SkipList *list, Coin coin, CompareFn compare);
void   destroy(SkipList *list);
Status find(const SkipList *list, const void *key, const void **value);
int    toss_for_levels(SkipList *list);
Status insert(SkipList *list, const void *key, const void *value, int levels);
Status delete_key(SkipList *list, const void *key);

#endif

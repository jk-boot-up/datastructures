/**
 * Elements in groups that never overlap, for two questions: are these two in the same group, and make one group of
 * these two.
 *
 * Each element points at one above it, and the one at the top stands for the whole group. Two rules keep the way to
 * the top short. When two groups are joined, the top of the smaller one goes below the top of the larger one. And
 * after each search, all elements on the way point straight at the top. The set stores the addresses of the
 * elements, which may be anything, and which the caller keeps.
 */
#ifndef DISJOINT_SET_H
#define DISJOINT_SET_H

enum { NO_SUCH_ELEMENT = -1 };

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_JOINED,
    STATUS_NOT_FOUND,
    STATUS_OVERFLOW,
    STATUS_NO_MEMORY
} Status;

typedef struct {
    int capacity;
    int size;
    int groups;
    const void **elements;
    int *above;                     /* the number of the element above, or its own number at the top */
    int *members;                   /* at the top: how many elements the group has */
} DisjointSet;

Status create(DisjointSet *set, int capacity);
void   destroy(DisjointSet *set);
Status add(DisjointSet *set, const void *element);
int    find_top(DisjointSet *set, int number);          /* or NO_SUCH_ELEMENT */
int    connected(DisjointSet *set, int a, int b);
int    members_of(DisjointSet *set, int number);        /* how many elements its group has */
Status join(DisjointSet *set, int a, int b);

#endif

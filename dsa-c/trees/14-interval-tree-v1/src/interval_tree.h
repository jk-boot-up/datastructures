/**
 * An interval tree: a search tree ordered by the start of each interval, where every node also knows the latest
 * end in its part of the tree.
 *
 * The latest end is what makes it quick. When everything in a part has ended before the time in question, that
 * whole part can be left out. An interval does not include its end, so one that ends at 10 and one that starts at
 * 10 do not clash.
 *
 * This tree does not balance itself, so intervals that arrive in order make a line. The turns of an AVL tree or a
 * red-black tree can be added; a turned node works out its latest end again.
 *
 * Written with loops. Each node knows the node above it, so a loop can also go back up.
 */
#ifndef INTERVAL_TREE_H
#define INTERVAL_TREE_H

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_IN,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY,
    STATUS_BAD_INTERVAL             /* an interval must start before it ends */
} Status;

struct node {
    int start;
    int end;
    int latest;                      /* the latest end of this interval and of all those below it */
    struct node *left;
    struct node *right;
    struct node *above;
};

typedef struct {
    struct node *root;
    int size;
} IntervalTree;

/** Called with each interval found, in order. context is whatever the caller passed in. */
typedef void (*VisitFn)(int start, int end, void *context);

void   create(IntervalTree *tree);
void   destroy(IntervalTree *tree);
Status insert(IntervalTree *tree, int start, int end);
Status delete_interval(IntervalTree *tree, int start, int end);

/** Some interval that clashes with this one, or NULL when the time is free. */
const struct node *any_clash(const IntervalTree *tree, int start, int end);

/** Shows a visitor all intervals that clash with this one. */
void   clashes(const IntervalTree *tree, int start, int end, VisitFn visit, void *context);

#endif

/**
 * A k-d tree: a search tree for places, which have more than one number each. The k is how many numbers; here it
 * is two, x and y.
 *
 * The rows take turns. The top node divides the map by x, the nodes below it by y, the next ones by x again. To
 * find the nearest stop, go to the side where you are standing, and look at the other side of a line only when
 * the line is closer than the best stop so far.
 *
 * Taking a stop out is awkward, because each node divides the map for all below it. Most programs build the tree
 * again instead, and so this one has no deletion.
 *
 * Written with loops. The sides left for later wait in an array, which needs one place for each row.
 *
 * The tree copies each stop, but not the letters of its name, which the caller keeps.
 */
#ifndef KD_TREE_H
#define KD_TREE_H

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_IN,              /* there is a stop in the same place */
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY
} Status;

/** A bus stop: its name, and its place on the map. */
struct stop {
    const char *name;
    int x;
    int y;
};

struct node {
    struct stop stop;
    int by_x;                       /* true when x decides the side, otherwise y does */
    struct node *left;              /* the stops with a smaller x, or a smaller y */
    struct node *right;
};

typedef struct {
    struct node *root;
    int size;
    int rows;                       /* the length of the longest way down */
} KdTree;

/** Called with each stop found. context is whatever the caller passed in. */
typedef void (*VisitFn)(const struct stop *stop, void *context);

void   create(KdTree *tree);
void   destroy(KdTree *tree);

/** Adds a stop. Average O(log n), worst O(n). */
Status insert(KdTree *tree, struct stop stop);

/**
 * Adds many stops, the middle one first, so that an empty tree gets as few rows as possible. O(n log n).
 * It puts the stops of the array in another order, and passes over a place that is taken.
 */
Status insert_balanced(KdTree *tree, struct stop *stops, int n);

/** The stop nearest to a place. Average O(log n), worst O(n). */
Status nearest(const KdTree *tree, int x, int y, const struct stop **out);

/** Shows a visitor the stops inside a rectangle, its edges included. O(sqrt(n) + k) for k stops in a low tree. */
Status inside(const KdTree *tree, int from_x, int to_x, int from_y, int to_y, VisitFn visit, void *context);

#endif

/**
 * A binary tree: every node has at most two nodes below it, a left one and a right one.
 *
 * The top node is the root, and a node with nothing below it is a leaf. A list has one way to be walked;
 * a tree has several. Pre-order visits a node before the two parts below it, in-order between them, and
 * post-order after them. Level order goes down the tree one row at a time.
 *
 * The walks are written with loops, so they must remember the way back themselves: the nodes they have
 * passed wait on a stack. It never holds more nodes than the tree is high.
 *
 * A tree is the address of its root node, or NULL. The nodes store the addresses of their elements, which
 * the caller keeps.
 */
#ifndef BINARY_TREE_H
#define BINARY_TREE_H

typedef enum {
    STATUS_OK,
    STATUS_NO_MEMORY
} Status;

struct node {
    const void *data;
    struct node *left;
    struct node *right;
};

/** Called with each element of a walk, in order. context is whatever the caller passed in. */
typedef void (*VisitFn)(const void *data, void *context);

/** True (not 0) when two elements are equal. */
typedef int (*EqualFn)(const void *a, const void *b);

struct node *new_node(const void *data, struct node *left, struct node *right);     /* NULL when there is no memory */
void   destroy(struct node *root);
Status pre_order(const struct node *root, VisitFn visit, void *context);
Status in_order(const struct node *root, VisitFn visit, void *context);
Status post_order(const struct node *root, VisitFn visit, void *context);
Status level_order(const struct node *root, VisitFn visit, void *context);
int    size(const struct node *root);
int    height(const struct node *root);             /* the number of rows: 0 for an empty tree */
const struct node *find(const struct node *root, const void *data, EqualFn equal);

#endif

/** The binary tree's walks, written with loops and a stack of waiting nodes. */
#include "binary_tree.h"

#include <stdlib.h>
#include <string.h>

struct node *new_node(const char *data, struct node *left, struct node *right) {
    struct node *node = malloc(sizeof *node);
    if (node != NULL) {
        node->data = data;
        node->left = left;
        node->right = right;
    }
    return node;
}

/**
 * Frees every node. A loop in every version, since a tree too deep for recursion must still be freed: while
 * there is a left node, it is turned up to the top, until the top has only a right one.
 */
void destroy(struct node *root) {
    while (root != NULL) {
        if (root->left != NULL) {
            struct node *left = root->left;
            root->left = left->right;
            left->right = root;
            root = left;
        } else {
            struct node *right = root->right;
            free(root);
            root = right;
        }
    }
}

/** A growing array of nodes: the stack of a walk, or one row of the tree. */
typedef struct {
    const struct node **nodes;
    int count;
    int capacity;
} Nodes;

/** Adds a node at the end. When there is no memory, or there was none before, capacity becomes -1. */
static void push(Nodes *list, const struct node *node) {
    if (list->count == list->capacity) {
        int capacity = list->capacity == 0 ? 16 : 2 * list->capacity;
        const struct node **bigger = realloc(list->nodes, (size_t) capacity * sizeof *bigger);
        if (bigger == NULL) {
            free(list->nodes);
            *list = (Nodes) {NULL, 0, -1};
            return;
        }
        list->nodes = bigger;
        list->capacity = capacity;
    }
    if (list->capacity > 0) {
        list->nodes[list->count++] = node;
    }
}

static const struct node *pop(Nodes *list) {
    return list->nodes[--list->count];
}

/** Ends a walk: frees the array, and says whether there was memory enough. */
static Status finish(Nodes *list) {
    Status status = list->capacity < 0 ? STATUS_NO_MEMORY : STATUS_OK;
    free(list->nodes);
    return status;
}

/** Pre-order: the node, then everything on its left, then everything on its right. O(n). */
Status pre_order(const struct node *root, VisitFn visit, void *context) {
    Nodes waiting = {0};
    if (root != NULL) {
        push(&waiting, root);
    }
    while (waiting.count > 0) {
        const struct node *node = pop(&waiting);
        visit(node->data, context);
        if (node->right != NULL) {
            push(&waiting, node->right);        /* pushed first, so that it comes out after the left */
        }
        if (node->left != NULL) {
            push(&waiting, node->left);
        }
    }
    return finish(&waiting);
}

/** In-order: everything on the left, then the node, then everything on its right. O(n). */
Status in_order(const struct node *root, VisitFn visit, void *context) {
    Nodes waiting = {0};
    const struct node *node = root;
    while (node != NULL || waiting.count > 0) {
        for (; node != NULL; node = node->left) {
            push(&waiting, node);               /* as far left as possible, remembering the way */
        }
        if (waiting.capacity < 0) {
            break;
        }
        node = pop(&waiting);
        visit(node->data, context);
        node = node->right;
    }
    return finish(&waiting);
}

/** Post-order: everything on the left, everything on the right, and the node last. O(n). */
Status post_order(const struct node *root, VisitFn visit, void *context) {
    Nodes waiting = {0};
    const struct node *node = root, *last_visited = NULL;
    while (node != NULL || waiting.count > 0) {
        for (; node != NULL; node = node->left) {
            push(&waiting, node);
        }
        if (waiting.capacity < 0) {
            break;
        }
        const struct node *above = waiting.nodes[waiting.count - 1];
        if (above->right != NULL && above->right != last_visited) {
            node = above->right;                /* its right side has not been done yet */
        } else {
            visit(above->data, context);
            last_visited = pop(&waiting);
        }
    }
    return finish(&waiting);
}

/** Replaces a row by the one below it: the left and right nodes of every node in it. */
static void go_down(Nodes *row) {
    Nodes next = {0};
    for (int i = 0; i < row->count && next.capacity >= 0; i++) {
        if (row->nodes[i]->left != NULL) {
            push(&next, row->nodes[i]->left);
        }
        if (row->nodes[i]->right != NULL) {
            push(&next, row->nodes[i]->right);
        }
    }
    free(row->nodes);
    *row = next;
}

/** Level order: row by row from the root down, each row from left to right. O(n). */
Status level_order(const struct node *root, VisitFn visit, void *context) {
    Nodes row = {0};
    if (root != NULL) {
        push(&row, root);
    }
    for (; row.count > 0; go_down(&row)) {
        for (int i = 0; i < row.count; i++) {
            visit(row.nodes[i]->data, context);
        }
    }
    return finish(&row);
}

/** Goes down the tree row by row, and counts the nodes and the rows. */
static void measure(const struct node *root, int *nodes, int *rows) {
    Nodes row = {0};
    *nodes = *rows = 0;
    if (root != NULL) {
        push(&row, root);
    }
    for (; row.count > 0; go_down(&row)) {
        *nodes += row.count;
        ++*rows;
    }
    finish(&row);
}

/** The number of nodes. O(n). */
int size(const struct node *root) {
    int nodes, rows;
    measure(root, &nodes, &rows);
    return nodes;
}

/** The number of rows. O(n). */
int height(const struct node *root) {
    int nodes, rows;
    measure(root, &nodes, &rows);
    return rows;
}

/** Search. Nothing says which way to go, so O(n). */
const struct node *find(const struct node *root, const char *data) {
    Nodes waiting = {0};
    const struct node *node = root;
    while (node != NULL && strcmp(node->data, data) != 0) {
        if (node->right != NULL) {
            push(&waiting, node->right);
        }
        node = node->left != NULL ? node->left : waiting.count > 0 ? pop(&waiting) : NULL;
    }
    finish(&waiting);
    return node;
}

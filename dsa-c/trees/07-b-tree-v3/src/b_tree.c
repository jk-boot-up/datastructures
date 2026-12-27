/** The B-tree's operations, written with loops. */
#include "b_tree.h"

#include <stdlib.h>

static void free_node(struct node *node) {
    free(node->keys);
    free(node->below);
    free(node);
}

/** A node without keys, or NULL when there is no memory. */
static struct node *new_node(int most, int lowest) {
    struct node *node = calloc(1, sizeof *node);
    if (node == NULL) {
        return NULL;
    }
    node->keys = calloc((size_t) most, sizeof *node->keys);
    node->below = lowest ? NULL : calloc((size_t) most + 1, sizeof(struct node *));
    if (node->keys == NULL || (!lowest && node->below == NULL)) {
        free_node(node);
        return NULL;
    }
    return node;
}

Status create(BTree *tree, int most, CompareFn compare) {
    *tree = (BTree) {0};
    if (most < 3 || most % 2 == 0) {
        return STATUS_BAD_SIZE;
    }
    tree->most = most;
    tree->compare = compare;
    tree->root = new_node(most, 1);
    return tree->root == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}

/** Recursive in every version: the tree has too few rows for that to matter. */
static void free_part(struct node *node) {
    if (node != NULL) {
        for (int i = 0; node->below != NULL && i <= node->count; i++) {
            free_part(node->below[i]);
        }
        free_node(node);
    }
}

void destroy(BTree *tree) {
    free_part(tree->root);
    tree->root = NULL;
    tree->size = 0;
}

/** The number of rows, the same on every way down. O(log n). */
int height(const BTree *tree) {
    int rows = 1;
    for (const struct node *node = tree->root; node->below != NULL; node = node->below[0]) {
        rows++;
    }
    return rows;
}

static int compare(const BTree *tree, const void *a, const void *b) {
    return tree->compare(a, b);
}

/** The place of the first key that is not smaller than the one sought, by halving. O(log most). */
static int place_of(const BTree *tree, const struct node *node, const void *key) {
    int from = 0, to = node->count;
    while (from < to) {
        int middle = (from + to) / 2;
        if (compare(tree, node->keys[middle], key) < 0) {
            from = middle + 1;
        } else {
            to = middle;
        }
    }
    return from;
}

/** Is the key at the place where place_of says it must be? */
static int is_at(const BTree *tree, const struct node *node, int i, const void *key) {
    return i < node->count && compare(tree, node->keys[i], key) == 0;
}

static void insert_key(struct node *node, int i, const void *key) {
    for (int j = node->count; j > i; j--) {
        node->keys[j] = node->keys[j - 1];
    }
    node->keys[i] = key;
    node->count++;
}

static const void *remove_key(struct node *node, int i) {
    const void *key = node->keys[i];
    node->count--;
    for (int j = i; j < node->count; j++) {
        node->keys[j] = node->keys[j + 1];
    }
    return key;
}

/** Puts a node at place i. Call it after insert_key, when count has already gone up. */
static void insert_below(struct node *node, int i, struct node *part) {
    for (int j = node->count; j > i; j--) {
        node->below[j] = node->below[j - 1];
    }
    node->below[i] = part;
}

/** Takes out the node at place i. Call it after remove_key, when count has already gone down. */
static struct node *remove_below(struct node *node, int i) {
    struct node *part = node->below[i];
    for (int j = i; j <= node->count; j++) {
        node->below[j] = node->below[j + 1];
    }
    return part;
}

/** Splits the full node at place i below another: its larger half moves to a new node, and its middle key goes up. */
static Status split(const BTree *tree, struct node *above, int i) {
    int half = tree->most / 2;
    struct node *full = above->below[i];
    struct node *right = new_node(tree->most, full->below == NULL);
    if (right == NULL) {
        return STATUS_NO_MEMORY;
    }
    for (int j = 0; j < half; j++) {
        right->keys[j] = full->keys[half + 1 + j];
    }
    for (int j = 0; full->below != NULL && j <= half; j++) {
        right->below[j] = full->below[half + 1 + j];
    }
    right->count = full->count = half;
    insert_key(above, i, full->keys[half]);
    insert_below(above, i + 1, right);
    return STATUS_OK;
}

/** Joins the nodes on both sides of key i, with that key between them. Both hold the fewest keys allowed. */
static void join(struct node *above, int i) {
    struct node *left = above->below[i];
    left->keys[left->count++] = remove_key(above, i);
    struct node *right = remove_below(above, i + 1);
    for (int j = 0; j < right->count; j++) {
        left->keys[left->count + j] = right->keys[j];
    }
    for (int j = 0; left->below != NULL && j <= right->count; j++) {
        left->below[left->count + j] = right->below[j];
    }
    left->count += right->count;
    free_node(right);
}

/** Gives the node at place i one more key: from a neighbour if one has a key to spare, or else by joining two nodes. */
static void refill(const BTree *tree, struct node *above, int i) {
    int fewest = tree->most / 2;
    struct node *node = above->below[i];
    if (i > 0 && above->below[i - 1]->count > fewest) {
        struct node *left = above->below[i - 1];
        insert_key(node, 0, above->keys[i - 1]);
        above->keys[i - 1] = remove_key(left, left->count - 1);
        if (node->below != NULL) {
            insert_below(node, 0, left->below[left->count + 1]);
        }
    } else if (i < above->count && above->below[i + 1]->count > fewest) {
        struct node *right = above->below[i + 1];
        insert_key(node, node->count, above->keys[i]);
        above->keys[i] = remove_key(right, 0);
        if (node->below != NULL) {
            node->below[node->count] = remove_below(right, 0);
        }
    } else {
        join(above, i < above->count ? i : i - 1);
    }
}

static const void *largest(const struct node *node) {
    while (node->below != NULL) {
        node = node->below[node->count];
    }
    return node->keys[node->count - 1];
}

static const void *smallest(const struct node *node) {
    while (node->below != NULL) {
        node = node->below[0];
    }
    return node->keys[0];
}

static int is_in(const BTree *tree, const struct node *node, const void *key) {
    for (;;) {
        int i = place_of(tree, node, key);
        if (is_at(tree, node, i, key)) {
            return 1;
        }
        if (node->below == NULL) {
            return 0;
        }
        node = node->below[i];
    }
}

static Status insert_below_top(BTree *tree, struct node *node, const void *key) {
    for (;;) {
        int i = place_of(tree, node, key);
        if (is_at(tree, node, i, key)) {
            return STATUS_ALREADY_IN;
        }
        if (node->below == NULL) {              /* new keys always go into the lowest row */
            insert_key(node, i, key);
            tree->size++;
            return STATUS_OK;
        }
        if (node->below[i]->count < tree->most) {
            node = node->below[i];
        } else if (split(tree, node, i) != STATUS_OK) {     /* after a split, look at this node again */
            return STATUS_NO_MEMORY;
        }
    }
}

static Status delete_below(BTree *tree, struct node *node, const void *key) {
    int fewest = tree->most / 2;
    for (;;) {
        int i = place_of(tree, node, key);
        int found = is_at(tree, node, i, key);
        if (node->below == NULL) {              /* keys are only ever taken from the lowest row */
            if (found) {
                remove_key(node, i);
                tree->size--;
            }
            return found ? STATUS_OK : STATUS_NOT_FOUND;
        }
        if (found && node->below[i]->count > fewest) {
            key = node->keys[i] = largest(node->below[i]);
        } else if (found && node->below[i + 1]->count > fewest) {
            key = node->keys[i] = smallest(node->below[i + 1]);
            i++;
        } else if (found) {
            join(node, i);
        } else if (node->below[i]->count == fewest) {
            refill(tree, node, i);
            i = place_of(tree, node, key);      /* the keys of this node may have changed */
        }
        node = node->below[i];
    }
}

/** More rows than any tree with an int number of keys can have. */
enum { MOST_ROWS = 34 };

static void walk(const struct node *root, VisitFn visit, void *context) {
    const struct node *path[MOST_ROWS] = {root};
    int next[MOST_ROWS] = {0};                  /* the next key to visit in each node of the path */
    int row = 0;
    while (row >= 0) {
        const struct node *node = path[row];
        if (node->below != NULL) {              /* down on the left of the next key, as far as possible */
            path[row + 1] = node->below[next[row]];
            next[++row] = 0;
            continue;
        }
        for (int i = 0; i < node->count; i++) {
            visit(node->keys[i], context);
        }
        row--;
        while (row >= 0 && next[row] == path[row]->count) {
            row--;                              /* this node is finished */
        }
        if (row >= 0) {
            visit(path[row]->keys[next[row]++], context);
        }
    }
}

/** O(log n) keys compared, in at most one node of each row. */
int contains(const BTree *tree, const void *key) {
    return is_in(tree, tree->root, key);
}

/** Insertion: always into the lowest row, and full nodes on the way there are split. O(log n) nodes. */
Status insert(BTree *tree, const void *key) {
    if (tree->root->count == tree->most) {      /* the only way the tree gets a new row */
        struct node *top = new_node(tree->most, 0);
        if (top == NULL) {
            return STATUS_NO_MEMORY;
        }
        top->below[0] = tree->root;
        if (split(tree, top, 0) != STATUS_OK) {
            free_node(top);
            return STATUS_NO_MEMORY;
        }
        tree->root = top;
    }
    return insert_below_top(tree, tree->root, key);
}

/**
 * Deletion: always from the lowest row. A key higher up is replaced by the next smaller or larger one, which is
 * then deleted instead. Nodes on the way that hold the fewest keys allowed get one more first. O(log n) nodes.
 */
Status delete_key(BTree *tree, const void *key) {
    Status status = delete_below(tree, tree->root, key);
    if (tree->root->count == 0 && tree->root->below != NULL) {      /* the only way the tree loses a row */
        struct node *gone = tree->root;
        tree->root = gone->below[0];
        free_node(gone);
    }
    return status;
}

/** Every key in order: what is below on the left of each key, then the key itself. O(n). */
void in_order(const BTree *tree, VisitFn visit, void *context) {
    walk(tree->root, visit, context);
}

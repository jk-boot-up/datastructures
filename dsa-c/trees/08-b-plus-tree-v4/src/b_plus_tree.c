/** The B+ tree's operations, going down recursively. */
#include "b_plus_tree.h"

#include <stdlib.h>

static void free_node(struct node *node) {
    free(node->keys);
    free(node->values);
    free(node->below);
    free(node);
}

/** An empty page, or NULL when there is no memory. */
static struct node *new_node(int most, int lowest) {
    struct node *node = calloc(1, sizeof *node);
    if (node == NULL) {
        return NULL;
    }
    node->keys = calloc((size_t) most, sizeof *node->keys);
    if (lowest) {
        node->values = calloc((size_t) most, sizeof *node->values);
    } else {
        node->below = calloc((size_t) most + 1, sizeof(struct node *));
    }
    if (node->keys == NULL || (node->values == NULL && node->below == NULL)) {
        free_node(node);
        return NULL;
    }
    return node;
}

Status create(BPlusTree *tree, int most, CompareFn compare) {
    *tree = (BPlusTree) {0};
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

void destroy(BPlusTree *tree) {
    free_part(tree->root);
    tree->root = NULL;
    tree->size = 0;
}

/** The number of rows, the same on every way down. O(log n). */
int height(const BPlusTree *tree) {
    int rows = 1;
    for (const struct node *node = tree->root; node->below != NULL; node = node->below[0]) {
        rows++;
    }
    return rows;
}

static int compare(const BPlusTree *tree, const void *a, const void *b) {
    return tree->compare(a, b);
}

/** In the lowest row: the place of the first key that is not smaller than the one sought, by halving. */
static int place_of(const BPlusTree *tree, const struct node *leaf, const void *key) {
    int from = 0, to = leaf->count;
    while (from < to) {
        int middle = (from + to) / 2;
        if (compare(tree, leaf->keys[middle], key) < 0) {
            from = middle + 1;
        } else {
            to = middle;
        }
    }
    return from;
}

/** Is the key at the place where place_of says it must be? */
static int is_at(const BPlusTree *tree, const struct node *leaf, int i, const void *key) {
    return i < leaf->count && compare(tree, leaf->keys[i], key) == 0;
}

/** On a page of signposts: which page to open for a key. It is right of every signpost that is not larger. */
static int way_for(const BPlusTree *tree, const struct node *node, const void *key) {
    int from = 0, to = node->count;
    while (from < to) {
        int middle = (from + to) / 2;
        if (compare(tree, node->keys[middle], key) <= 0) {
            from = middle + 1;
        } else {
            to = middle;
        }
    }
    return from;
}

/** Moves the keys from place i on, and in the lowest row their values, to make a gap for one more. */
static void make_room(struct node *node, int i) {
    for (int j = node->count; j > i; j--) {
        node->keys[j] = node->keys[j - 1];
        if (node->values != NULL) {
            node->values[j] = node->values[j - 1];
        }
    }
    node->count++;
}

static void insert_entry(struct node *leaf, int i, const void *key, const void *value) {
    make_room(leaf, i);
    leaf->keys[i] = key;
    leaf->values[i] = value;
}

/** Puts a signpost at place i, and the page it points to on its right. */
static void insert_sign(struct node *node, int i, const void *key, struct node *right) {
    make_room(node, i);
    node->keys[i] = key;
    for (int j = node->count; j > i + 1; j--) {
        node->below[j] = node->below[j - 1];
    }
    node->below[i + 1] = right;
}

/** Takes out key i, and in the lowest row its value. */
static void remove_key(struct node *node, int i) {
    node->count--;
    for (int j = i; j < node->count; j++) {
        node->keys[j] = node->keys[j + 1];
        if (node->values != NULL) {
            node->values[j] = node->values[j + 1];
        }
    }
}

/** Takes out the page at place i. Call it after remove_key, when count has already gone down. */
static void remove_below(struct node *node, int i) {
    for (int j = i; j <= node->count; j++) {
        node->below[j] = node->below[j + 1];
    }
}

/** Splits the full page at place i below another. */
static Status split(const BPlusTree *tree, struct node *above, int i) {
    int half = tree->most / 2;
    struct node *left = above->below[i];
    int lowest = left->below == NULL;
    struct node *right = new_node(tree->most, lowest);
    if (right == NULL) {
        return STATUS_NO_MEMORY;
    }
    int start = lowest ? half : half + 1;       /* a signpost in the middle moves up; an entry is copied */
    for (int j = start; j < tree->most; j++) {
        right->keys[j - start] = left->keys[j];
        if (lowest) {
            right->values[j - start] = left->values[j];
        }
    }
    for (int j = start; !lowest && j <= tree->most; j++) {
        right->below[j - start] = left->below[j];
    }
    right->count = tree->most - start;
    insert_sign(above, i, left->keys[half], right);
    left->count = half;
    if (lowest) {
        right->next = left->next;
        left->next = right;
    }
    return STATUS_OK;
}

/** Joins the pages on both sides of signpost i. Both hold the fewest keys allowed. */
static void join(struct node *above, int i) {
    struct node *left = above->below[i], *right = above->below[i + 1];
    if (left->below != NULL) {
        left->keys[left->count++] = above->keys[i];
    }
    for (int j = 0; j < right->count; j++) {
        left->keys[left->count + j] = right->keys[j];
        if (left->values != NULL) {
            left->values[left->count + j] = right->values[j];
        }
    }
    for (int j = 0; left->below != NULL && j <= right->count; j++) {
        left->below[left->count + j] = right->below[j];
    }
    left->count += right->count;
    left->next = right->next;
    remove_key(above, i);
    remove_below(above, i + 1);
    free_node(right);
}

/** Gives the page at place i one more key: from a neighbour if one has a key to spare, or else by joining two pages. */
static void refill(const BPlusTree *tree, struct node *above, int i) {
    int fewest = tree->most / 2;
    struct node *node = above->below[i];
    if (i > 0 && above->below[i - 1]->count > fewest) {
        struct node *left = above->below[i - 1];
        int last = left->count - 1;
        make_room(node, 0);
        if (node->values != NULL) {
            node->keys[0] = left->keys[last];
            node->values[0] = left->values[last];
        } else {
            node->keys[0] = above->keys[i - 1];
            for (int j = node->count; j > 0; j--) {
                node->below[j] = node->below[j - 1];
            }
            node->below[0] = left->below[last + 1];
        }
        above->keys[i - 1] = left->keys[last];
        remove_key(left, last);
    } else if (i < above->count && above->below[i + 1]->count > fewest) {
        struct node *right = above->below[i + 1];
        if (node->values != NULL) {
            insert_entry(node, node->count, right->keys[0], right->values[0]);
            remove_key(right, 0);
            above->keys[i] = right->keys[0];
        } else {
            insert_sign(node, node->count, above->keys[i], right->below[0]);
            above->keys[i] = right->keys[0];
            remove_key(right, 0);
            remove_below(right, 0);
        }
    } else {
        join(above, i < above->count ? i : i - 1);
    }
}

static Status put_on_leaf(BPlusTree *tree, struct node *leaf, const void *key, const void *value) {
    int i = place_of(tree, leaf, key);
    if (is_at(tree, leaf, i, key)) {
        leaf->values[i] = value;
    } else {
        insert_entry(leaf, i, key, value);
        tree->size++;
    }
    return STATUS_OK;
}

static Status delete_from_leaf(BPlusTree *tree, struct node *leaf, const void *key) {
    int i = place_of(tree, leaf, key);
    if (!is_at(tree, leaf, i, key)) {
        return STATUS_NOT_FOUND;
    }
    remove_key(leaf, i);
    tree->size--;
    return STATUS_OK;
}

static const struct node *leaf_for(const BPlusTree *tree, const struct node *node, const void *key) {
    return node->below == NULL ? node : leaf_for(tree, node->below[way_for(tree, node, key)], key);
}

static Status put_below(BPlusTree *tree, struct node *node, const void *key, const void *value) {
    if (node->below == NULL) {                  /* base case: entries are only in the lowest row */
        return put_on_leaf(tree, node, key, value);
    }
    int i = way_for(tree, node, key);
    if (node->below[i]->count == tree->most) {
        if (split(tree, node, i) != STATUS_OK) {
            return STATUS_NO_MEMORY;
        }
        i = way_for(tree, node, key);           /* there is one signpost more now */
    }
    return put_below(tree, node->below[i], key, value);
}

static Status delete_below(BPlusTree *tree, struct node *node, const void *key) {
    if (node->below == NULL) {
        return delete_from_leaf(tree, node, key);
    }
    int i = way_for(tree, node, key);
    if (node->below[i]->count == tree->most / 2) {
        refill(tree, node, i);
        i = way_for(tree, node, key);           /* the signposts may have changed */
    }
    return delete_below(tree, node->below[i], key);
}

/** The value that belongs to a key. O(log n): always one page in each row. */
Status get(const BPlusTree *tree, const void *key, const void **value) {
    const struct node *leaf = leaf_for(tree, tree->root, key);
    int i = place_of(tree, leaf, key);
    if (!is_at(tree, leaf, i, key)) {
        return STATUS_NOT_FOUND;
    }
    *value = leaf->values[i];
    return STATUS_OK;
}

/** Stores a value under a key, in place of the one it had. Full pages on the way are split. O(log n) pages. */
Status put(BPlusTree *tree, const void *key, const void *value) {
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
    return put_below(tree, tree->root, key, value);
}

/**
 * Deletion, from the lowest row. A signpost with the same key may stay: it still points the right way. Pages on
 * the way that hold the fewest keys allowed get one more first. O(log n) pages.
 */
Status delete_key(BPlusTree *tree, const void *key) {
    Status status = delete_below(tree, tree->root, key);
    if (tree->root->count == 0 && tree->root->below != NULL) {      /* the only way the tree loses a row */
        struct node *gone = tree->root;
        tree->root = gone->below[0];
        free_node(gone);
    }
    return status;
}

/**
 * Shows a visitor every entry from one key to another, both included, in order, and returns how many there were.
 * O(log n) to find the first, and then one page after another.
 */
int range(const BPlusTree *tree, const void *from, const void *to, VisitFn visit, void *context) {
    int found = 0;
    const struct node *leaf = leaf_for(tree, tree->root, from);
    for (int i = place_of(tree, leaf, from); leaf != NULL; leaf = leaf->next, i = 0) {
        for (; i < leaf->count; i++, found++) {
            if (compare(tree, leaf->keys[i], to) > 0) {
                return found;
            }
            visit(leaf->keys[i], leaf->values[i], context);
        }
    }
    return found;
}

/** The treap's operations, with recursive split and merge. */
#include "treap.h"

#include <stdlib.h>

void create(Treap *tree, CompareFn compare) {
    tree->root = NULL;
    tree->size = 0;
    tree->random = 2026;
    tree->compare = compare;
}

/** Frees every node with a loop: left nodes are turned up to the top until the top has only a right one. */
void destroy(Treap *tree) {
    struct node *top = tree->root;
    while (top != NULL) {
        if (top->left != NULL) {
            struct node *left = top->left;
            top->left = left->right;
            left->right = top;
            top = left;
        } else {
            struct node *right = top->right;
            free(top);
            top = right;
        }
    }
    tree->root = NULL;
    tree->size = 0;
}

static int compare(const Treap *tree, const void *a, const void *b) {
    return tree->compare(a, b);
}

/** The address of the pointer to the key's node, or of a NULL when it is not there. */
static struct node **find(const Treap *tree, struct node **place, const void *key) {
    if (*place == NULL) {                       /* base case: an empty part holds nothing */
        return place;
    }
    int c = compare(tree, key, (*place)->key);
    if (c == 0) {
        return place;
    }
    return find(tree, c < 0 ? &(*place)->left : &(*place)->right, key);
}

/** Splits a part into the keys that are smaller than the given one, and those that are larger. */
static void split(const Treap *tree, struct node *part, const void *key, struct node **smaller, struct node **larger) {
    if (part == NULL) {
        *smaller = *larger = NULL;
    } else if (compare(tree, part->key, key) < 0) {     /* the node and its left side are smaller; only its right is split */
        *smaller = part;
        split(tree, part->right, key, &part->right, larger);
    } else {
        *larger = part;
        split(tree, part->left, key, smaller, &part->left);
    }
}

/** Merges two parts, where every key of the first is smaller than every key of the second. */
static struct node *merge(struct node *smaller, struct node *larger) {
    if (smaller == NULL || larger == NULL) {
        return smaller == NULL ? larger : smaller;
    }
    if (smaller->draw > larger->draw) {
        smaller->right = merge(smaller->right, larger);
        return smaller;
    }
    larger->left = merge(smaller, larger->left);
    return larger;
}

static void put(const Treap *tree, struct node **place, struct node *fresh) {
    if (*place == NULL || (*place)->draw < fresh->draw) {
        split(tree, *place, fresh->key, &fresh->left, &fresh->right);       /* all of it goes below the new node */
        *place = fresh;
    } else {
        put(tree, compare(tree, fresh->key, (*place)->key) < 0 ? &(*place)->left : &(*place)->right, fresh);
    }
}

/** Best O(1), average O(log n), worst O(n), which takes very unlucky draws. */
int contains(const Treap *tree, const void *key) {
    struct node *root = tree->root;
    return *find(tree, &root, key) != NULL;
}

/** Insertion, with a number drawn at random. Average O(log n), worst O(n). */
Status insert(Treap *tree, const void *key) {
    tree->random ^= tree->random << 13;         /* xorshift: a small generator of random-looking numbers */
    tree->random ^= tree->random >> 17;
    tree->random ^= tree->random << 5;
    return insert_with_draw(tree, key, (int) (tree->random & 0x7fffffff));
}

Status insert_with_draw(Treap *tree, const void *key, int draw) {
    if (contains(tree, key)) {
        return STATUS_ALREADY_IN;
    }
    struct node *fresh = malloc(sizeof *fresh);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    *fresh = (struct node) {key, draw, NULL, NULL};
    put(tree, &tree->root, fresh);
    tree->size++;
    return STATUS_OK;
}

/** Deletion: the two sides of the node are merged, and take its place. Average O(log n), worst O(n). */
Status delete_key(Treap *tree, const void *key) {
    struct node **place = find(tree, &tree->root, key);
    struct node *gone = *place;
    if (gone == NULL) {
        return STATUS_NOT_FOUND;
    }
    *place = merge(gone->left, gone->right);
    free(gone);
    tree->size--;
    return STATUS_OK;
}

static void walk(const struct node *node, VisitFn visit, void *context) {
    if (node != NULL) {
        walk(node->left, visit, context);
        visit(node->key, context);
        walk(node->right, visit, context);
    }
}

/** Every key in order: left side, key, right side. O(n). */
void in_order(Treap *tree, VisitFn visit, void *context) {
    walk(tree->root, visit, context);
}

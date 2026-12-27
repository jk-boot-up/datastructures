/** The ternary search tree's operations, written with loops. */
#include "ternary_search_tree.h"

#include <stdlib.h>
#include <string.h>

void create(TernarySearchTree *tree) {
    *tree = (TernarySearchTree) {0};
}

/** Recursive in every version: it goes no deeper than the longest search. */
static void free_part(struct node *node) {
    if (node != NULL) {
        free_part(node->left);
        free_part(node->middle);
        free_part(node->right);
        free(node);
    }
}

void destroy(TernarySearchTree *tree) {
    free_part(tree->root);
    create(tree);
}

static struct node *new_node(char letter) {
    struct node *node = calloc(1, sizeof *node);
    if (node != NULL) {
        node->letter = letter;
    }
    return node;
}

/** Makes one search tree of two, where every letter of the first is smaller than every letter of the second. */
static struct node *joined(struct node *smaller, struct node *larger) {
    if (smaller == NULL || larger == NULL) {
        return smaller == NULL ? larger : smaller;
    }
    struct node *smallest = larger;
    while (smallest->left != NULL) {
        smallest = smallest->left;
    }
    smallest->left = smaller;
    return larger;
}

/** The way on from a node for a letter: left, right, or the middle when the letter fits. */
static struct node **way_on(struct node *node, char letter) {
    return letter < node->letter ? &node->left : letter > node->letter ? &node->right : &node->middle;
}

/** Adds the rest of a word. When memory runs out, a few letters may be left over; they do no harm. */
static Status insert_rest(struct node **place, const char *word) {
    for (;;) {
        if (*place == NULL && (*place = new_node(*word)) == NULL) {
            return STATUS_NO_MEMORY;
        }
        struct node *node = *place;
        if (*word == node->letter && word[1] == '\0') {
            Status status = node->word ? STATUS_ALREADY_IN : STATUS_OK;
            node->word = 1;
            return status;
        }
        place = way_on(node, *word);
        word += *word == node->letter;
    }
}

/** The node of the last letter of a text that is not empty, or NULL. */
static const struct node *last(const struct node *node, const char *text) {
    while (node != NULL) {
        if (*text != node->letter) {
            node = *text < node->letter ? node->left : node->right;
        } else if (*++text == '\0') {
            return node;
        } else {
            node = node->middle;
        }
    }
    return NULL;
}

static void delete_rest(struct node **place, const char *word) {
    struct node **cut = place;                  /* the highest place from which on every node serves this word alone */
    for (;;) {
        struct node *node = *place;
        if (node->left != NULL || node->right != NULL) {
            cut = place;
        }
        if (*word == node->letter && word[1] == '\0') {
            node->word = 0;
            if (node->middle != NULL) {
                return;                         /* longer words need every node */
            }
            break;
        }
        place = way_on(node, *word);
        if (*word != node->letter || node->word) {
            cut = place;
        }
        word += *word == node->letter;
    }
    struct node *gone = *cut;
    *cut = joined(gone->left, gone->right);
    while (gone != NULL) {                      /* from there on, only the middle ways are left */
        struct node *next = gone->middle;
        free(gone);
        gone = next;
    }
}

/** Work a walk must still do, newest first: a stack made of linked cells. */
struct waiting {
    const struct node *node;
    size_t length;                              /* the letters of the text before this node */
    int left_is_done;
    struct waiting *below;
};

/** Adds a node to the waiting work, unless there is no node. Returns false when there is no memory. */
static int push(struct waiting **waiting, const struct node *node, size_t length, int left_is_done) {
    if (node == NULL) {
        return 1;
    }
    struct waiting *cell = malloc(sizeof *cell);
    if (cell == NULL) {
        return 0;
    }
    *cell = (struct waiting) {node, length, left_is_done, *waiting};
    *waiting = cell;
    return 1;
}

/** Shows the words from a node on that fit the pattern; without a pattern, all of them. text holds the letters before. */
static Status walk(const struct node *start, char *text, size_t length, const char *pattern, VisitFn visit, void *context) {
    struct waiting *waiting = NULL;
    int ok = push(&waiting, start, length, 0);
    while (waiting != NULL) {
        struct waiting *cell = waiting;
        const struct node *node = cell->node;
        size_t i = cell->length;
        int left_is_done = cell->left_is_done;
        waiting = cell->below;
        free(cell);
        if (!ok) {
            continue;                           /* only free the rest */
        }
        char wanted = pattern == NULL ? ANY : pattern[i];
        if (!left_is_done) {                    /* the right side goes in first, so that it comes out last */
            if (wanted == ANY || wanted > node->letter) {
                ok = push(&waiting, node->right, i, 0);
            }
            if (wanted == ANY || wanted == node->letter) {
                ok = ok && push(&waiting, node, i, 1);
            }
            if (wanted == ANY || wanted < node->letter) {
                ok = ok && push(&waiting, node->left, i, 0);
            }
            continue;
        }
        int is_last = pattern != NULL && pattern[i + 1] == '\0';
        text[i] = node->letter;
        if (node->word && (pattern == NULL || is_last)) {
            text[i + 1] = '\0';
            visit(text, context);
        }
        if (!is_last) {
            ok = push(&waiting, node->middle, i + 1, 0);
        }
    }
    return ok ? STATUS_OK : STATUS_NO_MEMORY;
}

/** Adds a word. Average O(length + log n), and at worst every letter is compared with all others in its place. */
Status insert(TernarySearchTree *tree, const char *word) {
    if (*word == '\0' || strchr(word, ANY) != NULL) {
        return STATUS_BAD_WORD;
    }
    int length = (int) strlen(word);
    tree->longest = length > tree->longest ? length : tree->longest;
    Status status = insert_rest(&tree->root, word);
    tree->size += status == STATUS_OK;
    return status;
}

/** Is this a whole word of the tree? Average O(length + log n). */
int contains(const TernarySearchTree *tree, const char *word) {
    const struct node *node = *word == '\0' ? NULL : last(tree->root, word);
    return node != NULL && node->word;
}

/** Takes a word out, and the nodes that no other word needs. Average O(length + log n). */
Status delete_word(TernarySearchTree *tree, const char *word) {
    if (!contains(tree, word)) {
        return STATUS_NOT_FOUND;
    }
    delete_rest(&tree->root, word);
    tree->size--;
    return STATUS_OK;
}

Status starting_with(const TernarySearchTree *tree, const char *start, VisitFn visit, void *context) {
    const struct node *from = tree->root;
    size_t length = strlen(start);
    if (length > 0) {
        const struct node *node = last(tree->root, start);
        if (node == NULL) {
            return STATUS_OK;
        }
        if (node->word) {
            visit(start, context);
        }
        from = node->middle;
    }
    char *text = malloc((size_t) tree->longest + 1);
    if (text == NULL) {
        return STATUS_NO_MEMORY;
    }
    memcpy(text, start, length);
    Status status = walk(from, text, length, NULL, visit, context);
    free(text);
    return status;
}

Status matching(const TernarySearchTree *tree, const char *pattern, VisitFn visit, void *context) {
    if (*pattern == '\0') {
        return STATUS_OK;
    }
    char *text = malloc((size_t) tree->longest + 1);
    if (text == NULL) {
        return STATUS_NO_MEMORY;
    }
    Status status = walk(tree->root, text, 0, pattern, visit, context);
    free(text);
    return status;
}

/** The radix tree's operations, written with loops. */
#include "radix_tree.h"

#include <stdlib.h>
#include <string.h>

void create(RadixTree *tree) {
    *tree = (RadixTree) {0};
}

static void free_node(struct node *node) {
    free(node->piece);
    free(node);
}

/** A node with a copy of a piece, or NULL when there is no memory. */
static struct node *new_node(const char *piece) {
    struct node *node = calloc(1, sizeof *node);
    if (node == NULL) {
        return NULL;
    }
    node->piece = malloc(strlen(piece) + 1);
    if (node->piece == NULL) {
        free(node);
        return NULL;
    }
    strcpy(node->piece, piece);
    return node;
}

/** Frees everything below a node. Recursive in every version: it goes no deeper than the longest word. */
static void free_below(struct node *node) {
    while (node->below != NULL) {
        struct node *gone = node->below;
        node->below = gone->next;
        free_below(gone);
        free_node(gone);
    }
}

void destroy(RadixTree *tree) {
    free_below(&tree->root);
    create(tree);
}

/** The pointer to the node below whose piece begins with a letter, or the place where such a node belongs. */
static struct node **place_for(struct node *node, char letter) {
    struct node **place = &node->below;
    while (*place != NULL && (*place)->piece[0] < letter) {
        place = &(*place)->next;
    }
    return place;
}

static const struct node *below_for(const struct node *node, char letter) {
    const struct node *below = node->below;
    while (below != NULL && below->piece[0] < letter) {
        below = below->next;
    }
    return below != NULL && below->piece[0] == letter ? below : NULL;
}

/** The number of letters with which both begin. */
static size_t shared(const char *a, const char *b) {
    size_t n = 0;
    while (a[n] != '\0' && a[n] == b[n]) {
        n++;
    }
    return n;
}

/** The node one piece further along a word, which is made, or cut to fit, if need be. NULL when there is no memory. */
static struct node *step(struct node *node, const char *word) {
    struct node **place = place_for(node, *word);
    if (*place == NULL || (*place)->piece[0] != *word) {
        struct node *fresh = new_node(word);    /* the rest of the word is one new piece */
        if (fresh != NULL) {
            fresh->next = *place;
            *place = fresh;
        }
        return fresh;
    }
    struct node *below = *place;
    size_t at = shared(below->piece, word);
    if (below->piece[at] != '\0') {             /* cut the piece in two: its end moves to a new node below */
        struct node *rest = new_node(below->piece + at);
        if (rest == NULL) {
            return NULL;
        }
        rest->word = below->word;
        rest->below = below->below;
        below->piece[at] = '\0';
        below->word = 0;
        below->below = rest;
    }
    return below;
}

/** Takes away a node that is not a word and has nothing below it, or joins it with a single node below it. */
static void tidy(struct node **place) {
    struct node *node = *place, *below = node->below;
    if (node->word) {
        return;
    }
    if (below == NULL) {
        *place = node->next;
        free_node(node);
    } else if (below->next == NULL) {
        char *piece = realloc(node->piece, strlen(node->piece) + strlen(below->piece) + 1);
        if (piece == NULL) {
            return;                             /* two nodes instead of one: longer than need be, but right */
        }
        node->piece = strcat(piece, below->piece);
        node->word = below->word;
        node->below = below->below;
        free_node(below);
    }
}

static Status insert_rest(struct node *node, const char *word) {
    while (*word != '\0') {
        node = step(node, word);
        if (node == NULL) {
            return STATUS_NO_MEMORY;
        }
        word += strlen(node->piece);
    }
    Status status = node->word ? STATUS_ALREADY_IN : STATUS_OK;
    node->word = 1;
    return status;
}

static int contains_rest(const struct node *node, const char *word) {
    while (*word != '\0') {
        node = below_for(node, *word);
        if (node == NULL || strncmp(word, node->piece, strlen(node->piece)) != 0) {
            return 0;
        }
        word += strlen(node->piece);
    }
    return node->word;
}

static void delete_rest(struct node *node, const char *word) {
    struct node **place = NULL, **above = NULL;
    while (*word != '\0') {
        above = place;
        place = place_for(node, *word);
        node = *place;
        word += strlen(node->piece);
    }
    node->word = 0;
    tidy(place);
    if (above != NULL) {
        tidy(above);                            /* it may have lost one of its two ways on */
    }
}

/** Shows the words from a node on. text holds the pieces on the way to the node, and path has room for the nodes. */
static void suggest_from(const struct node *node, char *text, const struct node **path, int most, VisitFn visit, void *context) {
    int depth = 0;
    size_t length = strlen(text);
    while (most > 0) {
        if (node->word) {
            visit(text, context);
            most--;
        }
        if (node->below != NULL) {
            path[depth++] = node;               /* to come back to */
            node = node->below;
        } else {
            while (depth > 0 && node->next == NULL) {       /* back up to where something is left to do */
                length -= strlen(node->piece);
                node = path[--depth];
            }
            if (depth == 0) {
                return;
            }
            length -= strlen(node->piece);
            node = node->next;
        }
        strcpy(text + length, node->piece);
        length += strlen(node->piece);
    }
}

/** Adds a word. O(length of the word). */
Status insert(RadixTree *tree, const char *word) {
    if (*word == '\0') {
        return STATUS_BAD_WORD;
    }
    Status status = insert_rest(&tree->root, word);
    if (status == STATUS_OK) {
        int length = (int) strlen(word);
        tree->longest = length > tree->longest ? length : tree->longest;
        tree->size++;
    }
    return status;
}

/** Is this a whole word of the tree? O(length of the word). */
int contains(const RadixTree *tree, const char *word) {
    return contains_rest(&tree->root, word);
}

/** Takes a word out, and joins the pieces that no longer branch. O(length of the word). */
Status delete_word(RadixTree *tree, const char *word) {
    if (*word == '\0' || !contains(tree, word)) {
        return STATUS_NOT_FOUND;
    }
    delete_rest(&tree->root, word);
    tree->size--;
    return STATUS_OK;
}

Status suggest(const RadixTree *tree, const char *start, int most, VisitFn visit, void *context) {
    char *text = calloc((size_t) tree->longest + 1, 1);     /* the pieces on the way: never longer than the longest word */
    const struct node **path = malloc(((size_t) tree->longest + 1) * sizeof *path);
    if (text == NULL || path == NULL) {
        free(text);
        free(path);
        return STATUS_NO_MEMORY;
    }
    const struct node *node = &tree->root;
    while (*start != '\0' && node != NULL) {
        node = below_for(node, *start);
        if (node != NULL) {
            size_t n = shared(node->piece, start);
            if (start[n] != '\0' && node->piece[n] != '\0') {
                node = NULL;                    /* neither is the beginning of the other */
            } else {
                strcat(text, node->piece);
                start += n;
            }
        }
    }
    if (node != NULL) {
        suggest_from(node, text, path, most, visit, context);
    }
    free(path);
    free(text);
    return STATUS_OK;
}

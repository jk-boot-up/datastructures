/** The ternary search tree's operations, written recursively. */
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

/** Adds the rest of a word. When memory runs out, a few letters may be left over; they do no harm. */
static Status insert_rest(struct node **place, const char *word) {
    if (*place == NULL && (*place = new_node(*word)) == NULL) {
        return STATUS_NO_MEMORY;
    }
    struct node *node = *place;
    if (*word < node->letter) {
        return insert_rest(&node->left, word);
    }
    if (*word > node->letter) {
        return insert_rest(&node->right, word);
    }
    if (word[1] != '\0') {
        return insert_rest(&node->middle, word + 1);
    }
    Status status = node->word ? STATUS_ALREADY_IN : STATUS_OK;     /* base case: the last letter has its node */
    node->word = 1;
    return status;
}

/** The node of the last letter of a text that is not empty, or NULL. */
static const struct node *last(const struct node *node, const char *text) {
    if (node == NULL) {
        return NULL;
    }
    if (*text != node->letter) {
        return last(*text < node->letter ? node->left : node->right, text);
    }
    return text[1] == '\0' ? node : last(node->middle, text + 1);
}

static void delete_rest(struct node **place, const char *word) {
    struct node *node = *place;
    if (*word < node->letter) {
        delete_rest(&node->left, word);
    } else if (*word > node->letter) {
        delete_rest(&node->right, word);
    } else if (word[1] != '\0') {
        delete_rest(&node->middle, word + 1);
    } else {
        node->word = 0;
    }
    if (!node->word && node->middle == NULL) {          /* no word needs this letter any more */
        *place = joined(node->left, node->right);
        free(node);
    }
}

/** Shows the words from a node on that fit the pattern; without a pattern, all of them. text holds the i letters before. */
static Status walk(const struct node *node, char *text, size_t i, const char *pattern, VisitFn visit, void *context) {
    if (node == NULL) {
        return STATUS_OK;
    }
    char wanted = pattern == NULL ? ANY : pattern[i];
    int is_last = pattern != NULL && pattern[i + 1] == '\0';
    if (wanted == ANY || wanted < node->letter) {
        walk(node->left, text, i, pattern, visit, context);
    }
    if (wanted == ANY || wanted == node->letter) {
        text[i] = node->letter;
        if (node->word && (pattern == NULL || is_last)) {
            text[i + 1] = '\0';
            visit(text, context);
        }
        if (!is_last) {
            walk(node->middle, text, i + 1, pattern, visit, context);
        }
    }
    if (wanted == ANY || wanted > node->letter) {
        walk(node->right, text, i, pattern, visit, context);
    }
    return STATUS_OK;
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

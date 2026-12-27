/** The trie's operations, written with loops. */
#include "trie.h"

#include <stdlib.h>
#include <string.h>

void create(Trie *trie) {
    *trie = (Trie) {0};
}

/** Frees all nodes below one. Recursive in every version: it goes only as deep as the longest word. */
static void free_below(struct node *node) {
    for (int i = 0; i < LETTERS; i++) {
        if (node->below[i] != NULL) {
            free_below(node->below[i]);
            free(node->below[i]);
            node->below[i] = NULL;
        }
    }
}

void destroy(Trie *trie) {
    free_below(&trie->root);
    create(trie);
}

static int is_letter(char c) {
    return c >= 'a' && c <= 'z';
}

static int is_word(const char *word) {
    for (const char *c = word; *c != '\0'; c++) {
        if (!is_letter(*c)) {
            return 0;
        }
    }
    return word[0] != '\0';
}

/** The number of letters with which words go on from a node. */
static int ways(const struct node *node) {
    int n = 0;
    for (int i = 0; i < LETTERS; i++) {
        n += node->below[i] != NULL;
    }
    return n;
}

/** The node at the end of some letters, or NULL. */
static const struct node *follow(const struct node *node, const char *text) {
    for (; *text != '\0' && node != NULL; text++) {
        node = is_letter(*text) ? node->below[*text - 'a'] : NULL;
    }
    return node;
}

/** Where to cut off a word's end: the pointer below the lowest node on its way that another word needs. */
static struct node **cut_for(struct node *node, const char *word) {
    struct node **cut = NULL;
    for (; *word != '\0'; word++) {
        struct node **below = &node->below[*word - 'a'];
        if (cut == NULL || node->word || ways(node) > 1) {
            cut = below;
        }
        node = *below;
    }
    return cut;
}

static Status insert_rest(struct node *node, const char *word) {
    struct node **first_new = NULL;
    for (; *word != '\0'; word++) {
        struct node **below = &node->below[*word - 'a'];
        if (*below == NULL) {
            *below = calloc(1, sizeof(struct node));
            if (*below == NULL) {
                if (first_new != NULL) {        /* take back what was added */
                    free_below(*first_new);
                    free(*first_new);
                    *first_new = NULL;
                }
                return STATUS_NO_MEMORY;
            }
            first_new = first_new == NULL ? below : first_new;
        }
        node = *below;
    }
    Status status = node->word ? STATUS_ALREADY_IN : STATUS_OK;
    node->word = 1;
    return status;
}

static void delete_rest(struct node *root, const char *word) {
    struct node **cut = cut_for(root, word);
    struct node *end = root;
    for (const char *c = word; *c != '\0'; c++) {
        end = end->below[*c - 'a'];
    }
    end->word = 0;
    if (ways(end) == 0) {
        free_below(*cut);
        free(*cut);
        *cut = NULL;
    }
}

/** Adds a word. O(length of the word). */
Status insert(Trie *trie, const char *word) {
    if (!is_word(word)) {
        return STATUS_BAD_WORD;
    }
    Status status = insert_rest(&trie->root, word);
    if (status == STATUS_OK) {
        int length = (int) strlen(word);
        trie->longest = length > trie->longest ? length : trie->longest;
        trie->size++;
    }
    return status;
}

/** Is this a whole word of the trie? O(length of the word), and less when its beginning is not there. */
int contains(const Trie *trie, const char *word) {
    const struct node *node = follow(&trie->root, word);
    return node != NULL && node->word;
}

/** Takes a word out, and the nodes that no other word needs. O(length of the word). */
Status delete_word(Trie *trie, const char *word) {
    if (!contains(trie, word)) {
        return STATUS_NOT_FOUND;
    }
    delete_rest(&trie->root, word);
    trie->size--;
    return STATUS_OK;
}

Status suggest(const Trie *trie, const char *start, int most, VisitFn visit, void *context) {
    const struct node *node = follow(&trie->root, start);
    if (node == NULL || most <= 0) {
        return STATUS_OK;
    }
    size_t length = strlen(start);
    char *text = malloc((size_t) trie->longest + 1);        /* no way down is longer than the longest word */
    const struct node **path = malloc(((size_t) trie->longest - length + 1) * sizeof *path);
    if (text == NULL || path == NULL) {
        free(text);
        free(path);
        return STATUS_NO_MEMORY;
    }
    memcpy(text, start, length + 1);
    /* The way down is kept in path and in text. When a node has no more letters to offer, the walk goes back up
       by one, and carries on after the letter it came from. */
    int depth = 0, letter = 0;
    path[0] = node;
    if (node->word) {
        visit(text, context);
        most--;
    }
    while (most > 0) {
        while (letter < LETTERS && path[depth]->below[letter] == NULL) {
            letter++;
        }
        if (letter < LETTERS) {
            path[depth + 1] = path[depth]->below[letter];
            depth++;
            text[length++] = (char) ('a' + letter);
            text[length] = '\0';
            if (path[depth]->word) {
                visit(text, context);
                most--;
            }
            letter = 0;
        } else if (depth == 0) {
            break;
        } else {
            letter = text[--length] - 'a' + 1;
            depth--;
        }
    }
    free(path);
    free(text);
    return STATUS_OK;
}

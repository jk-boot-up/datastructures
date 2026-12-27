/** The trie's operations, written recursively. */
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
    if (node == NULL || *text == '\0') {        /* base case: all letters are used up, or no word goes on */
        return node;
    }
    return is_letter(*text) ? follow(node->below[*text - 'a'], text + 1) : NULL;
}

/** Adds the rest of a word below a node. */
static Status insert_rest(struct node *node, const char *word) {
    if (*word == '\0') {
        Status status = node->word ? STATUS_ALREADY_IN : STATUS_OK;
        node->word = 1;
        return status;
    }
    struct node **below = &node->below[*word - 'a'];
    int is_new = *below == NULL;
    if (is_new) {
        *below = calloc(1, sizeof(struct node));
        if (*below == NULL) {
            return STATUS_NO_MEMORY;
        }
    }
    Status status = insert_rest(*below, word + 1);
    if (is_new && status == STATUS_NO_MEMORY) {
        free(*below);
        *below = NULL;
    }
    return status;
}

/** Shows the words from a node on. text holds the letters on the way to the node. Returns how many may still follow. */
static int suggest_from(const struct node *node, char *text, size_t length, int most, VisitFn visit, void *context) {
    if (node->word && most > 0) {
        text[length] = '\0';
        visit(text, context);
        most--;
    }
    for (int i = 0; i < LETTERS && most > 0; i++) {
        if (node->below[i] != NULL) {
            text[length] = (char) ('a' + i);
            most = suggest_from(node->below[i], text, length + 1, most, visit, context);
        }
    }
    return most;
}

/** Takes the rest of a word out below a node. True if no word needs the node any more. */
static int delete_rest(struct node *node, const char *word) {
    if (*word == '\0') {
        node->word = 0;
    } else {
        struct node **below = &node->below[*word - 'a'];
        if (delete_rest(*below, word + 1)) {
            free(*below);
            *below = NULL;
        }
    }
    return !node->word && ways(node) == 0;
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
    if (text == NULL) {
        return STATUS_NO_MEMORY;
    }
    memcpy(text, start, length);
    suggest_from(node, text, length, most, visit, context);
    free(text);
    return STATUS_OK;
}

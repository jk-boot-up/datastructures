/**
 * A trie: a tree of letters, in which a word is the way down from the top. The name comes from "retrieval",
 * and is usually spoken like "try".
 *
 * Words with the same beginning share the nodes of that beginning. So everything that starts with a few
 * letters is in one place, and finding a word takes one step for each of its letters, however many other words
 * there are. The price is memory: every node has room for all 26 letters.
 *
 * Written recursively: a word is its first letter, and then the rest of the word in the node below. The calls
 * go as deep as the word is long, so they cannot overflow the call stack.
 *
 * The trie keeps the letters itself, so the caller's words may go away after insert.
 */
#ifndef TRIE_H
#define TRIE_H

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_IN,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY,
    STATUS_BAD_WORD                 /* a word needs at least one letter, and only the letters a to z */
} Status;

enum { LETTERS = 26 };

/** One way down for each letter, and whether a word ends here. */
struct node {
    struct node *below[LETTERS];
    int word;
};

typedef struct {
    struct node root;
    int size;
    int longest;                    /* the length of the longest word there has been */
} Trie;

/** Called with each suggestion, in order. context is whatever the caller passed in. */
typedef void (*VisitFn)(const char *word, void *context);

void   create(Trie *trie);
void   destroy(Trie *trie);
Status insert(Trie *trie, const char *word);
int    contains(const Trie *trie, const char *word);
Status delete_word(Trie *trie, const char *word);

/** Shows a visitor the words that start with some letters, in order, but no more than most. */
Status suggest(const Trie *trie, const char *start, int most, VisitFn visit, void *context);

#endif

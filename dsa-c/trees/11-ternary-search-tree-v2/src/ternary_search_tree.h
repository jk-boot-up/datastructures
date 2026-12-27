/**
 * A ternary search tree: a trie in which the letters that can follow are kept in a small search tree.
 *
 * A trie node has room for all 26 letters, and most of that room is empty. Here a node has one letter and three
 * ways on: left for a smaller letter in the same place, right for a larger one, and the middle for the next
 * letter of the word. It works for any letters, and the words stay in order.
 *
 * The left and right ways make small search trees, so they have the weakness of search trees: words that arrive
 * in order make them long, and words in a mixed order keep them low.
 *
 * Written recursively. A call goes one node further, so there are at most as many as the letters of the word,
 * and the letters tried in each place.
 *
 * The tree keeps the letters itself, so the caller's words may go away after insert.
 */
#ifndef TERNARY_SEARCH_TREE_H
#define TERNARY_SEARCH_TREE_H

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_IN,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY,
    STATUS_BAD_WORD                 /* a word needs at least one letter, and no ANY */
} Status;

/** In a pattern, this stands for any letter. */
#define ANY '?'

struct node {
    char letter;
    int word;                       /* true when a word ends with this letter */
    struct node *left;              /* for a smaller letter in the same place of the word */
    struct node *middle;            /* for the next letter of the word, once this one fits */
    struct node *right;             /* for a larger letter in the same place of the word */
};

typedef struct {
    struct node *root;
    int size;
    int longest;                    /* the length of the longest word there has been */
} TernarySearchTree;

/** Called with each word found, in order. context is whatever the caller passed in. */
typedef void (*VisitFn)(const char *word, void *context);

void   create(TernarySearchTree *tree);
void   destroy(TernarySearchTree *tree);
Status insert(TernarySearchTree *tree, const char *word);
int    contains(const TernarySearchTree *tree, const char *word);
Status delete_word(TernarySearchTree *tree, const char *word);

/** Shows a visitor the words that start with some letters. */
Status starting_with(const TernarySearchTree *tree, const char *start, VisitFn visit, void *context);

/** Shows a visitor the words that fit a pattern, in which ANY stands for any one letter. */
Status matching(const TernarySearchTree *tree, const char *pattern, VisitFn visit, void *context);

#endif

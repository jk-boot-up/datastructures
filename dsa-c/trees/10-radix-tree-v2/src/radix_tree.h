/**
 * A radix tree: a trie that stores a whole piece of a word in one node, for as long as there is only one way
 * to go on.
 *
 * In a trie, every letter has a node of its own, even where nothing branches off. Here a node is cut in two
 * only when a new word leaves its piece in the middle, and two nodes become one again when the word that made
 * them part is gone. So there are never twice as many nodes as words, however long the words are.
 *
 * Written recursively: a word is a piece, and then the rest of the word below it. There are at most as many
 * calls as the word has letters, so they cannot overflow the call stack.
 *
 * The tree keeps the letters itself, so the caller's words may go away after insert.
 */
#ifndef RADIX_TREE_H
#define RADIX_TREE_H

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_IN,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY,
    STATUS_BAD_WORD                 /* a word needs at least one letter */
} Status;

/** A piece of a word, and the first of the nodes below it. Nodes side by side are in order. */
struct node {
    char *piece;                    /* NULL only in the node at the top */
    int word;                       /* true when the pieces on the way to here make a whole word */
    struct node *below;
    struct node *next;
};

typedef struct {
    struct node root;
    int size;
    int longest;                    /* the length of the longest word there has been */
} RadixTree;

/** Called with each suggestion, in order. context is whatever the caller passed in. */
typedef void (*VisitFn)(const char *word, void *context);

void   create(RadixTree *tree);
void   destroy(RadixTree *tree);
Status insert(RadixTree *tree, const char *word);
int    contains(const RadixTree *tree, const char *word);
Status delete_word(RadixTree *tree, const char *word);

/** Shows a visitor the words that start with some letters, in order, but no more than most. */
Status suggest(const RadixTree *tree, const char *start, int most, VisitFn visit, void *context);

#endif

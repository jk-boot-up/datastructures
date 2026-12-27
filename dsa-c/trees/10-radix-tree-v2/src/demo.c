/** Follows the phone keyboard again, when its words are long and share long beginnings. */
#include <stdio.h>
#include <string.h>

#include "radix_tree.h"

/** Writes the tree with a star after each word: (inter(net* view*)). */
static void shape(const struct node *node) {
    printf("%s%s", node->piece == NULL ? "" : node->piece, node->word ? "*" : "");
    for (const struct node *below = node->below; below != NULL; below = below->next) {
        printf(below == node->below ? "(" : " ");
        shape(below);
    }
    printf(node->below != NULL ? ")" : "");
}

static void show(const char *label, const RadixTree *tree) {
    printf("  %s", label);
    shape(&tree->root);
    printf("\n");
}

static int nodes(const struct node *node) {
    int n = 1;
    for (const struct node *below = node->below; below != NULL; below = below->next) {
        n += nodes(below);
    }
    return n;
}

/** The nodes a trie would need for the same words: one for each letter, and the empty one at the top. */
static int trie_nodes(const struct node *node) {
    int n = node->piece == NULL ? 1 : (int) strlen(node->piece);
    for (const struct node *below = node->below; below != NULL; below = below->next) {
        n += trie_nodes(below);
    }
    return n;
}

/** The nodes below the top one that a word of the tree goes through. */
static int pieces(const RadixTree *tree, const char *word) {
    int n = 0;
    const struct node *node = &tree->root;
    for (; *word != '\0'; word += strlen(node->piece), n++) {
        for (node = node->below; node->piece[0] != *word; node = node->next) {
        }
    }
    return n;
}

static void print(const char *word, void *comma) {
    const char **before = comma;
    printf("%s%s", *before, word);
    *before = ", ";
}

static void show_suggestions(const char *label, const RadixTree *tree, const char *start, int most) {
    const char *comma = "";
    printf("  %s: ", label);
    suggest(tree, start, most, print, &comma);
    printf("\n");
}

static const char *yes_or_no(int answer) {
    return answer ? "yes" : "no";
}

int main(void) {
    printf("Lonely letters\n");
    printf("  a trie keeps a phone's words as a tree with one letter in each node\n");
    printf("  for interview it needs nine nodes in a row, though there is nowhere else to go on the way\n");

    printf("\nA whole piece in one node\n");
    RadixTree words;
    create(&words);
    insert(&words, "interview");
    show("so keep the letters together until something branches off: ", &words);
    insert(&words, "internet");
    show("internet leaves that piece after inter, so the piece is cut there: ", &words);
    insert(&words, "interval");
    show("interval goes along one letter further, v: ", &words);
    insert(&words, "intern");
    show("intern ends in the middle of net, so that is cut as well: ", &words);
    printf("  %d words in %d nodes, where a trie would need %d\n", words.size, nodes(&words.root), trie_nodes(&words.root));

    printf("\nIs it a word?\n");
    printf("  contains internet: %s, through %d nodes: inter, n, et\n", yes_or_no(contains(&words, "internet")), pieces(&words, "internet"));
    printf("  contains inter: %s, it is a piece, but not a word\n", yes_or_no(contains(&words, "inter")));
    printf("  contains interest: %s, after inter, no piece starts with e\n", yes_or_no(contains(&words, "interest")));

    printf("\nWhat the phone suggests\n");
    show_suggestions("i, n, t, e, r, v", &words, "interv", 10);
    show_suggestions("i, n", &words, "in", 10);
    printf("  the letters typed may end in the middle of a piece; then the rest of the piece comes with them\n");

    printf("\nA word taken out\n");
    delete_word(&words, "interval");
    show("without interval nothing branches after v, so v and iew are one piece again: ", &words);
    delete_word(&words, "intern");
    show("without intern, n and et are too: ", &words);
    destroy(&words);

    printf("\nGood days and bad days\n");
    RadixTree many;
    create(&many);
    for (int i = 0; i < 1000; i++) {            /* made-up words that end in "ing", from aaaing to jjjing */
        char word[] = "aaaing";
        word[0] = (char) ('a' + i / 100);
        word[1] = (char) ('a' + i / 10 % 10);
        word[2] = (char) ('a' + i % 10);
        insert(&many, word);
    }
    printf("  among 1,000 words of six letters, finding one goes through %d nodes instead of 6\n", pieces(&many, "faaing"));
    printf("  contains, insert and delete: O(length of the word), since all its letters are still compared\n");
    printf("  best O(1), when no word starts with its first letter\n");
    printf("  call stack: one call for each piece and one for the end of the word, %d deep here\n", pieces(&many, "faaing") + 1);
    printf("  space: %d nodes, where a trie needs %d\n", nodes(&many.root), trie_nodes(&many.root));
    printf("  at worst it needs two nodes for each word, and never more, however long the words are\n");
    printf("  already in C: nothing; computers on the internet use such a tree to decide where to send data\n");
    destroy(&many);
    return 0;
}

/** Follows a spell-checker: is it a word, and if not, what could it have been? */
#include <stdio.h>

#include "costs.h"
#include "mixed.h"
#include "ternary_search_tree.h"

enum { N = 1000 };

/** Writes a node as (left letter>middle right), with a star when a word ends there. */
static void shape(const struct node *node) {
    if (node == NULL) {
        printf("-");
        return;
    }
    int alone = node->left == NULL && node->right == NULL;
    if (!alone) {
        printf("(");
        shape(node->left);
        printf(" ");
    }
    printf("%c%s", node->letter, node->word ? "*" : "");
    if (node->middle != NULL) {
        printf(">");
        shape(node->middle);
    }
    if (!alone) {
        printf(" ");
        shape(node->right);
        printf(")");
    }
}

static void show(const char *label, const TernarySearchTree *tree) {
    printf("  %s", label);
    shape(tree->root);
    printf("\n");
}

static int nodes(const struct node *node) {
    return node == NULL ? 0 : 1 + nodes(node->left) + nodes(node->middle) + nodes(node->right);
}

/** The letters a search compares: one in each node on its way. */
static int compared(const TernarySearchTree *tree, const char *word) {
    int n = 0;
    for (const struct node *node = tree->root; node != NULL && *word != '\0'; n++) {
        if (*word == node->letter) {
            node = node->middle;
            word++;
        } else {
            node = *word < node->letter ? node->left : node->right;
        }
    }
    return n;
}

static void print(const char *word, void *comma) {
    const char **before = comma;
    printf("%s%s", *before, word);
    *before = ", ";
}

static void show_matching(const char *label, const TernarySearchTree *tree, const char *pattern) {
    const char *comma = "";
    printf("%s%s fits ", label, pattern);
    matching(tree, pattern, print, &comma);
}

static const char *yes_or_no(int answer) {
    return answer ? "yes" : "no";
}

/** 1,000 made-up words that end in "ing", from aaaing to jjjing. */
static char WORDS[N][7];

static void costs(const char *what, const TernarySearchTree *tree) {
    static long letters[N];
    for (int i = 0; i < N; i++) {
        letters[i] = compared(tree, WORDS[i]);
    }
    print_costs(what, letters, N, "letters compared");
}

int main(void) {
    printf("A word list that must be small\n");
    printf("  a spell-checker needs a list of all words, and a trie finds any of them in a few steps\n");
    printf("  but each node of a trie has 26 places for the next letter, and nearly all are empty\n");

    printf("\nOne letter, three ways on\n");
    TernarySearchTree words;
    create(&words);
    insert(&words, "then");
    show("here a node has one letter; when it fits, go on in the middle: ", &words);
    insert(&words, "than");
    printf("  than fits up to e, where it needs an a: smaller, so to the left of e\n");
    show("as (left letter>middle right), with a star where a word ends: ", &words);
    insert(&words, "thin");
    insert(&words, "this");
    show("thin needs an i, to the right of e, and this an s, to the right of its n: ", &words);
    insert(&words, "she");
    insert(&words, "we");
    show("she and we: ", &words);

    printf("\nIs it a word?\n");
    printf("  contains this: %s, after comparing %d letters: t, h, e, i, n, s\n", yes_or_no(contains(&words, "this")), compared(&words, "this"));
    printf("  contains thus: %s, after %d, because nothing is to the right of i\n", yes_or_no(contains(&words, "thus")), compared(&words, "thus"));

    printf("\nWhat could it have been?\n");
    show_matching("  someone could not read a letter: ", &words, "th?n");
    show_matching("\n  ", &words, "thi?");
    show_matching("; ", &words, "??" "?");
    printf("\n  at a question mark the search goes all three ways, and otherwise only one\n");
    printf("  words that start with th, in order: ");
    const char *comma = "";
    starting_with(&words, "th", print, &comma);
    printf("\n");

    printf("\nA word taken out\n");
    delete_word(&words, "then");
    printf("  without then, a and i are joined, and %d nodes are left: ", nodes(words.root));
    shape(words.root);
    printf("\n");
    destroy(&words);

    printf("\nGood days and bad days\n");
    static int order[N];
    mixed_order(order, N);
    for (int i = 0; i < N; i++) {
        snprintf(WORDS[i], sizeof WORDS[i], "%c%c%cing", 'a' + i / 100, 'a' + i / 10 % 10, 'a' + i % 10);
    }
    TernarySearchTree mixed, sorted;
    create(&mixed);
    create(&sorted);
    for (int i = 0; i < N; i++) {
        insert(&mixed, WORDS[order[i]]);
        insert(&sorted, WORDS[i]);
    }
    costs("1,000 words that arrived in a mixed order", &mixed);
    costs("1,000 words that arrived from A to Z", &sorted);
    printf("  in order, each new letter goes to the right of the last, and the letters of one place make a line\n");
    printf("  contains, insert and delete: O(length + log n) on average; at worst O(length x letters in one place)\n");
    printf("  best O(1), when the first letter is already missing\n");
    printf("  call stack: one call for each letter compared, %d deep for the last word from A to Z\n", compared(&sorted, WORDS[N - 1]));
    printf("  space: %d nodes, as many as a trie, but of %zu bytes each instead of 216\n", nodes(sorted.root), sizeof(struct node));
    printf("  already in C: nothing\n");
    destroy(&mixed);
    destroy(&sorted);
    return 0;
}

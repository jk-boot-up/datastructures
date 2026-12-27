/** Follows a dictionary that is typed in from A to Z, the worst order there is for a plain search tree. */
#include <stdio.h>
#include <string.h>

#include "costs.h"
#include "mixed.h"
#include "red_black_tree.h"

/** A word and what it means: a type of our own, ordered by the word. */
typedef struct {
    const char *word;
    const char *meaning;
} Entry;

static int compare_entries(const void *a, const void *b) {
    return strcmp(((const Entry *) a)->word, ((const Entry *) b)->word);
}

static void print_entry(const void *key, void *comma) {
    const char **before = comma;
    const Entry *entry = key;
    printf("%s%s = %s", *before, entry->word, entry->meaning);
    *before = ", ";
}

static int compare_words(const void *a, const void *b) {
    return strcmp(a, b);
}

static void open_dictionary(RedBlackTree *tree) {
    create(tree, compare_words);
}

/** Writes each part of the tree in brackets, (left key right), with a star after a red key. */
static void shape(const struct node *node) {
    if (node == NULL) {
        printf("-");
        return;
    }
    const char *word = node->key, *star = node->red ? "*" : "";
    if (node->left == NULL && node->right == NULL) {
        printf("%s%s", word, star);
    } else {
        printf("(");
        shape(node->left);
        printf(" %s%s ", word, star);
        shape(node->right);
        printf(")");
    }
}

static void show(const char *label, const RedBlackTree *tree) {
    printf("  %s", label);
    shape(tree->root);
    printf("\n");
}

static int rows(const struct node *node) {
    if (node == NULL) {
        return 0;
    }
    int left = rows(node->left), right = rows(node->right);
    return 1 + (left > right ? left : right);
}

/** The black words on the way from the top to the first empty place; the rule says all ways have as many. */
static int blacks(const RedBlackTree *tree) {
    int n = 0;
    for (const struct node *node = tree->root; node != NULL; node = node->left) {
        n += !node->red;
    }
    return n;
}

/** The words a search looks at: those on the way to the word, or to the empty place where it would be. */
static int looks(const RedBlackTree *tree, const char *word) {
    int n = 0, c = 1;
    for (const struct node *node = tree->root; node != NULL && c != 0; node = c < 0 ? node->left : node->right) {
        n++;
        c = strcmp(word, node->key);
    }
    return n;
}

/** 1,000 made-up words, w000 to w999, which are in order. */
static char WORDS[1000][5];

static void costs(const char *what, const RedBlackTree *tree, int n) {
    static long looked[1000];
    for (int i = 0; i < n; i++) {
        looked[i] = looks(tree, WORDS[i]);
    }
    print_costs(what, looked, n, "words looked at");
}

int main(void) {
    printf("A dictionary typed in from A to Z\n");
    printf("  in a plain search tree, every new word would hang to the right of the last\n");
    printf("  the tree would be one long line, and the last word would take a look at every other\n");

    printf("\nTwo colours, two rules\n");
    printf("  every word is red or black\n");
    printf("  a red word never has a red word directly below it\n");
    printf("  every way down from the top passes the same number of black words\n");
    printf("  so one way can be at most twice as long as another: black, red, black, red beside black, black\n");

    printf("\nNew words come in red\n");
    RedBlackTree tree;
    open_dictionary(&tree);
    insert(&tree, "ant");
    insert(&tree, "bee");
    printf("  a red word does not change the number of black ones, so only the first rule can break\n");
    show("ant and bee, as (left, word, right), with a star for red: ", &tree);

    printf("\nTwo reds in a row: turn\n");
    insert(&tree, "cat");
    printf("  cat comes below bee, and both are red, so bee comes up and turns black\n");
    show("", &tree);

    printf("\nReds on both sides: change colours\n");
    insert(&tree, "dog");
    printf("  dog comes below cat, and both are red, but ant is red as well\n");
    show("ant and cat turn black, and nothing has to move: ", &tree);

    printf("\nThe next words\n");
    insert(&tree, "eel");
    show("eel: ", &tree);
    insert(&tree, "fox");
    show("fox: ", &tree);
    insert(&tree, "gnu");
    show("gnu: ", &tree);
    insert(&tree, "hen");
    show("hen: ", &tree);
    printf("  %d words in %d rows, with %d black words on every way down\n", tree.size, rows(tree.root), blacks(&tree));
    printf("  hen, the last word typed in, is found after looking at %d words\n", looks(&tree, "hen"));

    printf("\nWords taken out\n");
    delete_key(&tree, "hen");
    show("hen is red, so it just goes: ", &tree);
    delete_key(&tree, "ant");
    printf("  ant is black, so the ways through it are now one black short, and colours change to make up for it\n");
    show("", &tree);
    destroy(&tree);

    printf("\nAny key with an order\n");
    static const Entry ENTRIES[] = {{"oak", "a tree"}, {"elm", "another tree"}, {"ivy", "a climber"}};
    RedBlackTree entries;
    create(&entries, compare_entries);
    for (int i = 0; i < 3; i++) {
        insert(&entries, &ENTRIES[i]);
    }
    const char *comma = "";
    printf("  a tree of structs, ordered by the word: ");
    in_order(&entries, print_entry, &comma);
    printf("\n");
    destroy(&entries);

    printf("\nGood days and bad days\n");
    enum { N = 1000 };
    static int order[N];
    mixed_order(order, N);
    for (int i = 0; i < N; i++) {
        snprintf(WORDS[i], sizeof WORDS[i], "w%03d", i % N);
    }
    RedBlackTree mixed, sorted;
    open_dictionary(&mixed);
    open_dictionary(&sorted);
    for (int i = 0; i < N; i++) {
        insert(&mixed, WORDS[order[i]]);
        insert(&sorted, WORDS[i]);
    }
    costs("1,000 words that arrived in a mixed order", &mixed, N);
    costs("1,000 words that arrived from A to Z", &sorted, N);
    printf("  a plain search tree looks at 1,000 words to find the last of those\n");
    printf("  the price: at most two turns for each new word and three for each one taken out, each O(1)\n");
    printf("  contains, insert and delete: O(log n) on average and at worst; best O(1), when the first word is the one sought\n");
    printf("  call stack: %d calls deep to look for a word beyond the last one\n", looks(&sorted, "zebra") + 1);
    printf("  it cannot overflow: a million words never make more than 39 rows\n");
    printf("  space: O(n), two pointers and one colour for each word\n");
    printf("  already in C: nothing in the standard library\n");
    destroy(&mixed);
    destroy(&sorted);
    return 0;
}

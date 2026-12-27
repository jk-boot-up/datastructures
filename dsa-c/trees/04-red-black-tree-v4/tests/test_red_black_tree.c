/** Every behaviour the red-black tree must have, including its edge cases. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "red_black_tree.h"

enum { KEYS = 300 };
static char KEY[KEYS][4];           /* "000" to "299", which are in order */
static const char *LETTERS[] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p"};

static char text[4000];

static int compare_words(const void *a, const void *b) {
    return strcmp(a, b);
}

static void append(const void *key, void *context) {
    (void) context;
    strcat(text, key);
    strcat(text, " ");
}

static const char *keys_in_order(const RedBlackTree *tree) {
    text[0] = '\0';
    in_order(tree, append, NULL);
    return text;
}

static void append_shape(const struct node *node) {
    if (node == NULL) {
        strcat(text, "-");
        return;
    }
    int alone = node->left == NULL && node->right == NULL;
    if (!alone) {
        strcat(text, "(");
        append_shape(node->left);
        strcat(text, " ");
    }
    strcat(text, node->key);
    strcat(text, node->red ? "*" : "");
    if (!alone) {
        strcat(text, " ");
        append_shape(node->right);
        strcat(text, ")");
    }
}

static const char *shape(const RedBlackTree *tree) {
    text[0] = '\0';
    append_shape(tree->root);
    return text;
}

static void make(RedBlackTree *tree, const char *letters) {
    create(tree, compare_words);
    for (; *letters != '\0'; letters++) {
        CHECK_INT(insert(tree, LETTERS[*letters - 'a']), STATUS_OK);
    }
}

/** Checks both rules, and returns the number of black nodes on every way down. */
static int check(const struct node *node) {
    if (node == NULL) {
        return 0;
    }
    CHECK(!(node->red && node->left != NULL && node->left->red));
    CHECK(!(node->red && node->right != NULL && node->right->red));
    int left = check(node->left);
    CHECK_INT(check(node->right), left);
    return left + !node->red;
}

static void an_empty_tree_has_nothing(void) {
    RedBlackTree tree;
    make(&tree, "");
    CHECK(!contains(&tree, "a"));
    CHECK_INT(delete_key(&tree, "a"), STATUS_NOT_FOUND);
    CHECK_STR(keys_in_order(&tree), "");
    destroy(&tree);
}

static void the_four_ways_to_have_two_reds_all_end_the_same(void) {
    static const char *ORDERS[] = {"abc", "cba", "acb", "cab"};
    for (int i = 0; i < 4; i++) {
        RedBlackTree tree;
        make(&tree, ORDERS[i]);
        CHECK_STR(shape(&tree), "(a* b c*)");
        destroy(&tree);
    }
}

static void reds_on_both_sides_only_change_colour(void) {
    RedBlackTree tree;
    make(&tree, "abcd");
    CHECK_STR(shape(&tree), "(a b (- c d*))");
    destroy(&tree);
}

static void a_key_is_kept_once(void) {
    RedBlackTree tree;
    make(&tree, "bac");
    CHECK_INT(insert(&tree, "a"), STATUS_ALREADY_IN);
    CHECK_INT(tree.size, 3);
    CHECK_STR(keys_in_order(&tree), "a b c ");
    destroy(&tree);
}

static void every_key_can_be_deleted_from_every_tree_of_a_few_keys(void) {
    for (int n = 1; n <= 16; n++) {
        for (int gone = 0; gone < n; gone++) {
            for (int backwards = 0; backwards < 2; backwards++) {
                RedBlackTree tree;
                make(&tree, "");
                for (int i = 0; i < n; i++) {
                    insert(&tree, LETTERS[backwards ? n - 1 - i : i]);
                }
                CHECK_INT(delete_key(&tree, LETTERS[gone]), STATUS_OK);
                check(tree.root);
                CHECK_INT(tree.size, n - 1);
                destroy(&tree);
            }
        }
    }
}

static void it_agrees_with_a_plain_table_and_keeps_the_rules_on_random_work(void) {
    int in[KEYS] = {0}, size = 0;
    static char expected[4000];
    RedBlackTree tree;
    make(&tree, "");
    srand(67);
    for (int i = 0; i < 8000; i++) {
        int k = rand() % KEYS;
        if (rand() % 2 == 0) {
            CHECK_INT(insert(&tree, KEY[k]), in[k] ? STATUS_ALREADY_IN : STATUS_OK);
            size += !in[k];
            in[k] = 1;
        } else {
            CHECK_INT(delete_key(&tree, KEY[k]), in[k] ? STATUS_OK : STATUS_NOT_FOUND);
            size -= in[k];
            in[k] = 0;
        }
        int probe = rand() % KEYS;
        CHECK_INT(contains(&tree, KEY[probe]), in[probe]);
        CHECK_INT(tree.size, size);
        CHECK(tree.root == NULL || !tree.root->red);
        if (i % 20 == 0) {
            check(tree.root);
            expected[0] = '\0';
            for (int j = 0; j < KEYS; j++) {
                if (in[j]) {
                    strcat(expected, KEY[j]);
                    strcat(expected, " ");
                }
            }
            CHECK_STR(keys_in_order(&tree), expected);
        }
    }
    destroy(&tree);
}

void run_tests(void) {
    for (int i = 0; i < KEYS; i++) {
        snprintf(KEY[i], sizeof KEY[i], "%03d", i % KEYS);
    }
    RUN(an_empty_tree_has_nothing);
    RUN(the_four_ways_to_have_two_reds_all_end_the_same);
    RUN(reds_on_both_sides_only_change_colour);
    RUN(a_key_is_kept_once);
    RUN(every_key_can_be_deleted_from_every_tree_of_a_few_keys);
    RUN(it_agrees_with_a_plain_table_and_keeps_the_rules_on_random_work);
}

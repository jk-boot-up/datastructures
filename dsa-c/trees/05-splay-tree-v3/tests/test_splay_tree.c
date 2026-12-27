/** Every behaviour the splay tree must have, including its edge cases. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "splay_tree.h"

enum { KEYS = 300 };
static char KEY[KEYS][4];           /* "000" to "299", which are in order */
static const char *LETTERS[] = {"a", "b", "c", "d", "e", "f", "g"};

static char text[4000];

static int compare_names(const void *a, const void *b) {
    return strcmp(a, b);
}

static void append(const void *key, void *context) {
    (void) context;
    strcat(text, key);
    strcat(text, " ");
}

static const char *keys_in_order(SplayTree *tree) {
    text[0] = '\0';
    in_order(tree, append, NULL);
    return text;
}

static void append_shape(const struct node *node) {
    if (node == NULL) {
        strcat(text, "-");
    } else if (node->left == NULL && node->right == NULL) {
        strcat(text, node->key);
    } else {
        strcat(text, "(");
        append_shape(node->left);
        strcat(text, " ");
        strcat(text, node->key);
        strcat(text, " ");
        append_shape(node->right);
        strcat(text, ")");
    }
}

static const char *shape(const SplayTree *tree) {
    text[0] = '\0';
    append_shape(tree->root);
    return text;
}

static void make(SplayTree *tree, const char *letters) {
    create(tree, compare_names);
    for (; *letters != '\0'; letters++) {
        CHECK_INT(insert(tree, LETTERS[*letters - 'a']), STATUS_OK);
    }
}

static void an_empty_tree_has_nothing(void) {
    SplayTree tree;
    make(&tree, "");
    CHECK(!contains(&tree, "a"));
    CHECK_INT(delete_key(&tree, "a"), STATUS_NOT_FOUND);
    CHECK_STR(keys_in_order(&tree), "");
    destroy(&tree);
}

static void the_key_sought_comes_to_the_top(void) {
    SplayTree tree;
    make(&tree, "abcdefg");
    for (const char *c = "dagcbfe"; *c != '\0'; c++) {
        CHECK(contains(&tree, LETTERS[*c - 'a']));
        CHECK_STR(tree.root->key, LETTERS[*c - 'a']);
        CHECK_STR(keys_in_order(&tree), "a b c d e f g ");
    }
    destroy(&tree);
}

static void two_turns_the_same_way_start_at_the_top(void) {
    SplayTree tree;
    make(&tree, "abc");
    CHECK_STR(shape(&tree), "((a b -) c -)");
    contains(&tree, "a");
    CHECK_STR(shape(&tree), "(- a (- b c))");
    destroy(&tree);
}

static void a_neighbour_comes_up_when_the_key_is_not_there(void) {
    SplayTree tree;
    make(&tree, "aceg");
    CHECK(!contains(&tree, "d"));
    CHECK(strcmp(tree.root->key, "c") == 0 || strcmp(tree.root->key, "e") == 0);
    CHECK(!contains(&tree, "z"));
    CHECK_STR(tree.root->key, "g");
    destroy(&tree);
}

static void keys_can_be_deleted_from_the_ends_and_the_middle(void) {
    SplayTree tree;
    make(&tree, "abcde");
    CHECK_INT(insert(&tree, "c"), STATUS_ALREADY_IN);
    CHECK_INT(tree.size, 5);
    CHECK_INT(delete_key(&tree, "a"), STATUS_OK);
    CHECK_INT(delete_key(&tree, "e"), STATUS_OK);
    CHECK_INT(delete_key(&tree, "c"), STATUS_OK);
    CHECK_INT(delete_key(&tree, "c"), STATUS_NOT_FOUND);
    CHECK_STR(keys_in_order(&tree), "b d ");
    CHECK_INT(delete_key(&tree, "d"), STATUS_OK);
    CHECK_INT(delete_key(&tree, "b"), STATUS_OK);
    CHECK(tree.root == NULL);
    CHECK_INT(tree.size, 0);
    destroy(&tree);
}

static void it_agrees_with_a_plain_table_on_random_work(void) {
    int in[KEYS] = {0}, size = 0;
    static char expected[4000];
    SplayTree tree;
    make(&tree, "");
    srand(71);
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
        if (i % 50 == 0) {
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
    RUN(the_key_sought_comes_to_the_top);
    RUN(two_turns_the_same_way_start_at_the_top);
    RUN(a_neighbour_comes_up_when_the_key_is_not_there);
    RUN(keys_can_be_deleted_from_the_ends_and_the_middle);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}

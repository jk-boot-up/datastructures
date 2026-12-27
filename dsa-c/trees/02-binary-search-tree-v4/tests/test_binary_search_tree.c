/** Every behaviour the binary search tree must have, including its edge cases. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "binary_search_tree.h"
#include "check.h"

enum { KEYS = 200 };
static int NUMBER[KEYS];
#define KEY(n) (&NUMBER[n])

static int number_of(const void *key) {
    return *(const int *) key;
}

static int compare_int(const void *a, const void *b) {
    return number_of(a) - number_of(b);
}

static char text[2000];

static void append(const void *key, void *context) {
    (void) context;
    sprintf(text + strlen(text), "%d ", number_of(key));
}

static const char *keys_in_order(const BinarySearchTree *tree) {
    text[0] = '\0';
    in_order(tree, append, NULL);
    return text;
}

static void append_shape(const struct node *node) {
    if (node == NULL) {
        strcat(text, "-");
    } else if (node->left == NULL && node->right == NULL) {
        sprintf(text + strlen(text), "%d", number_of(node->key));
    } else {
        strcat(text, "(");
        append_shape(node->left);
        sprintf(text + strlen(text), " %d ", number_of(node->key));
        append_shape(node->right);
        strcat(text, ")");
    }
}

static const char *shape(const BinarySearchTree *tree) {
    text[0] = '\0';
    append_shape(tree->root);
    return text;
}

static void make(BinarySearchTree *tree, const int *keys, int n) {
    create(tree, compare_int);
    for (int i = 0; i < n; i++) {
        CHECK_INT(insert(tree, KEY(keys[i])), STATUS_OK);
    }
}

static void an_empty_tree_has_nothing(void) {
    BinarySearchTree tree;
    const void *key;
    make(&tree, NULL, 0);
    CHECK(!contains(&tree, KEY(1)));
    CHECK_INT(delete_key(&tree, KEY(1)), STATUS_NOT_FOUND);
    CHECK_INT(min_key(&tree, &key), STATUS_NOT_FOUND);
    CHECK_INT(max_key(&tree, &key), STATUS_NOT_FOUND);
    CHECK_STR(keys_in_order(&tree), "");
    destroy(&tree);
}

static void smaller_goes_left_and_larger_right(void) {
    BinarySearchTree tree;
    const void *key;
    make(&tree, (const int[]) {5, 2, 8, 1, 3}, 5);
    CHECK_STR(shape(&tree), "((1 2 3) 5 8)");
    CHECK_STR(keys_in_order(&tree), "1 2 3 5 8 ");
    CHECK_STR(shape(&tree), "((1 2 3) 5 8)");           /* the walk left the tree as it was */
    CHECK_INT(min_key(&tree, &key), STATUS_OK);
    CHECK_INT(number_of(key), 1);
    CHECK_INT(max_key(&tree, &key), STATUS_OK);
    CHECK_INT(number_of(key), 8);
    CHECK_INT(insert(&tree, KEY(3)), STATUS_ALREADY_IN);
    CHECK_INT(tree.size, 5);
    destroy(&tree);
}

static void a_node_with_none_one_or_two_sides_can_be_deleted(void) {
    BinarySearchTree tree;
    make(&tree, (const int[]) {5, 2, 8, 3, 7, 9}, 6);
    CHECK_INT(delete_key(&tree, KEY(9)), STATUS_OK);
    CHECK_STR(shape(&tree), "((- 2 3) 5 (7 8 -))");
    CHECK_INT(delete_key(&tree, KEY(2)), STATUS_OK);
    CHECK_STR(shape(&tree), "(3 5 (7 8 -))");
    CHECK_INT(delete_key(&tree, KEY(5)), STATUS_OK);
    CHECK_STR(shape(&tree), "(3 7 8)");
    delete_key(&tree, KEY(7));
    delete_key(&tree, KEY(8));
    delete_key(&tree, KEY(3));
    CHECK(tree.root == NULL);
    CHECK_INT(tree.size, 0);
    destroy(&tree);
}

static void it_agrees_with_a_plain_table_on_random_work(void) {
    int in[KEYS] = {0}, size = 0;
    static char expected[2000];
    BinarySearchTree tree;
    make(&tree, NULL, 0);
    srand(59);
    for (int i = 0; i < 8000; i++) {
        int k = rand() % KEYS;
        if (rand() % 2 == 0) {
            CHECK_INT(insert(&tree, KEY(k)), in[k] ? STATUS_ALREADY_IN : STATUS_OK);
            size += !in[k];
            in[k] = 1;
        } else {
            CHECK_INT(delete_key(&tree, KEY(k)), in[k] ? STATUS_OK : STATUS_NOT_FOUND);
            size -= in[k];
            in[k] = 0;
        }
        int probe = rand() % KEYS;
        CHECK_INT(contains(&tree, KEY(probe)), in[probe]);
        CHECK_INT(tree.size, size);
        if (i % 50 == 0) {
            expected[0] = '\0';
            for (int j = 0; j < KEYS; j++) {
                if (in[j]) {
                    sprintf(expected + strlen(expected), "%d ", j);
                }
            }
            CHECK_STR(keys_in_order(&tree), expected);
        }
    }
    destroy(&tree);
}

void run_tests(void) {
    for (int i = 0; i < KEYS; i++) {
        NUMBER[i] = i;
    }
    RUN(an_empty_tree_has_nothing);
    RUN(smaller_goes_left_and_larger_right);
    RUN(a_node_with_none_one_or_two_sides_can_be_deleted);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}

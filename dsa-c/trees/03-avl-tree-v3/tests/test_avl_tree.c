/** Every behaviour the AVL tree must have, including its edge cases. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "avl_tree.h"
#include "check.h"

enum { KEYS = 300, MANY = 20000 };
static int NUMBER[MANY];
#define KEY(n) (&NUMBER[n])

static int number_of(const void *key) {
    return *(const int *) key;
}

static int compare_int(const void *a, const void *b) {
    return number_of(a) - number_of(b);
}

static char text[4000];

static void append(const void *key, void *context) {
    (void) context;
    sprintf(text + strlen(text), "%d ", number_of(key));
}

static const char *keys_in_order(const AvlTree *tree) {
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

static const char *shape(const AvlTree *tree) {
    text[0] = '\0';
    append_shape(tree->root);
    return text;
}

static void make(AvlTree *tree, const int *keys, int n) {
    create(tree, compare_int);
    for (int i = 0; i < n; i++) {
        CHECK_INT(insert(tree, KEY(keys[i])), STATUS_OK);
    }
}

/** Checks every height and every balance, and returns the number of rows. */
static int check(const struct node *node) {
    if (node == NULL) {
        return 0;
    }
    int left = check(node->left), right = check(node->right);
    CHECK(abs(left - right) <= 1);
    CHECK_INT(node->height, 1 + (left > right ? left : right));
    return node->height;
}

static void an_empty_tree_has_nothing(void) {
    AvlTree tree;
    make(&tree, NULL, 0);
    CHECK(!contains(&tree, KEY(1)));
    CHECK_INT(delete_key(&tree, KEY(1)), STATUS_NOT_FOUND);
    CHECK_STR(keys_in_order(&tree), "");
    CHECK_INT(height(&tree), 0);
    destroy(&tree);
}

static void the_four_ways_to_become_uneven_all_end_the_same(void) {
    static const int ORDERS[4][3] = {{1, 2, 3}, {3, 2, 1}, {1, 3, 2}, {3, 1, 2}};
    for (int i = 0; i < 4; i++) {
        AvlTree tree;
        make(&tree, ORDERS[i], 3);
        CHECK_STR(shape(&tree), "(1 2 3)");
        destroy(&tree);
    }
}

static void a_key_is_kept_once(void) {
    AvlTree tree;
    make(&tree, (const int[]) {5, 2, 8}, 3);
    CHECK_INT(insert(&tree, KEY(2)), STATUS_ALREADY_IN);
    CHECK_INT(tree.size, 3);
    CHECK_STR(keys_in_order(&tree), "2 5 8 ");
    destroy(&tree);
}

static void deleting_can_turn_the_path_too(void) {
    AvlTree tree;
    make(&tree, (const int[]) {4, 2, 6, 5, 7}, 5);
    CHECK_INT(delete_key(&tree, KEY(2)), STATUS_OK);
    CHECK_STR(shape(&tree), "((- 4 5) 6 7)");
    CHECK_INT(delete_key(&tree, KEY(6)), STATUS_OK);
    check(tree.root);
    CHECK_STR(keys_in_order(&tree), "4 5 7 ");
    destroy(&tree);
}

static void sorted_keys_make_a_low_tree(void) {
    AvlTree tree;
    make(&tree, NULL, 0);
    for (int i = 0; i < MANY; i++) {
        insert(&tree, KEY(i));
    }
    CHECK_INT(check(tree.root), 15);
    destroy(&tree);
}

static void it_agrees_with_a_plain_table_and_stays_even_on_random_work(void) {
    int in[KEYS] = {0}, size = 0;
    static char expected[4000];
    AvlTree tree;
    make(&tree, NULL, 0);
    srand(61);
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
        if (i % 20 == 0) {
            check(tree.root);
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
    for (int i = 0; i < MANY; i++) {
        NUMBER[i] = i;
    }
    RUN(an_empty_tree_has_nothing);
    RUN(the_four_ways_to_become_uneven_all_end_the_same);
    RUN(a_key_is_kept_once);
    RUN(deleting_can_turn_the_path_too);
    RUN(sorted_keys_make_a_low_tree);
    RUN(it_agrees_with_a_plain_table_and_stays_even_on_random_work);
}

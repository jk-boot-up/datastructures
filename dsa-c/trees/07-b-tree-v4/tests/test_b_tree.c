/** Every behaviour the B-tree must have, including its edge cases. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "b_tree.h"
#include "check.h"

enum { KEYS = 300 };
static int NUMBER[KEYS];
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

static const char *keys_in_order(const BTree *tree) {
    text[0] = '\0';
    in_order(tree, append, NULL);
    return text;
}

static void append_shape(const struct node *node) {
    strcat(text, "(");
    for (int i = 0; i <= node->count; i++) {
        if (node->below != NULL) {
            append_shape(node->below[i]);
        }
        if (i < node->count) {
            sprintf(text + strlen(text), " %d ", number_of(node->keys[i]));
        }
    }
    strcat(text, ")");
}

static const char *shape(const BTree *tree) {
    text[0] = '\0';
    append_shape(tree->root);
    return text;
}

/** A tree with the keys 1 to n, inserted in order. */
static void make(BTree *tree, int most, int n) {
    CHECK_INT(create(tree, most, compare_int), STATUS_OK);
    for (int i = 1; i <= n; i++) {
        CHECK_INT(insert(tree, KEY(i)), STATUS_OK);
    }
}

/** Checks how full each node is and that the lowest nodes are all in one row, and returns the number of rows. */
static int check(const struct node *node, int fewest, int top) {
    CHECK(top || node->count >= fewest);
    if (node->below == NULL) {
        return 1;
    }
    int rows = check(node->below[0], fewest, 0);
    for (int i = 1; i <= node->count; i++) {
        CHECK_INT(check(node->below[i], fewest, 0), rows);
    }
    return rows + 1;
}

static void an_empty_tree_has_nothing(void) {
    BTree tree;
    make(&tree, 3, 0);
    CHECK(!contains(&tree, KEY(1)));
    CHECK_INT(delete_key(&tree, KEY(1)), STATUS_NOT_FOUND);
    CHECK_STR(keys_in_order(&tree), "");
    CHECK_INT(height(&tree), 1);
    destroy(&tree);
}

static void a_node_holds_an_odd_number_of_keys(void) {
    BTree tree;
    CHECK_INT(create(&tree, 1, compare_int), STATUS_BAD_SIZE);
    CHECK_INT(create(&tree, 4, compare_int), STATUS_BAD_SIZE);
}

static void the_middle_key_of_a_full_node_goes_up(void) {
    BTree tree;
    make(&tree, 3, 4);
    CHECK_STR(shape(&tree), "(( 1 ) 2 ( 3  4 ))");
    CHECK_STR(keys_in_order(&tree), "1 2 3 4 ");
    destroy(&tree);
}

static void a_key_is_kept_once_even_when_a_split_moves_it(void) {
    BTree tree;
    make(&tree, 3, 3);
    CHECK_INT(insert(&tree, KEY(2)), STATUS_ALREADY_IN);
    CHECK_INT(insert(&tree, KEY(1)), STATUS_ALREADY_IN);
    CHECK_INT(tree.size, 3);
    CHECK_STR(keys_in_order(&tree), "1 2 3 ");
    destroy(&tree);
}

static void a_neighbour_lends_a_key(void) {
    BTree tree;
    make(&tree, 3, 4);
    CHECK_INT(delete_key(&tree, KEY(1)), STATUS_OK);
    CHECK_STR(shape(&tree), "(( 2 ) 3 ( 4 ))");
    CHECK_INT(delete_key(&tree, KEY(4)), STATUS_OK);
    CHECK_STR(shape(&tree), "( 2  3 )");
    destroy(&tree);
}

static void it_agrees_with_a_plain_table_for_nodes_of_every_size(void) {
    static char expected[4000];
    srand(79);
    for (int most = 3; most <= 11; most += 2) {
        int in[KEYS] = {0}, size = 0;
        BTree tree;
        make(&tree, most, 0);
        for (int i = 0; i < 4000; i++) {
            int k = rand() % KEYS;
            if (rand() % 100 < (i / 1000 % 2 == 0 ? 70 : 30)) {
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
                CHECK_INT(check(tree.root, most / 2, 1), height(&tree));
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
}

void run_tests(void) {
    for (int i = 0; i < KEYS; i++) {
        NUMBER[i] = i;
    }
    RUN(an_empty_tree_has_nothing);
    RUN(a_node_holds_an_odd_number_of_keys);
    RUN(the_middle_key_of_a_full_node_goes_up);
    RUN(a_key_is_kept_once_even_when_a_split_moves_it);
    RUN(a_neighbour_lends_a_key);
    RUN(it_agrees_with_a_plain_table_for_nodes_of_every_size);
}

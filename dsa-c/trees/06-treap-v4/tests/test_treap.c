/** Every behaviour the treap must have, including its edge cases. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "treap.h"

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

static const char *keys_in_order(Treap *tree) {
    text[0] = '\0';
    in_order(tree, append, NULL);
    return text;
}

static void append_shape(const struct node *node) {
    if (node == NULL) {
        strcat(text, "-");
    } else if (node->left == NULL && node->right == NULL) {
        sprintf(text + strlen(text), "%d:%d", number_of(node->key), node->draw);
    } else {
        strcat(text, "(");
        append_shape(node->left);
        sprintf(text + strlen(text), " %d:%d ", number_of(node->key), node->draw);
        append_shape(node->right);
        strcat(text, ")");
    }
}

static const char *shape(const Treap *tree) {
    text[0] = '\0';
    append_shape(tree->root);
    return text;
}

static void make(Treap *tree) {
    create(tree, compare_int);
}

/** Checks that no node has a higher number below it, and returns the number of rows. */
static int check(const struct node *node) {
    if (node == NULL) {
        return 0;
    }
    CHECK(node->left == NULL || node->left->draw <= node->draw);
    CHECK(node->right == NULL || node->right->draw <= node->draw);
    int left = check(node->left), right = check(node->right);
    return 1 + (left > right ? left : right);
}

static void an_empty_treap_has_nothing(void) {
    Treap tree;
    make(&tree);
    CHECK(!contains(&tree, KEY(1)));
    CHECK_INT(delete_key(&tree, KEY(1)), STATUS_NOT_FOUND);
    CHECK_STR(keys_in_order(&tree), "");
    destroy(&tree);
}

static void the_highest_draw_is_at_the_top(void) {
    Treap tree;
    make(&tree);
    CHECK_INT(insert_with_draw(&tree, KEY(1), 5), STATUS_OK);
    CHECK_INT(insert_with_draw(&tree, KEY(2), 9), STATUS_OK);
    CHECK_INT(insert_with_draw(&tree, KEY(3), 7), STATUS_OK);
    CHECK_STR(shape(&tree), "(1:5 2:9 3:7)");
    destroy(&tree);
}

static void the_shape_depends_on_the_draws_and_not_on_the_order(void) {
    static const int DRAWS[] = {31, 41, 59, 26, 53, 58, 97, 93};
    char first[200] = "";
    for (int step = 1; step < 8; step += 2) {   /* four different orders of the same eight keys */
        Treap tree;
        make(&tree);
        for (int i = 0; i < 8; i++) {
            insert_with_draw(&tree, KEY(i * step % 8), DRAWS[i * step % 8]);
        }
        if (step == 1) {
            strcpy(first, shape(&tree));
        }
        CHECK_STR(shape(&tree), first);
        destroy(&tree);
    }
}

static void a_key_is_kept_once(void) {
    Treap tree;
    make(&tree);
    CHECK_INT(insert_with_draw(&tree, KEY(2), 5), STATUS_OK);
    CHECK_INT(insert_with_draw(&tree, KEY(2), 9), STATUS_ALREADY_IN);
    CHECK_INT(insert(&tree, KEY(2)), STATUS_ALREADY_IN);
    CHECK_INT(tree.size, 1);
    CHECK_STR(shape(&tree), "2:5");
    destroy(&tree);
}

static void deleting_merges_the_two_sides(void) {
    Treap tree;
    make(&tree);
    insert_with_draw(&tree, KEY(1), 7);
    insert_with_draw(&tree, KEY(2), 3);
    insert_with_draw(&tree, KEY(3), 9);
    insert_with_draw(&tree, KEY(4), 1);
    insert_with_draw(&tree, KEY(5), 8);
    CHECK_INT(delete_key(&tree, KEY(3)), STATUS_OK);
    CHECK_STR(shape(&tree), "((- 1:7 (- 2:3 4:1)) 5:8 -)");
    CHECK_INT(delete_key(&tree, KEY(3)), STATUS_NOT_FOUND);
    CHECK_INT(tree.size, 4);
    destroy(&tree);
}

static void sorted_keys_make_a_low_tree(void) {
    Treap tree;
    make(&tree);
    for (int i = 0; i < MANY; i++) {
        insert(&tree, KEY(i));
    }
    CHECK(check(tree.root) < 50);
    destroy(&tree);
}

static void it_agrees_with_a_plain_table_on_random_work(void) {
    int in[KEYS] = {0}, size = 0;
    static char expected[4000];
    Treap tree;
    make(&tree);
    srand(73);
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
    RUN(an_empty_treap_has_nothing);
    RUN(the_highest_draw_is_at_the_top);
    RUN(the_shape_depends_on_the_draws_and_not_on_the_order);
    RUN(a_key_is_kept_once);
    RUN(deleting_merges_the_two_sides);
    RUN(sorted_keys_make_a_low_tree);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}

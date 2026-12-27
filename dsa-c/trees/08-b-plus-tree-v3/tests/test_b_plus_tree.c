/** Every behaviour the B+ tree must have, including its edge cases. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "b_plus_tree.h"
#include "check.h"

enum { KEYS = 400 };
static const char *VALUES[] = {"a", "b", "c", "d", "e", "f", "g"};
static int NUMBER[KEYS];
#define KEY(n) (&NUMBER[n])

static int number_of(const void *key) {
    return *(const int *) key;
}

static int compare_int(const void *a, const void *b) {
    return number_of(a) - number_of(b);
}

static char text[4000];

static void append(const void *key, const void *value, void *context) {
    (void) context;
    sprintf(text + strlen(text), "%d%s ", number_of(key), (const char *) value);
}

static const char *entries(const BPlusTree *tree, int from, int to) {
    text[0] = '\0';
    range(tree, KEY(from), KEY(to), append, NULL);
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

static const char *shape(const BPlusTree *tree) {
    text[0] = '\0';
    append_shape(tree->root);
    return text;
}

static void make(BPlusTree *tree, int most) {
    CHECK_INT(create(tree, most, compare_int), STATUS_OK);
}

/** Checks how full each page is and that the lowest pages are all in one row, and returns the number of rows. */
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
    BPlusTree tree;
    const void *value;
    make(&tree, 3);
    CHECK_INT(get(&tree, KEY(1), &value), STATUS_NOT_FOUND);
    CHECK_INT(delete_key(&tree, KEY(1)), STATUS_NOT_FOUND);
    CHECK_STR(entries(&tree, 0, 100), "");
    CHECK_INT(height(&tree), 1);
    destroy(&tree);
}

static void a_page_holds_an_odd_number_of_keys(void) {
    BPlusTree tree;
    CHECK_INT(create(&tree, 1, compare_int), STATUS_BAD_SIZE);
    CHECK_INT(create(&tree, 4, compare_int), STATUS_BAD_SIZE);
}

static void a_split_copies_a_key_up_and_keeps_the_entry_below(void) {
    BPlusTree tree;
    const void *value;
    make(&tree, 3);
    for (int i = 1; i <= 4; i++) {
        CHECK_INT(put(&tree, KEY(i), "a"), STATUS_OK);
    }
    CHECK_STR(shape(&tree), "(( 1 ) 2 ( 2  3  4 ))");
    CHECK_INT(get(&tree, KEY(2), &value), STATUS_OK);
    destroy(&tree);
}

static void putting_a_key_again_replaces_its_value(void) {
    BPlusTree tree;
    const void *value = NULL;
    make(&tree, 3);
    put(&tree, KEY(2), "old");
    put(&tree, KEY(2), "new");
    CHECK_INT(get(&tree, KEY(2), &value), STATUS_OK);
    CHECK_STR(value, "new");
    CHECK_INT(tree.size, 1);
    destroy(&tree);
}

static void a_range_includes_both_ends_and_need_not_start_at_a_key(void) {
    BPlusTree tree;
    make(&tree, 3);
    for (int i = 10; i <= 50; i += 10) {
        put(&tree, KEY(i), "v");
    }
    CHECK_STR(entries(&tree, 20, 40), "20v 30v 40v ");
    CHECK_STR(entries(&tree, 11, 39), "20v 30v ");
    CHECK_STR(entries(&tree, 51, 99), "");
    CHECK_STR(entries(&tree, 21, 29), "");
    CHECK_STR(entries(&tree, 40, 20), "");
    destroy(&tree);
}

static void it_agrees_with_a_plain_table_for_pages_of_every_size(void) {
    static char expected[4000];
    srand(83);
    for (int most = 3; most <= 11; most += 2) {
        const char *in[KEYS] = {0};
        int size = 0;
        BPlusTree tree;
        make(&tree, most);
        for (int i = 0; i < 4000; i++) {
            int k = rand() % 300;
            if (rand() % 100 < (i / 1000 % 2 == 0 ? 70 : 30)) {
                CHECK_INT(put(&tree, KEY(k), VALUES[i % 7]), STATUS_OK);
                size += in[k] == NULL;
                in[k] = VALUES[i % 7];
            } else {
                CHECK_INT(delete_key(&tree, KEY(k)), in[k] != NULL ? STATUS_OK : STATUS_NOT_FOUND);
                size -= in[k] != NULL;
                in[k] = NULL;
            }
            int probe = rand() % 300;
            const void *value = NULL;
            CHECK_INT(get(&tree, KEY(probe), &value), in[probe] != NULL ? STATUS_OK : STATUS_NOT_FOUND);
            CHECK(value == in[probe]);
            CHECK_INT(tree.size, size);
            if (i % 20 == 0) {
                CHECK_INT(check(tree.root, most / 2, 1), height(&tree));
                int to = probe + rand() % 100;
                expected[0] = '\0';
                for (int j = probe; j <= to; j++) {
                    if (in[j] != NULL) {
                        sprintf(expected + strlen(expected), "%d%s ", j, in[j]);
                    }
                }
                CHECK_STR(entries(&tree, probe, to), expected);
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
    RUN(a_page_holds_an_odd_number_of_keys);
    RUN(a_split_copies_a_key_up_and_keeps_the_entry_below);
    RUN(putting_a_key_again_replaces_its_value);
    RUN(a_range_includes_both_ends_and_need_not_start_at_a_key);
    RUN(it_agrees_with_a_plain_table_for_pages_of_every_size);
}

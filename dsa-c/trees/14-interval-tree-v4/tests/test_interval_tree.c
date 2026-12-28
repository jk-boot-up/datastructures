/** Every behaviour the interval tree must have, including its edge cases. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "interval_tree.h"

enum { HOURS = 12 };

static const int KEYS[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

static const void *key(int k) {
    return &KEYS[k];
}

static int number(const void *k) {
    return *(const int *) k;
}

static char text[2000];

static void append(const void *start, const void *end, void *context) {
    char *out = context;
    size_t length = strlen(out);
    snprintf(out + length, sizeof text - length, "%d-%d ", number(start), number(end));
}

static const char *found(const IntervalTree *tree, int start, int end) {
    text[0] = '\0';
    clashes(tree, key(start), key(end), append, text);
    return text;
}

static Status put(IntervalTree *tree, int start, int end) {
    return insert(tree, key(start), key(end));
}

static Status take(IntervalTree *tree, int start, int end) {
    return delete_interval(tree, key(start), key(end));
}

static int larger(int a, int b) {
    return a > b ? a : b;
}

/** Checks the latest ends and the order of the starts. Returns the number of nodes. */
static int check(const struct node *node, int from, int to) {
    if (node == NULL) {
        return 0;
    }
    int start = number(node->start), latest = number(node->end);
    CHECK(from <= start && start <= to);
    latest = node->left == NULL ? latest : larger(latest, number(node->left->latest));
    latest = node->right == NULL ? latest : larger(latest, number(node->right->latest));
    CHECK_INT(number(node->latest), latest);
    return 1 + check(node->left, from, start) + check(node->right, start, to);
}

static void an_empty_calendar_is_free(void) {
    IntervalTree tree;
    create(&tree, compare_int);
    CHECK(any_clash(&tree, key(1), key(2)) == NULL);
    CHECK_STR(found(&tree, 1, 2), "");
    CHECK_INT(take(&tree, 1, 2), STATUS_NOT_FOUND);
    CHECK_INT(tree.size, 0);
    destroy(&tree);
}

static void an_interval_must_start_before_it_ends(void) {
    IntervalTree tree;
    create(&tree, compare_int);
    CHECK_INT(put(&tree, 2, 2), STATUS_BAD_INTERVAL);
    CHECK_INT(put(&tree, 3, 2), STATUS_BAD_INTERVAL);
    CHECK_INT(tree.size, 0);
    destroy(&tree);
}

static void touching_is_not_clashing(void) {
    IntervalTree tree;
    create(&tree, compare_int);
    CHECK_INT(put(&tree, 5, 7), STATUS_OK);
    CHECK(any_clash(&tree, key(3), key(5)) == NULL);
    CHECK(any_clash(&tree, key(7), key(9)) == NULL);
    CHECK(any_clash(&tree, key(6), key(7)) != NULL);
    CHECK(any_clash(&tree, key(1), key(9)) != NULL);
    destroy(&tree);
}

static void the_same_start_may_have_several_ends(void) {
    IntervalTree tree;
    create(&tree, compare_int);
    CHECK_INT(put(&tree, 5, 7), STATUS_OK);
    CHECK_INT(put(&tree, 5, 6), STATUS_OK);
    CHECK_INT(put(&tree, 5, 9), STATUS_OK);
    CHECK_INT(put(&tree, 5, 6), STATUS_ALREADY_IN);
    CHECK_STR(found(&tree, 5, 6), "5-6 5-7 5-9 ");
    CHECK_STR(found(&tree, 8, 10), "5-9 ");
    CHECK_INT(take(&tree, 5, 7), STATUS_OK);
    CHECK_INT(take(&tree, 5, 7), STATUS_NOT_FOUND);
    CHECK_STR(found(&tree, 1, 10), "5-6 5-9 ");
    destroy(&tree);
}

static void it_agrees_with_a_plain_table_on_random_work(void) {
    static int in[HOURS][HOURS + 1];
    static char expected[sizeof text];
    IntervalTree tree;
    create(&tree, compare_int);
    int size = 0;
    srand(109);
    for (int round = 0; round < 10000; round++) {
        int start = rand() % HOURS;
        int end = start + 1 + rand() % (HOURS - start);
        int was_in = in[start][end];
        if (rand() % 3 == 0) {
            CHECK_INT(put(&tree, start, end), was_in ? STATUS_ALREADY_IN : STATUS_OK);
            size += !was_in;
            in[start][end] = 1;
        } else {
            CHECK_INT(take(&tree, start, end), was_in ? STATUS_OK : STATUS_NOT_FOUND);
            size -= was_in;
            in[start][end] = 0;
        }
        CHECK_INT(tree.size, size);
        CHECK_INT(check(tree.root, 0, HOURS), size);
        int from = rand() % HOURS;
        int to = from + 1 + rand() % (HOURS - from);
        expected[0] = '\0';
        for (int s = 0; s < to; s++) {
            for (int e = from + 1; e <= HOURS; e++) {
                if (in[s][e]) {
                    append(key(s), key(e), expected);
                }
            }
        }
        CHECK_STR(found(&tree, from, to), expected);
        const struct node *any = any_clash(&tree, key(from), key(to));
        CHECK_INT(any != NULL, expected[0] != '\0');
        CHECK(any == NULL || (number(any->start) < to && from < number(any->end)));
    }
    destroy(&tree);
}

void run_tests(void) {
    RUN(an_empty_calendar_is_free);
    RUN(an_interval_must_start_before_it_ends);
    RUN(touching_is_not_clashing);
    RUN(the_same_start_may_have_several_ends);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}

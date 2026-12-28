/** Every behaviour the k-d tree must have, including its edge cases. */
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "kd_tree.h"

enum { SIDE = 20 };

static struct stop at(int x, int y) {
    return (struct stop) {"stop", x, y};
}

/** Checks that every stop is on the right side of all lines above it. Returns the number of nodes. */
static int check(const struct node *node, int by_x, int from_x, int to_x, int from_y, int to_y) {
    if (node == NULL) {
        return 0;
    }
    int x = node->stop.x, y = node->stop.y;
    CHECK_INT(node->by_x, by_x);
    CHECK(from_x <= x && x <= to_x && from_y <= y && y <= to_y);
    return 1 + check(node->left, !by_x, from_x, by_x ? x : to_x, from_y, by_x ? to_y : y)
             + check(node->right, !by_x, by_x ? x : from_x, to_x, by_x ? from_y : y, to_y);
}

/** Counts how often each place is visited. */
static void count(const struct stop *stop, void *context) {
    int (*seen)[SIDE] = context;
    seen[stop->x][stop->y]++;
}

static void a_town_without_stops_has_no_nearest(void) {
    KdTree tree;
    const struct stop *stop = NULL;
    int seen[SIDE][SIDE] = {{0}};
    create(&tree);
    CHECK_INT(nearest(&tree, 1, 1, &stop), STATUS_NOT_FOUND);
    CHECK_INT(inside(&tree, 0, 9, 0, 9, count, seen), STATUS_OK);
    CHECK_INT(insert_balanced(&tree, NULL, 0), STATUS_OK);
    CHECK_INT(tree.size, 0);
    CHECK_INT(tree.rows, 0);
    destroy(&tree);
}

static void one_place_holds_one_stop(void) {
    KdTree tree;
    const struct stop *stop = NULL;
    create(&tree);
    CHECK_INT(insert(&tree, (struct stop) {"first", 3, 4}), STATUS_OK);
    CHECK_INT(insert(&tree, (struct stop) {"other", 3, 4}), STATUS_ALREADY_IN);
    CHECK_INT(insert(&tree, at(3, 5)), STATUS_OK);
    CHECK_INT(insert(&tree, at(4, 4)), STATUS_OK);
    CHECK_INT(tree.size, 3);
    CHECK_INT(nearest(&tree, 3, 4, &stop), STATUS_OK);
    CHECK_STR(stop->name, "first");
    destroy(&tree);
}

static void many_at_once_give_as_few_rows_as_possible(void) {
    struct stop stops[127];
    for (int i = 0; i < 127; i++) {
        stops[i] = at(i, i);
    }
    KdTree tree;
    create(&tree);
    CHECK_INT(insert_balanced(&tree, stops, 127), STATUS_OK);
    CHECK_INT(tree.size, 127);
    CHECK_INT(tree.rows, 7);
    destroy(&tree);
}

static void far_away_places_do_not_overflow(void) {
    KdTree tree;
    const struct stop *stop = NULL;
    create(&tree);
    insert(&tree, at(INT_MIN / 2, 0));
    insert(&tree, at(INT_MAX / 2, 0));
    nearest(&tree, INT_MAX / 2, 5, &stop);
    CHECK_INT(stop->x, INT_MAX / 2);
    destroy(&tree);
}

static void it_agrees_with_a_plain_list_on_random_work(void) {
    srand(113);
    for (int round = 0; round < 200; round++) {
        int in[SIDE][SIDE] = {{0}};
        struct stop some[60];
        KdTree tree;
        create(&tree);
        int size = 0, n = rand() % 60;
        for (int i = 0; i < n; i++) {
            some[i] = at(rand() % SIDE, rand() % SIDE);
            size += !in[some[i].x][some[i].y];
            in[some[i].x][some[i].y] = 1;
        }
        insert_balanced(&tree, some, n);
        for (int i = 0; i < 20; i++) {
            struct stop stop = at(rand() % SIDE, rand() % SIDE);
            CHECK_INT(insert(&tree, stop), in[stop.x][stop.y] ? STATUS_ALREADY_IN : STATUS_OK);
            size += !in[stop.x][stop.y];
            in[stop.x][stop.y] = 1;
        }
        CHECK_INT(tree.size, size);
        CHECK_INT(check(tree.root, 1, 0, SIDE, 0, SIDE), size);
        for (int i = 0; i < 20; i++) {
            int px = rand() % 24 - 2, py = rand() % 24 - 2;
            int to_x = px + rand() % 8, to_y = py + rand() % 8, best = INT_MAX;
            int seen[SIDE][SIDE] = {{0}}, expected[SIDE][SIDE] = {{0}};
            for (int x = 0; x < SIDE; x++) {
                for (int y = 0; y < SIDE; y++) {
                    int distance = (x - px) * (x - px) + (y - py) * (y - py);
                    best = in[x][y] && distance < best ? distance : best;
                    expected[x][y] = in[x][y] && px <= x && x <= to_x && py <= y && y <= to_y;
                }
            }
            const struct stop *stop = NULL;
            CHECK_INT(nearest(&tree, px, py, &stop), STATUS_OK);
            CHECK_INT((stop->x - px) * (stop->x - px) + (stop->y - py) * (stop->y - py), best);
            CHECK_INT(inside(&tree, px, to_x, py, to_y, count, seen), STATUS_OK);
            CHECK(memcmp(seen, expected, sizeof seen) == 0);
        }
        destroy(&tree);
    }
}

void run_tests(void) {
    RUN(a_town_without_stops_has_no_nearest);
    RUN(one_place_holds_one_stop);
    RUN(many_at_once_give_as_few_rows_as_possible);
    RUN(far_away_places_do_not_overflow);
    RUN(it_agrees_with_a_plain_list_on_random_work);
}

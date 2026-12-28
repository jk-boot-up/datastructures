/** Every behaviour the quadtree must have, including its edge cases. */
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "quadtree.h"

enum { SIDE = 32 };

static struct tree at(int x, int y) {
    return (struct tree) {"tree", x, y};
}

/** Checks the numbers, the places and the splits. Returns the number of trees. */
static int check(const struct square *square, int x, int y, int side) {
    int found = 0, half = side / 2;
    if (square->quarters != NULL) {
        for (int i = 0; i < 4; i++) {
            found += check(&square->quarters[i], x + i % 2 * half, y + i / 2 * half, half);
        }
    } else {
        for (; found < square->count; found++) {
            const struct tree *tree = &square->trees[found];
            CHECK(x <= tree->x && tree->x < x + side && y <= tree->y && tree->y < y + side);
        }
    }
    CHECK_INT(square->count, found);
    CHECK_INT(square->quarters != NULL, found > ROOM);
    return found;
}

/** Counts how often each place is visited. */
static void see(const struct tree *tree, void *context) {
    int (*seen)[SIDE] = context;
    seen[tree->x][tree->y]++;
}

static void a_new_map_is_one_empty_square(void) {
    Quadtree map;
    const struct tree *tree = NULL;
    int seen[SIDE][SIDE] = {{0}}, none[SIDE][SIDE] = {{0}};
    CHECK_INT(create(&map, 8), STATUS_OK);
    CHECK_INT(map.root.count, 0);
    CHECK_INT(find(&map, 1, 1, &tree), STATUS_NOT_FOUND);
    CHECK_INT(delete(&map, 1, 1), STATUS_NOT_FOUND);
    inside(&map, (struct area) {0, 7, 0, 7}, see, seen);
    CHECK(memcmp(seen, none, sizeof seen) == 0);
    CHECK_INT(count_inside(&map, (struct area) {0, 7, 0, 7}), 0);
    destroy(&map);
}

static void the_side_must_be_a_power_of_two(void) {
    Quadtree map;
    int bad[] = {0, -8, 3, 100, INT_MIN, INT_MAX};
    for (int i = 0; i < 6; i++) {
        CHECK_INT(create(&map, bad[i]), STATUS_BAD_SIDE);
    }
    CHECK_INT(create(&map, 1), STATUS_OK);
    CHECK_INT(insert(&map, at(0, 0)), STATUS_OK);
    destroy(&map);
    CHECK_INT(create(&map, 1 << 30), STATUS_OK);
    CHECK_INT(insert(&map, at((1 << 30) - 1, 0)), STATUS_OK);
    destroy(&map);
}

static void places_outside_the_map_are_refused(void) {
    Quadtree map;
    const struct tree *tree = NULL;
    create(&map, 8);
    CHECK_INT(insert(&map, at(8, 0)), STATUS_NOT_ON_MAP);
    CHECK_INT(insert(&map, at(0, 8)), STATUS_NOT_ON_MAP);
    CHECK_INT(insert(&map, at(-1, 0)), STATUS_NOT_ON_MAP);
    CHECK_INT(insert(&map, at(0, -1)), STATUS_NOT_ON_MAP);
    CHECK_INT(find(&map, 8, 0, &tree), STATUS_NOT_FOUND);
    CHECK_INT(map.root.count, 0);
    destroy(&map);
}

static void one_place_holds_one_tree(void) {
    Quadtree map;
    const struct tree *tree = NULL;
    create(&map, 8);
    CHECK_INT(insert(&map, (struct tree) {"first", 3, 4}), STATUS_OK);
    CHECK_INT(insert(&map, (struct tree) {"other", 3, 4}), STATUS_ALREADY_IN);
    CHECK_INT(find(&map, 3, 4, &tree), STATUS_OK);
    CHECK_STR(tree->name, "first");
    CHECK_INT(map.root.count, 1);
    destroy(&map);
}

static void the_fifth_tree_splits_and_its_deletion_gathers(void) {
    Quadtree map;
    create(&map, 1 << 30);
    for (int i = 0; i < 5; i++) {
        CHECK(map.root.quarters == NULL);
        insert(&map, at(i, 0));
    }
    CHECK(map.root.quarters != NULL);
    CHECK_INT(check(&map.root, 0, 0, 1 << 30), 5);
    CHECK_INT(delete(&map, 2, 0), STATUS_OK);
    CHECK(map.root.quarters == NULL);
    CHECK_INT(check(&map.root, 0, 0, 1 << 30), 4);
    destroy(&map);
}

static void a_full_map_holds_every_place(void) {
    Quadtree map;
    create(&map, 16);
    for (int i = 0; i < 256; i++) {
        CHECK_INT(insert(&map, at(i / 16, i % 16)), STATUS_OK);
    }
    CHECK_INT(check(&map.root, 0, 0, 16), 256);
    CHECK_INT(count_inside(&map, (struct area) {-5, 100, -5, 100}), 256);
    for (int i = 0; i < 256; i++) {
        CHECK_INT(delete(&map, i / 16, i % 16), STATUS_OK);
    }
    CHECK_INT(check(&map.root, 0, 0, 16), 0);
    destroy(&map);
}

static void it_agrees_with_a_plain_map_on_random_work(void) {
    srand(127);
    for (int round = 0; round < 60; round++) {
        int in[SIDE][SIDE] = {{0}};
        Quadtree map;
        create(&map, SIDE);
        int width = 4 + rand() % 29, size = 0;
        for (int step = 0; step < 200; step++) {
            int x = rand() % width, y = rand() % width, adding = rand() % 10 < (step < 100 ? 8 : 3);
            const struct tree *tree = NULL;
            CHECK_INT(find(&map, x, y, &tree), in[x][y] ? STATUS_OK : STATUS_NOT_FOUND);
            if (adding) {
                CHECK_INT(insert(&map, at(x, y)), in[x][y] ? STATUS_ALREADY_IN : STATUS_OK);
            } else {
                CHECK_INT(delete(&map, x, y), in[x][y] ? STATUS_OK : STATUS_NOT_FOUND);
            }
            size += adding - in[x][y];
            in[x][y] = adding;
            CHECK_INT(check(&map.root, 0, 0, SIDE), size);

            struct area area = {x - 3, x + rand() % 12, y - 3, y + rand() % 12};
            int seen[SIDE][SIDE] = {{0}}, expected[SIDE][SIDE] = {{0}}, number = 0;
            for (int i = 0; i < SIDE; i++) {
                for (int j = 0; j < SIDE; j++) {
                    expected[i][j] = in[i][j] && area.from_x <= i && i <= area.to_x && area.from_y <= j && j <= area.to_y;
                    number += expected[i][j];
                }
            }
            inside(&map, area, see, seen);
            CHECK(memcmp(seen, expected, sizeof seen) == 0);
            CHECK_INT(count_inside(&map, area), number);
        }
        destroy(&map);
    }
}

void run_tests(void) {
    RUN(a_new_map_is_one_empty_square);
    RUN(the_side_must_be_a_power_of_two);
    RUN(places_outside_the_map_are_refused);
    RUN(one_place_holds_one_tree);
    RUN(the_fifth_tree_splits_and_its_deletion_gathers);
    RUN(a_full_map_holds_every_place);
    RUN(it_agrees_with_a_plain_map_on_random_work);
}

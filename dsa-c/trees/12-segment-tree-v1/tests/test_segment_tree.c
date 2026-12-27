/** Every behaviour the segment tree must have, including its edge cases. */
#include <limits.h>
#include <stdlib.h>

#include "check.h"
#include "segment_tree.h"

static void one_value_is_its_own_tree(void) {
    SegmentTree tree;
    long long total = 0;
    int most = 0;
    CHECK_INT(create(&tree, (int[]) {7}, 1), STATUS_OK);
    CHECK_INT(sum(&tree, 0, 0, &total), STATUS_OK);
    CHECK(total == 7);
    CHECK_INT(set(&tree, 0, -2), STATUS_OK);
    sum(&tree, 0, 0, &total);
    CHECK(total == -2);
    CHECK_INT(largest(&tree, 0, 0, &most), STATUS_OK);
    CHECK_INT(most, -2);
    destroy(&tree);
}

static void wrong_places_are_refused(void) {
    SegmentTree tree;
    long long total = 99;
    int most = 99;
    create(&tree, (int[]) {1, 2, 3}, 3);
    CHECK_INT(sum(&tree, -1, 1, &total), STATUS_OUT_OF_BOUNDS);
    CHECK_INT(sum(&tree, 0, 3, &total), STATUS_OUT_OF_BOUNDS);
    CHECK_INT(largest(&tree, 2, 1, &most), STATUS_OUT_OF_BOUNDS);
    CHECK_INT(set(&tree, 3, 1), STATUS_OUT_OF_BOUNDS);
    CHECK(total == 99 && most == 99);
    destroy(&tree);
    CHECK_INT(create(&tree, NULL, 0), STATUS_NO_VALUES);
    destroy(&tree);
}

static void sums_may_be_larger_than_an_int(void) {
    SegmentTree tree;
    long long total = 0;
    create(&tree, (int[]) {INT_MAX, INT_MAX, INT_MAX}, 3);
    sum(&tree, 0, 2, &total);
    CHECK(total == 3LL * INT_MAX);
    destroy(&tree);
}

static void it_agrees_with_a_plain_array_on_random_work(void) {
    srand(103);
    for (int size = 1; size <= 40; size++) {
        int values[40];
        for (int i = 0; i < size; i++) {
            values[i] = rand() % 201 - 100;
        }
        SegmentTree tree;
        create(&tree, values, size);
        for (int round = 0; round < 200; round++) {
            int i = rand() % size;
            values[i] = rand() % 201 - 100;
            set(&tree, i, values[i]);
            int from = rand() % size;
            int to = from + rand() % (size - from);
            long long expected = 0, total = 0;
            int highest = INT_MIN, most = 0;
            for (int j = from; j <= to; j++) {
                expected += values[j];
                highest = values[j] > highest ? values[j] : highest;
            }
            sum(&tree, from, to, &total);
            largest(&tree, from, to, &most);
            CHECK(total == expected);
            CHECK_INT(most, highest);
        }
        destroy(&tree);
    }
}

void run_tests(void) {
    RUN(one_value_is_its_own_tree);
    RUN(wrong_places_are_refused);
    RUN(sums_may_be_larger_than_an_int);
    RUN(it_agrees_with_a_plain_array_on_random_work);
}

/** Every behaviour the Fenwick tree must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "fenwick_tree.h"

static void a_tree_without_days_has_the_total_zero(void) {
    FenwickTree tree;
    long long answer = 99;
    CHECK_INT(create(&tree, 0), STATUS_OK);
    CHECK_INT(total(&tree, 0, &answer), STATUS_OK);
    CHECK(answer == 0);
    CHECK_INT(day_of_reaching(&tree, 5), 1);
    CHECK_INT(add(&tree, 1, 1), STATUS_OUT_OF_BOUNDS);
    destroy(&tree);
    CHECK_INT(create(&tree, -1), STATUS_BAD_SIZE);
    destroy(&tree);
}

static void wrong_days_are_refused(void) {
    FenwickTree tree;
    long long answer = 99;
    create(&tree, 3);
    CHECK_INT(add(&tree, 0, 1), STATUS_OUT_OF_BOUNDS);
    CHECK_INT(add(&tree, 4, 1), STATUS_OUT_OF_BOUNDS);
    CHECK_INT(total(&tree, 4, &answer), STATUS_OUT_OF_BOUNDS);
    CHECK_INT(total(&tree, -1, &answer), STATUS_OUT_OF_BOUNDS);
    CHECK_INT(sum(&tree, 0, 2, &answer), STATUS_OUT_OF_BOUNDS);
    CHECK_INT(sum(&tree, 3, 2, &answer), STATUS_OUT_OF_BOUNDS);
    CHECK(answer == 99);
    destroy(&tree);
}

static void an_entry_covers_a_power_of_two(void) {
    CHECK_INT(covers(7), 1);
    CHECK_INT(covers(6), 2);
    CHECK_INT(covers(12), 4);
    CHECK_INT(covers(8), 8);
}

static void the_goal_is_reached_on_the_first_day_that_is_far_enough(void) {
    FenwickTree tree;
    create(&tree, 5);
    add(&tree, 2, 10);
    add(&tree, 4, 5);
    CHECK_INT(day_of_reaching(&tree, 0), 1);
    CHECK_INT(day_of_reaching(&tree, 1), 2);
    CHECK_INT(day_of_reaching(&tree, 10), 2);
    CHECK_INT(day_of_reaching(&tree, 11), 4);
    CHECK_INT(day_of_reaching(&tree, 16), 6);
    destroy(&tree);
}

static void it_agrees_with_a_plain_array_on_random_work(void) {
    srand(107);
    for (int size = 1; size <= 40; size++) {
        long long days[41] = {0};
        FenwickTree tree;
        create(&tree, size);
        for (int round = 0; round < 200; round++) {
            int day = 1 + rand() % size;
            long long amount = rand() % 100 - (days[day] < 50 ? days[day] : 50);
            days[day] += amount;
            add(&tree, day, amount);
            int from = 1 + rand() % size;
            int to = from + rand() % (size - from + 1);
            long long expected = 0, answer = 0;
            for (int i = from; i <= to; i++) {
                expected += days[i];
            }
            sum(&tree, from, to, &answer);
            CHECK(answer == expected);
            long long goal = 1 + rand() % 2000, so_far = 0;
            int reached = 0;
            while (reached <= size && so_far < goal) {
                reached++;
                so_far += reached <= size ? days[reached] : 0;
            }
            CHECK_INT(day_of_reaching(&tree, goal), reached);
        }
        destroy(&tree);
    }
}

void run_tests(void) {
    RUN(a_tree_without_days_has_the_total_zero);
    RUN(wrong_days_are_refused);
    RUN(an_entry_covers_a_power_of_two);
    RUN(the_goal_is_reached_on_the_first_day_that_is_far_enough);
    RUN(it_agrees_with_a_plain_array_on_random_work);
}

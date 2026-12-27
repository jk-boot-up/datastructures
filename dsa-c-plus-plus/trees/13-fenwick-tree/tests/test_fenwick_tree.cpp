/** Every behaviour the Fenwick tree must have, including its edge cases. */
#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

#include "check.hpp"
#include "fenwick_tree.hpp"

static void a_tree_without_days_has_the_total_zero() {
    FenwickTree tree(0);
    CHECK_EQ(tree.total(0), 0);
    CHECK_EQ(tree.day_of_reaching(5), 1);
    CHECK_THROWS(tree.add(1, 1), std::out_of_range);
    CHECK_THROWS(FenwickTree(-1), std::invalid_argument);
}

static void wrong_days_are_refused() {
    FenwickTree tree(3);
    CHECK_THROWS(tree.add(0, 1), std::out_of_range);
    CHECK_THROWS(tree.add(4, 1), std::out_of_range);
    CHECK_THROWS(tree.total(4), std::out_of_range);
    CHECK_THROWS(tree.total(-1), std::out_of_range);
    CHECK_THROWS(tree.sum(0, 2), std::out_of_range);
    CHECK_THROWS(tree.sum(3, 2), std::out_of_range);
}

static void an_entry_covers_a_power_of_two() {
    CHECK_EQ(FenwickTree::covers(7), 1);
    CHECK_EQ(FenwickTree::covers(6), 2);
    CHECK_EQ(FenwickTree::covers(12), 4);
    CHECK_EQ(FenwickTree::covers(8), 8);
}

static void the_goal_is_reached_on_the_first_day_that_is_far_enough() {
    FenwickTree tree(5);
    tree.add(2, 10);
    tree.add(4, 5);
    CHECK_EQ(tree.day_of_reaching(0), 1);
    CHECK_EQ(tree.day_of_reaching(1), 2);
    CHECK_EQ(tree.day_of_reaching(10), 2);
    CHECK_EQ(tree.day_of_reaching(11), 4);
    CHECK_EQ(tree.day_of_reaching(16), 6);
}

static void it_agrees_with_a_plain_array_on_random_work() {
    std::mt19937 random(107);
    auto below = [&random](int n) { return static_cast<int>(random() % static_cast<unsigned>(n)); };
    for (int size = 1; size <= 40; size++) {
        std::vector<long long> days(static_cast<size_t>(size) + 1);
        FenwickTree tree(size);
        for (int round = 0; round < 200; round++) {
            int day = 1 + below(size);
            long long amount = below(100) - std::min(50LL, days[static_cast<size_t>(day)]);
            days[static_cast<size_t>(day)] += amount;
            tree.add(day, amount);
            int from = 1 + below(size);
            int to = from + below(size - from + 1);
            long long sum = 0;
            for (int i = from; i <= to; i++) {
                sum += days[static_cast<size_t>(i)];
            }
            CHECK_EQ(tree.sum(from, to), sum);
            long long goal = 1 + below(2000), total = 0;
            int reached = 0;
            while (reached <= size && total < goal) {
                reached++;
                total += reached <= size ? days[static_cast<size_t>(reached)] : 0;
            }
            CHECK_EQ(tree.day_of_reaching(goal), reached);
        }
    }
}

void run_tests() {
    RUN(a_tree_without_days_has_the_total_zero);
    RUN(wrong_days_are_refused);
    RUN(an_entry_covers_a_power_of_two);
    RUN(the_goal_is_reached_on_the_first_day_that_is_far_enough);
    RUN(it_agrees_with_a_plain_array_on_random_work);
}

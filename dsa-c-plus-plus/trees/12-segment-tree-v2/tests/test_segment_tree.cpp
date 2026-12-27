/** Every behaviour the segment tree must have, including its edge cases. */
#include <algorithm>
#include <climits>
#include <random>
#include <stdexcept>
#include <vector>

#include "check.hpp"
#include "segment_tree.hpp"

static void one_value_is_its_own_tree() {
    SegmentTree tree({7});
    CHECK_EQ(tree.sum(0, 0), 7);
    CHECK_EQ(tree.largest(0, 0), 7);
    tree.set(0, -2);
    CHECK_EQ(tree.sum(0, 0), -2);
    CHECK_EQ(tree.largest(0, 0), -2);
}

static void wrong_places_are_refused() {
    SegmentTree tree({1, 2, 3});
    CHECK_THROWS(tree.sum(-1, 1), std::out_of_range);
    CHECK_THROWS(tree.sum(0, 3), std::out_of_range);
    CHECK_THROWS(tree.largest(2, 1), std::out_of_range);
    CHECK_THROWS(tree.set(3, 1), std::out_of_range);
    CHECK_THROWS(SegmentTree(std::vector<int>()), std::invalid_argument);
}

static void sums_may_be_larger_than_an_int() {
    SegmentTree tree({INT_MAX, INT_MAX, INT_MAX});
    CHECK_EQ(tree.sum(0, 2), 3LL * INT_MAX);
}

static void it_agrees_with_a_plain_array_on_random_work() {
    std::mt19937 random(103);
    auto value = [&random] { return static_cast<int>(random() % 201) - 100; };
    for (int size = 1; size <= 40; size++) {
        std::vector<int> values;
        for (int i = 0; i < size; i++) {
            values.push_back(value());
        }
        SegmentTree tree(values);
        for (int round = 0; round < 200; round++) {
            int i = static_cast<int>(random() % static_cast<unsigned>(size));
            values[static_cast<size_t>(i)] = value();
            tree.set(i, values[static_cast<size_t>(i)]);
            int from = static_cast<int>(random() % static_cast<unsigned>(size));
            int to = from + static_cast<int>(random() % static_cast<unsigned>(size - from));
            long long sum = 0;
            int largest = INT_MIN;
            for (int j = from; j <= to; j++) {
                sum += values[static_cast<size_t>(j)];
                largest = std::max(largest, values[static_cast<size_t>(j)]);
            }
            CHECK_EQ(tree.sum(from, to), sum);
            CHECK_EQ(tree.largest(from, to), largest);
        }
    }
}

void run_tests() {
    RUN(one_value_is_its_own_tree);
    RUN(wrong_places_are_refused);
    RUN(sums_may_be_larger_than_an_int);
    RUN(it_agrees_with_a_plain_array_on_random_work);
}

/** Every behaviour the groups must have, including their edge cases. */
#include <algorithm>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "check.hpp"
#include "disjoint_set.hpp"

using Groups = DisjointSet<std::string>;

static void fill(Groups &set, int n) {
    for (int i = 0; i < n; i++) {
        CHECK_EQ(set.add("e" + std::to_string(i)), i);
    }
}

static void every_element_starts_alone() {
    Groups set(3);
    fill(set, 3);
    CHECK_EQ(set.groups(), 3);
    CHECK_EQ(set.find(2), 2);
    CHECK(set.connected(1, 1));
    CHECK(!set.connected(0, 1));
    CHECK_EQ(set.element(2), "e2");
}

static void joining_twice_changes_nothing() {
    Groups set(4);
    fill(set, 4);
    CHECK(set.join(0, 1));
    CHECK(!set.join(1, 0));
    CHECK(!set.join(2, 2));
    CHECK(set.join(2, 1));
    CHECK_EQ(set.groups(), 2);
    CHECK_EQ(set.members(2), 3);
    CHECK_EQ(set.members(3), 1);
}

static void the_larger_group_keeps_its_top() {
    Groups set(4);
    fill(set, 4);
    set.join(1, 2);
    set.join(3, 2);
    CHECK_EQ(set.find(3), 1);
    set.join(0, 3);
    CHECK_EQ(set.find(0), 1);
}

static void a_search_makes_the_way_short() {
    Groups set(8);
    fill(set, 8);
    for (int half = 1; half < 8; half *= 2) {
        for (int i = 0; i < 8; i += 2 * half) {
            set.join(i, i + half);
        }
    }
    CHECK_EQ(set.above(7), 6);
    CHECK_EQ(set.find(7), 0);
    CHECK_EQ(set.above(7), 0);
    CHECK_EQ(set.above(6), 0);
    CHECK_EQ(set.above(5), 4);
}

static void wrong_numbers_and_too_many_elements_are_refused() {
    Groups set(2);
    fill(set, 2);
    CHECK_THROWS(set.add("x"), std::overflow_error);
    CHECK_THROWS(set.find(2), std::out_of_range);
    CHECK_THROWS(set.join(0, -1), std::out_of_range);
}

static void it_agrees_with_plain_group_numbers_on_random_work() {
    std::mt19937 random(83);
    for (int round = 0; round < 50; round++) {
        int n = 1 + static_cast<int>(random() % 100);
        Groups set(n);
        fill(set, n);
        std::vector<int> group(n);
        for (int i = 0; i < n; i++) {
            group[i] = i;
        }
        for (int i = 0; i < 2 * n; i++) {
            int a = static_cast<int>(random() % n), b = static_cast<int>(random() % n), one = group[a], other = group[b];
            CHECK_EQ(set.connected(a, b), one == other);
            if (random() % 3 == 0) {
                CHECK_EQ(set.join(a, b), one != other);
                std::replace(group.begin(), group.end(), other, one);
            }
            CHECK_EQ(set.members(a), static_cast<int>(std::count(group.begin(), group.end(), group[a])));
            CHECK_EQ(set.groups(), static_cast<int>(std::set<int>(group.begin(), group.end()).size()));
        }
    }
}

void run_tests() {
    RUN(every_element_starts_alone);
    RUN(joining_twice_changes_nothing);
    RUN(the_larger_group_keeps_its_top);
    RUN(a_search_makes_the_way_short);
    RUN(wrong_numbers_and_too_many_elements_are_refused);
    RUN(it_agrees_with_plain_group_numbers_on_random_work);
}

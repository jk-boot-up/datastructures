/** Every behaviour the set must have, including its edge cases. */
#include <algorithm>
#include <iterator>
#include <random>
#include <set>

#include "bit_set.hpp"
#include "check.hpp"

static void bits_go_on_and_off() {
    BitSet set(130);
    for (int i : {0, 63, 64, 127, 128, 129}) {
        CHECK(!set.contains(i));
        set.add(i);
        set.add(i);
        CHECK(set.contains(i));
    }
    CHECK_EQ(set.count(), 6);
    set.remove(64);
    set.remove(64);
    CHECK(!set.contains(64));
    CHECK(set.contains(63));
    CHECK_EQ(set.count(), 5);
}

static void numbers_outside_are_refused() {
    BitSet set(10);
    CHECK_THROWS(set.add(10), std::out_of_range);
    CHECK_THROWS(set.contains(-1), std::out_of_range);
    CHECK_THROWS(set.add_all(BitSet(11)), std::invalid_argument);
    CHECK_THROWS(BitSet(-1), std::invalid_argument);
}

static void a_full_set_has_no_free_number() {
    for (int size : {0, 1, 63, 64, 65, 128}) {
        BitSet set(size);
        CHECK_EQ(set.next_free(0), size == 0 ? -1 : 0);
        CHECK_EQ(set.first_free_pair(), size < 2 ? -1 : 0);
        for (int i = 0; i < size; i++) {
            set.add(i);
        }
        CHECK_EQ(set.next_free(0), -1);
        CHECK_EQ(set.first_free_pair(), -1);
        CHECK_EQ(set.count(), size);
    }
}

static void a_pair_is_found_across_two_words() {
    BitSet set(128);
    for (int i = 0; i < 128; i++) {
        if (i != 10 && i != 63 && i != 64) {
            set.add(i);
        }
    }
    CHECK_EQ(set.next_free(0), 10);
    CHECK_EQ(set.next_free(11), 63);
    CHECK_EQ(set.first_free_pair(), 63);
}

static void it_agrees_with_a_set_on_random_work() {
    std::mt19937 random(91);
    auto below = [&random](int n) { return static_cast<int>(random() % static_cast<unsigned>(n)); };
    for (int round = 0; round < 100; round++) {
        int size = 1 + below(300);
        BitSet sets[] = {BitSet(size), BitSet(size)};
        std::set<int> expected[2], result;
        for (int i = 0; i < 2 * size; i++) {
            int which = below(2), number = below(size);
            if (below(4) > 0) {
                sets[which].add(number);
                expected[which].insert(number);
            } else {
                sets[which].remove(number);
                expected[which].erase(number);
            }
        }
        const auto &a = expected[0], &b = expected[1];
        if (round % 2 == 0) {
            sets[0].add_all(sets[1]);
            std::set_union(a.begin(), a.end(), b.begin(), b.end(), std::inserter(result, result.end()));
        } else {
            sets[0].keep_common(sets[1]);
            std::set_intersection(a.begin(), a.end(), b.begin(), b.end(), std::inserter(result, result.end()));
        }
        CHECK_EQ(sets[0].count(), static_cast<int>(result.size()));
        int free = -1, pair = -1;
        for (int i = size - 1; i >= 0; i--) {
            CHECK_EQ(sets[0].contains(i), result.count(i) == 1);
            if (result.count(i) == 0) {
                pair = free == i + 1 ? i : pair;
                free = i;
            }
            CHECK_EQ(sets[0].next_free(i), free);
        }
        CHECK_EQ(sets[0].first_free_pair(), pair);
    }
}

void run_tests() {
    RUN(bits_go_on_and_off);
    RUN(numbers_outside_are_refused);
    RUN(a_full_set_has_no_free_number);
    RUN(a_pair_is_found_across_two_words);
    RUN(it_agrees_with_a_set_on_random_work);
}

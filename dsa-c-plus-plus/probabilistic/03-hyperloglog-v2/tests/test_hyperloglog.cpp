/** Every behaviour the counter must have, including its edge cases. */
#include <cmath>
#include <string>

#include "check.hpp"
#include "hyperloglog.hpp"

using Counter = HyperLogLog<std::string>;

static Counter seen(int bits, int from, int to) {
    Counter counter(bits);
    for (int i = from; i < to; i++) {
        counter.add("x" + std::to_string(i));
    }
    return counter;
}

static bool is_near(long expected, long actual, double part) {
    return std::abs(static_cast<double>(actual - expected)) <= static_cast<double>(expected) * part;
}

static void nobody_was_there() {
    CHECK_EQ(Counter(4).estimate(), 0L);
    CHECK_EQ(Counter(16).estimate(), 0L);
}

static void a_few_are_counted_nearly_exactly() {
    for (int n = 1; n <= 50; n++) {
        CHECK(is_near(n, seen(14, 0, n).estimate(), 0.05));
    }
}

static void coming_again_changes_nothing() {
    Counter counter = seen(10, 0, 5000);
    long before = counter.estimate();
    for (int i = 0; i < 20000; i++) {
        counter.add("x" + std::to_string(i % 5000));
    }
    CHECK_EQ(counter.estimate(), before);
}

static void many_are_counted_with_a_small_mistake() {
    CHECK(is_near(1000, seen(12, 0, 1000).estimate(), 0.07));
    CHECK(is_near(10000, seen(12, 0, 10000).estimate(), 0.07));
    CHECK(is_near(300000, seen(12, 0, 300000).estimate(), 0.07));
    CHECK(is_near(300000, seen(14, 0, 300000).estimate(), 0.04));
}

static void two_can_be_merged() {
    Counter one = seen(10, 0, 30000), both = seen(10, 0, 50000);
    one.merge(seen(10, 20000, 50000));
    CHECK_EQ(one.estimate(), both.estimate());
    for (int i = 0; i < 1024; i++) {
        CHECK_EQ(one.drawer(i), both.drawer(i));
    }
    CHECK_THROWS(one.merge(Counter(11)), std::invalid_argument);
    CHECK_THROWS(Counter(3), std::invalid_argument);
    CHECK_THROWS(Counter(17), std::invalid_argument);
}

void run_tests() {
    RUN(nobody_was_there);
    RUN(a_few_are_counted_nearly_exactly);
    RUN(coming_again_changes_nothing);
    RUN(many_are_counted_with_a_small_mistake);
    RUN(two_can_be_merged);
}

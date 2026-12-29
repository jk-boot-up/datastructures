/** Every behaviour the counter must have, including its edge cases. */
#include <stdio.h>
#include <stdlib.h>

#include "check.h"
#include "hyperloglog.h"

static HyperLogLog seen(int bits, int from, int to) {
    HyperLogLog counter;
    CHECK_INT(create(&counter, bits, hash_string), STATUS_OK);
    for (int i = from; i < to; i++) {
        char name[20];
        snprintf(name, sizeof name, "x%d", i);
        add(&counter, name);
    }
    return counter;
}

static void check_near(int bits, int n, double part) {
    HyperLogLog counter = seen(bits, 0, n);
    CHECK((double) labs(estimate(&counter) - n) <= n * part);
    destroy(&counter);
}

static void nobody_was_there(void) {
    check_near(4, 0, 0);
    check_near(16, 0, 0);
}

static void a_few_are_counted_nearly_exactly(void) {
    for (int n = 1; n <= 50; n++) {
        check_near(14, n, 0.05);
    }
}

static void coming_again_changes_nothing(void) {
    HyperLogLog counter = seen(10, 0, 5000);
    long before = estimate(&counter);
    for (int i = 0; i < 20000; i++) {
        char name[20];
        snprintf(name, sizeof name, "x%d", i % 5000);
        add(&counter, name);
    }
    CHECK_INT(estimate(&counter), before);
    destroy(&counter);
}

static void many_are_counted_with_a_small_mistake(void) {
    check_near(12, 1000, 0.07);
    check_near(12, 10000, 0.07);
    check_near(12, 300000, 0.07);
    check_near(14, 300000, 0.04);
}

static void two_can_be_merged(void) {
    HyperLogLog one = seen(10, 0, 30000), other = seen(10, 20000, 50000), both = seen(10, 0, 50000), larger = seen(11, 0, 1), bad;
    CHECK_INT(merge(&one, &other), STATUS_OK);
    CHECK_INT(estimate(&one), estimate(&both));
    for (int i = 0; i < 1024; i++) {
        CHECK_INT(one.drawers[i], both.drawers[i]);
    }
    CHECK_INT(merge(&one, &larger), STATUS_BAD_SIZE);
    destroy(&one);
    destroy(&other);
    destroy(&both);
    destroy(&larger);
    CHECK_INT(create(&bad, 3, hash_string), STATUS_BAD_SIZE);
    CHECK_INT(create(&bad, 17, hash_string), STATUS_BAD_SIZE);
}

void run_tests(void) {
    RUN(nobody_was_there);
    RUN(a_few_are_counted_nearly_exactly);
    RUN(coming_again_changes_nothing);
    RUN(many_are_counted_with_a_small_mistake);
    RUN(two_can_be_merged);
}

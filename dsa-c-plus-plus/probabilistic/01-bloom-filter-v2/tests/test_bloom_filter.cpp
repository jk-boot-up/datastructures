/** Every behaviour the filter must have, including its edge cases. */
#include <string>

#include "bloom_filter.hpp"
#include "check.hpp"

using Filter = BloomFilter<std::string>;

static std::string numbered(const char *name, int n) {
    return name + std::to_string(n);
}

static void an_empty_filter_has_seen_nothing() {
    Filter filter(100, 3);
    CHECK(!filter.might_contain("a"));
    CHECK(!filter.might_contain(""));
    CHECK_EQ(filter.size(), 100);
}

static void what_was_added_is_always_found() {
    Filter filter(64, 4);
    for (int i = 0; i < 1000; i++) {
        filter.add(numbered("x", i));
        CHECK(filter.might_contain(numbered("x", i)));
    }
    for (int i = 0; i < 1000; i++) {
        CHECK(filter.might_contain(numbered("x", i)));
    }
}

static void only_the_places_of_the_element_are_turned_on() {
    Filter filter(1000, 5);
    filter.add("sea");
    for (int i = 0; i < 1000; i++) {
        bool mine = false;
        for (int k = 0; k < 5; k++) {
            mine = mine || filter.place("sea", k) == i;
        }
        CHECK_EQ(filter.is_on(i), mine);
    }
}

static void wrong_answers_are_rare() {
    Filter filter(20000, 7);
    for (int i = 0; i < 2000; i++) {
        filter.add(numbered("in", i));
    }
    int wrong = 0;
    for (int i = 0; i < 20000; i++) {
        wrong += filter.might_contain(numbered("out", i));
    }
    CHECK(wrong > 0 && wrong < 400);
}

static void a_filter_without_bits_is_refused() {
    CHECK_THROWS(Filter(0, 3), std::invalid_argument);
    CHECK_THROWS(Filter(8, 0), std::invalid_argument);
}

void run_tests() {
    RUN(an_empty_filter_has_seen_nothing);
    RUN(what_was_added_is_always_found);
    RUN(only_the_places_of_the_element_are_turned_on);
    RUN(wrong_answers_are_rare);
    RUN(a_filter_without_bits_is_refused);
}

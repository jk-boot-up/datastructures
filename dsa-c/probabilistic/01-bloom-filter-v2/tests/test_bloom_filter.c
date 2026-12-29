/** Every behaviour the filter must have, including its edge cases. */
#include <stdio.h>

#include "bloom_filter.h"
#include "check.h"

static void open_filter(BloomFilter *filter, int size, int hashes) {
    CHECK_INT(create(filter, size, hashes, hash_string), STATUS_OK);
}

static const char *numbered(const char *name, int n) {
    static char text[40];
    snprintf(text, sizeof text, "%s%d", name, n);
    return text;
}

static void an_empty_filter_has_seen_nothing(void) {
    BloomFilter filter;
    open_filter(&filter, 100, 3);
    CHECK(!might_contain(&filter, "a"));
    CHECK(!might_contain(&filter, ""));
    destroy(&filter);
}

static void what_was_added_is_always_found(void) {
    BloomFilter filter;
    open_filter(&filter, 64, 4);
    for (int i = 0; i < 1000; i++) {
        add(&filter, numbered("x", i));
        CHECK(might_contain(&filter, numbered("x", i)));
    }
    for (int i = 0; i < 1000; i++) {
        CHECK(might_contain(&filter, numbered("x", i)));
    }
    destroy(&filter);
}

static void only_the_places_of_the_element_are_turned_on(void) {
    BloomFilter filter;
    open_filter(&filter, 1000, 5);
    add(&filter, "sea");
    for (int i = 0; i < 1000; i++) {
        int mine = 0;
        for (int k = 0; k < 5; k++) {
            mine = mine || place_of(&filter, "sea", k) == i;
        }
        CHECK_INT(is_on(&filter, i), mine);
    }
    destroy(&filter);
}

static void wrong_answers_are_rare(void) {
    BloomFilter filter;
    int wrong = 0;
    open_filter(&filter, 20000, 7);
    for (int i = 0; i < 2000; i++) {
        add(&filter, numbered("in", i));
    }
    for (int i = 0; i < 20000; i++) {
        wrong += might_contain(&filter, numbered("out", i));
    }
    CHECK(wrong > 0 && wrong < 400);
    destroy(&filter);
}

static void a_filter_without_bits_is_refused(void) {
    BloomFilter filter;
    CHECK_INT(create(&filter, 0, 3, hash_string), STATUS_BAD_SIZE);
    CHECK_INT(create(&filter, 8, 0, hash_string), STATUS_BAD_SIZE);
    destroy(&filter);
}

void run_tests(void) {
    RUN(an_empty_filter_has_seen_nothing);
    RUN(what_was_added_is_always_found);
    RUN(only_the_places_of_the_element_are_turned_on);
    RUN(wrong_answers_are_rare);
    RUN(a_filter_without_bits_is_refused);
}

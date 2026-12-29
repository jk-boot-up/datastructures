/** Every behaviour the table must have, including its edge cases. */
#include <string>

#include "check.hpp"
#include "count_min_sketch.hpp"

using Sketch = CountMinSketch<std::string>;

static std::string numbered(int n) {
    return "x" + std::to_string(n);
}

static void an_empty_table_has_counted_nothing() {
    Sketch table(3, 10);
    CHECK_EQ(table.count("a"), 0L);
    CHECK_EQ(table.count(""), 0L);
}

static void one_element_is_counted_exactly() {
    Sketch table(4, 16);
    for (long i = 1; i <= 100; i++) {
        CHECK_EQ(table.add("sea"), i);
    }
    CHECK_EQ(table.count("sea"), 100L);
    for (int row = 0; row < 4; row++) {
        for (int column = 0; column < 16; column++) {
            CHECK_EQ(table.counter(row, column), column == table.column("sea", row) ? 100L : 0L);
        }
    }
}

static void a_count_is_never_too_small() {
    Sketch table(3, 50);
    for (int i = 0; i < 300; i++) {
        for (int k = 0; k <= i % 7; k++) {
            table.add(numbered(i));
        }
    }
    for (int i = 0; i < 300; i++) {
        CHECK(table.count(numbered(i)) >= i % 7 + 1);
    }
}

static void most_counts_are_nearly_right() {
    Sketch table(5, 1000);
    for (int i = 0; i < 10000; i++) {
        table.add(numbered(i % 2000));
    }
    int wrong = 0;
    for (int i = 0; i < 2000; i++) {
        wrong += table.count(numbered(i)) > 5 + 27;             /* 27: e times all elements, for each column */
    }
    CHECK(wrong < 40);
}

static void two_tables_can_be_added_up() {
    Sketch one(3, 40), other(3, 40), both(3, 40);
    for (int i = 0; i < 500; i++) {
        (i % 3 == 0 ? one : other).add(numbered(i % 60));
        both.add(numbered(i % 60));
    }
    one.merge(other);
    for (int i = 0; i < 60; i++) {
        CHECK_EQ(one.count(numbered(i)), both.count(numbered(i)));
    }
    CHECK_THROWS(one.merge(Sketch(3, 41)), std::invalid_argument);
    CHECK_THROWS(Sketch(0, 5), std::invalid_argument);
}

void run_tests() {
    RUN(an_empty_table_has_counted_nothing);
    RUN(one_element_is_counted_exactly);
    RUN(a_count_is_never_too_small);
    RUN(most_counts_are_nearly_right);
    RUN(two_tables_can_be_added_up);
}

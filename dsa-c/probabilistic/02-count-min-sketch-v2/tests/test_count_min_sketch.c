/** Every behaviour the table must have, including its edge cases. */
#include <stdio.h>

#include "check.h"
#include "count_min_sketch.h"

static void open_table(CountMinSketch *table, int rows, int columns) {
    CHECK_INT(create(table, rows, columns, hash_string), STATUS_OK);
}

static const char *numbered(int n) {
    static char text[20];
    snprintf(text, sizeof text, "x%d", n);
    return text;
}

static void an_empty_table_has_counted_nothing(void) {
    CountMinSketch table;
    open_table(&table, 3, 10);
    CHECK_INT(count(&table, "a"), 0);
    CHECK_INT(count(&table, ""), 0);
    destroy(&table);
}

static void one_element_is_counted_exactly(void) {
    CountMinSketch table;
    open_table(&table, 4, 16);
    for (int i = 1; i <= 100; i++) {
        CHECK_INT(add(&table, "sea"), i);
    }
    CHECK_INT(count(&table, "sea"), 100);
    for (int row = 0; row < 4; row++) {
        for (int column = 0; column < 16; column++) {
            CHECK_INT(counter(&table, row, column), column == column_of(&table, "sea", row) ? 100 : 0);
        }
    }
    destroy(&table);
}

static void a_count_is_never_too_small(void) {
    CountMinSketch table;
    open_table(&table, 3, 50);
    for (int i = 0; i < 300; i++) {
        for (int k = 0; k <= i % 7; k++) {
            add(&table, numbered(i));
        }
    }
    for (int i = 0; i < 300; i++) {
        CHECK(count(&table, numbered(i)) >= i % 7 + 1);
    }
    destroy(&table);
}

static void most_counts_are_nearly_right(void) {
    CountMinSketch table;
    int wrong = 0;
    open_table(&table, 5, 1000);
    for (int i = 0; i < 10000; i++) {
        add(&table, numbered(i % 2000));
    }
    for (int i = 0; i < 2000; i++) {
        wrong += count(&table, numbered(i)) > 5 + 27;           /* 27: e times all elements, for each column */
    }
    CHECK(wrong < 40);
    destroy(&table);
}

static void two_tables_can_be_added_up(void) {
    CountMinSketch one, other, both, larger;
    open_table(&one, 3, 40);
    open_table(&other, 3, 40);
    open_table(&both, 3, 40);
    open_table(&larger, 3, 41);
    for (int i = 0; i < 500; i++) {
        add(i % 3 == 0 ? &one : &other, numbered(i % 60));
        add(&both, numbered(i % 60));
    }
    CHECK_INT(merge(&one, &other), STATUS_OK);
    for (int i = 0; i < 60; i++) {
        CHECK_INT(count(&one, numbered(i)), count(&both, numbered(i)));
    }
    CHECK_INT(merge(&one, &larger), STATUS_BAD_SIZE);
    destroy(&one);
    destroy(&other);
    destroy(&both);
    destroy(&larger);
    CHECK_INT(create(&one, 0, 5, hash_string), STATUS_BAD_SIZE);
}

void run_tests(void) {
    RUN(an_empty_table_has_counted_nothing);
    RUN(one_element_is_counted_exactly);
    RUN(a_count_is_never_too_small);
    RUN(most_counts_are_nearly_right);
    RUN(two_tables_can_be_added_up);
}

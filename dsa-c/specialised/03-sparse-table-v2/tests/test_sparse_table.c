/** Every behaviour the table must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "sparse_table.h"

static void one_day_is_the_coldest_of_itself(void) {
    SparseTable table;
    CHECK_INT(create(&table, (int[]) {7}, 1), STATUS_OK);
    CHECK_INT(coldest_day(&table, 0, 0), 0);
    CHECK_INT(table.rows, 1);
    destroy(&table);
}

static void the_first_of_several_is_taken(void) {
    static const int DAYS[] = {5, 2, 9, 2, 2};
    SparseTable table;
    CHECK_INT(create(&table, DAYS, 5), STATUS_OK);
    CHECK_INT(coldest_day(&table, 0, 4), 1);
    CHECK_INT(coldest_day(&table, 2, 4), 3);
    CHECK_INT(coldest_day(&table, 0, 0), 0);
    destroy(&table);
}

static void days_outside_are_refused(void) {
    static const int DAYS[] = {1, 2, 3};
    SparseTable table;
    CHECK_INT(create(&table, DAYS, 3), STATUS_OK);
    CHECK_INT(coldest_day(&table, -1, 2), -1);
    CHECK_INT(coldest_day(&table, 2, 1), -1);
    CHECK_INT(coldest_day(&table, 0, 3), -1);
    destroy(&table);
    CHECK_INT(create(&table, DAYS, 0), STATUS_OK);
    CHECK_INT(coldest_day(&table, 0, 0), -1);
    destroy(&table);
}

static void every_range_agrees_with_reading_all_days(void) {
    srand(93);
    for (int n = 1; n <= 70; n++) {
        int days[70];
        SparseTable table;
        for (int i = 0; i < n; i++) {
            days[i] = rand() % 40 - 20;
        }
        CHECK_INT(create(&table, days, n), STATUS_OK);
        for (int from = 0; from < n; from++) {
            int coldest = from;
            for (int to = from; to < n; to++) {
                coldest = days[to] < days[coldest] ? to : coldest;
                CHECK_INT(coldest_day(&table, from, to), coldest);
            }
        }
        destroy(&table);
    }
}

void run_tests(void) {
    RUN(one_day_is_the_coldest_of_itself);
    RUN(the_first_of_several_is_taken);
    RUN(days_outside_are_refused);
    RUN(every_range_agrees_with_reading_all_days);
}

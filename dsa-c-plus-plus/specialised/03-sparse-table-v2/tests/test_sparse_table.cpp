/** Every behaviour the table must have, including its edge cases. */
#include <random>
#include <vector>

#include "check.hpp"
#include "sparse_table.hpp"

static void one_day_is_the_coldest_of_itself() {
    SparseTable table({7});
    CHECK_EQ(table.coldest_day(0, 0), 0);
    CHECK_EQ(table.rows(), 1);
}

static void the_first_of_several_is_taken() {
    SparseTable table({5, 2, 9, 2, 2});
    CHECK_EQ(table.coldest_day(0, 4), 1);
    CHECK_EQ(table.coldest_day(2, 4), 3);
    CHECK_EQ(table.coldest_day(0, 0), 0);
}

static void days_outside_are_refused() {
    SparseTable table({1, 2, 3}), empty(std::vector<int>{});
    CHECK_THROWS(table.coldest_day(-1, 2), std::out_of_range);
    CHECK_THROWS(table.coldest_day(2, 1), std::out_of_range);
    CHECK_THROWS(table.coldest_day(0, 3), std::out_of_range);
    CHECK_THROWS(empty.coldest_day(0, 0), std::out_of_range);
}

static void every_range_agrees_with_reading_all_days() {
    std::mt19937 random(93);
    for (int n = 1; n <= 70; n++) {
        std::vector<int> days;
        for (int i = 0; i < n; i++) {
            days.push_back(static_cast<int>(random() % 40) - 20);
        }
        SparseTable table(days);
        for (int from = 0; from < n; from++) {
            int coldest = from;
            for (int to = from; to < n; to++) {
                coldest = table.temperature(to) < table.temperature(coldest) ? to : coldest;
                CHECK_EQ(table.coldest_day(from, to), coldest);
            }
        }
    }
}

void run_tests() {
    RUN(one_day_is_the_coldest_of_itself);
    RUN(the_first_of_several_is_taken);
    RUN(days_outside_are_refused);
    RUN(every_range_agrees_with_reading_all_days);
}

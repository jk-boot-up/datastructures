/** Follows somebody who has written down the temperature of every day of a year. */
#include <cstdlib>
#include <iostream>
#include <vector>

#include "costs.hpp"
#include "mixed.hpp"
#include "sparse_table.hpp"

/** The temperatures of a year in degrees: cold, warm in the middle, cold again, and each day a little by chance. */
static std::vector<int> make_year() {
    static int order[365];
    mixed_order(order, 365);
    std::vector<int> year;
    for (int day = 0; day < 365; day++) {
        year.push_back((182 - std::abs(182 - day)) * 25 / 182 - 8 + order[day] % 10);
    }
    return year;
}

int main() {
    std::cout << "The coldest day from here to there\n";
    SparseTable week({5, 3, 6, 1, 4, 2, 7, 3});
    std::cout << "  eight days, 0 to 7, and their temperatures in degrees: 5 3 6 1 4 2 7 3\n";
    std::cout << "  which was the coldest from day 1 to day 6? and from day 4 to day 7? many such questions will come\n";
    std::cout << "  to read all days of the range each time takes long when the range is long\n";

    std::cout << "\nWork out some answers before\n";
    std::cout << "  the lowest temperature of each 1, 2, 4 and 8 days in a row:\n";
    for (int row = 0; row < week.rows(); row++) {
        std::cout << "    " << (1 << row) << (row == 0 ? " day: " : " days:");
        for (int day = 0; day < week.ranges(row); day++) {
            std::cout << ' ' << week.temperature(week.answer(row, day));
        }
        std::cout << '\n';
    }
    std::cout << "  each answer is the lower one of two answers in the row before, so no day is read again\n";

    std::cout << "\nTwo answers are enough\n";
    std::cout << "  day 1 to day 6 are six days, and there is no row for six, but there is one for four\n";
    std::cout << "  take the four days from day 1 on, 1 to 4: " << week.temperature(week.answer(2, 1)) << " degrees\n";
    std::cout << "  and the four days up to day 6, 3 to 6: " << week.temperature(week.answer(2, 3)) << " degrees\n";
    std::cout << "  so the coldest was day " << week.coldest_day(1, 6) << ", after 2 looks\n";
    std::cout << "  the days 3 and 4 are in both, and that does no harm: the coldest stays the coldest\n";
    std::cout << "  for a sum it would be wrong, because these days would count twice\n";

    std::cout << "\nA whole year\n";
    SparseTable year(make_year());
    int day = year.coldest_day(90, 180);
    std::cout << "  the coldest of the 91 days from day 90 to day 180: day " << day << " with " << year.temperature(day) << " degrees, after 2 looks\n";
    day = year.coldest_day(0, 364);
    std::cout << "  the coldest of the whole year: day " << day << " with " << year.temperature(day) << " degrees, after 2 looks again\n";
    int entries = 0;
    for (int row = 0; row < year.rows(); row++) {
        entries += year.ranges(row);
    }
    std::cout << "  the table for it has " << year.rows() << " rows, and " << entries << " entries\n";

    std::cout << "\nGood days and bad days\n";
    static int order[1000];
    static long looks[1000], days[1000];
    mixed_order(order, 1000);
    for (int i = 0; i < 1000; i++) {
        int from = order[i] % 365;
        int to = from + order[(i + 500) % 1000] % (365 - from);
        looks[i] = 2;                                   /* two answers of one row, whatever the range is */
        days[i] = to - from + 1;
    }
    print_costs("1,000 ranges of the year, with the table", looks, 1000, "looks");
    print_costs("and to read all days of these ranges", days, 1000, "looks");
    std::cout << "  coldest_day: always O(1), however long the range is\n";
    std::cout << "  to make the table: always O(n log n), and so is its space\n";
    std::cout << "  call stack: one call for each row and one to stop, " << year.rows() + 1 << " deep for a year, so it cannot overflow\n";
    std::cout << "  the price: when one temperature changes, the table has to be made again\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}

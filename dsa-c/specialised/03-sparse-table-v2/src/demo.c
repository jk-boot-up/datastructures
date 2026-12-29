/** Follows somebody who has written down the temperature of every day of a year. */
#include <stdio.h>
#include <stdlib.h>

#include "costs.h"
#include "mixed.h"
#include "sparse_table.h"

/** The temperatures of a year in degrees: cold, warm in the middle, cold again, and each day a little by chance. */
static const int *make_year(void) {
    static int order[365], year[365];
    mixed_order(order, 365);
    for (int day = 0; day < 365; day++) {
        year[day] = (182 - abs(182 - day)) * 25 / 182 - 8 + order[day] % 10;
    }
    return year;
}

int main(void) {
    static const int WEEK[] = {5, 3, 6, 1, 4, 2, 7, 3};
    const int *temperatures = make_year();
    SparseTable week, year;
    if (create(&week, WEEK, 8) != STATUS_OK || create(&year, temperatures, 365) != STATUS_OK) {
        return 1;
    }
    printf("The coldest day from here to there\n");
    printf("  eight days, 0 to 7, and their temperatures in degrees: 5 3 6 1 4 2 7 3\n");
    printf("  which was the coldest from day 1 to day 6? and from day 4 to day 7? many such questions will come\n");
    printf("  to read all days of the range each time takes long when the range is long\n");

    printf("\nWork out some answers before\n");
    printf("  the lowest temperature of each 1, 2, 4 and 8 days in a row:\n");
    for (int row = 0; row < week.rows; row++) {
        printf("    %d%s", 1 << row, row == 0 ? " day: " : " days:");
        for (int day = 0; day < ranges(&week, row); day++) {
            printf(" %d", WEEK[answer(&week, row, day)]);
        }
        printf("\n");
    }
    printf("  each answer is the lower one of two answers in the row before, so no day is read again\n");

    printf("\nTwo answers are enough\n");
    printf("  day 1 to day 6 are six days, and there is no row for six, but there is one for four\n");
    printf("  take the four days from day 1 on, 1 to 4: %d degrees\n", WEEK[answer(&week, 2, 1)]);
    printf("  and the four days up to day 6, 3 to 6: %d degrees\n", WEEK[answer(&week, 2, 3)]);
    printf("  so the coldest was day %d, after 2 looks\n", coldest_day(&week, 1, 6));
    printf("  the days 3 and 4 are in both, and that does no harm: the coldest stays the coldest\n");
    printf("  for a sum it would be wrong, because these days would count twice\n");
    destroy(&week);

    printf("\nA whole year\n");
    int day = coldest_day(&year, 90, 180);
    printf("  the coldest of the 91 days from day 90 to day 180: day %d with %d degrees, after 2 looks\n", day, temperatures[day]);
    day = coldest_day(&year, 0, 364);
    printf("  the coldest of the whole year: day %d with %d degrees, after 2 looks again\n", day, temperatures[day]);
    int entries = 0;
    for (int row = 0; row < year.rows; row++) {
        entries += ranges(&year, row);
    }
    printf("  the table for it has %d rows, and %d entries\n", year.rows, entries);

    printf("\nGood days and bad days\n");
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
    printf("  coldest_day: always O(1), however long the range is\n");
    printf("  to make the table: always O(n log n), and so is its space\n");
    printf("  call stack: one call for each row and one to stop, %d deep for a year, so it cannot overflow\n", year.rows + 1);
    destroy(&year);
    printf("  the price: when one temperature changes, the table has to be made again\n");
    printf("  already in C: nothing\n");
    return 0;
}

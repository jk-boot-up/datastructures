/** Filling the table, one row in each call, and asking it. */
#include "sparse_table.hpp"

#include <stdexcept>

/** How often a number can be halved until 1 is left: 0 for 1, 1 for 2 and 3, 2 for 4 to 7, and so on. */
static int power(int number) {
    return number < 2 ? 0 : 1 + power(number / 2);
}

/** Works out all rows. O(n log n) for n days. */
SparseTable::SparseTable(const std::vector<int> &temperatures) : temperatures(temperatures) {
    fill(0);
}

/** Makes one row, and leaves the rows after it to the next call. */
void SparseTable::fill(int k) {
    if (k > power(days())) {
        return;
    }
    std::vector<int> row;
    for (int day = 0; day + (1 << k) <= days(); day++) {
        row.push_back(k == 0 ? day : colder(answer(k - 1, day), answer(k - 1, day + (1 << (k - 1)))));
    }
    coldest.push_back(row);
    fill(k + 1);
}

/** The coldest day from one day to another, both included; the first one if there are several. Always O(1). */
int SparseTable::coldest_day(int from, int to) const {
    if (from < 0 || to < from || to >= days()) {
        throw std::out_of_range("no such days in the table");
    }
    int row = power(to - from + 1);
    int width = days() - ranges(row) + 1;               /* how many days each range of this row has */
    return colder(answer(row, from), answer(row, to - width + 1));      /* from the first day on, and up to the last day */
}

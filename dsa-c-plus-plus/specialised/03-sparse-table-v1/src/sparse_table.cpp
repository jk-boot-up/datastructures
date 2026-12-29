/** Filling the table, and asking it. */
#include "sparse_table.hpp"

#include <stdexcept>

/** How often a number can be halved until 1 is left: 0 for 1, 1 for 2 and 3, 2 for 4 to 7, and so on. */
static int power(int number) {
    int power = 0;
    for (; number > 1; number /= 2) {
        power++;
    }
    return power;
}

/** Works out all rows. O(n log n) for n days. */
SparseTable::SparseTable(const std::vector<int> &temperatures) : temperatures(temperatures) {
    std::vector<int> row;
    for (int day = 0; day < days(); day++) {
        row.push_back(day);                             /* one day alone is the coldest of itself */
    }
    coldest.push_back(row);
    for (int half = 1; 2 * half <= days(); half *= 2) {
        int last = rows() - 1;
        row.clear();
        for (int day = 0; day + 2 * half <= days(); day++) {
            row.push_back(colder(answer(last, day), answer(last, day + half)));
        }
        coldest.push_back(row);
    }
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

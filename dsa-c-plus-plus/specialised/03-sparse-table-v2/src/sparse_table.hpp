/**
 * The coldest day in any range of days, always after two looks.
 *
 * The answers for all ranges of 1, 2, 4, 8, ... days are worked out before, each from two answers for half as many
 * days. Any other range is covered by two of these ranges. They may overlap, for a day that is looked at twice is still
 * the coldest one. The temperatures must not change after that.
 */
#ifndef SPARSE_TABLE_HPP
#define SPARSE_TABLE_HPP

#include <vector>

class SparseTable {
public:
    explicit SparseTable(const std::vector<int> &temperatures);

    int days() const {
        return static_cast<int>(temperatures.size());
    }

    int temperature(int day) const {
        return temperatures[static_cast<size_t>(day)];
    }

    int rows() const {
        return static_cast<int>(coldest.size());
    }

    /** How many ranges a row has an answer for. */
    int ranges(int row) const {
        return static_cast<int>(coldest[static_cast<size_t>(row)].size());
    }

    /** The coldest day of a range of the table: 2 to the power of row days, from a day on. */
    int answer(int row, int from) const {
        return coldest[static_cast<size_t>(row)][static_cast<size_t>(from)];
    }

    int coldest_day(int from, int to) const;

private:
    int colder(int day, int later) const {
        return temperature(later) < temperature(day) ? later : day;
    }

    void fill(int k);

    std::vector<int> temperatures;
    std::vector<std::vector<int>> coldest;      /* coldest[k][i]: the coldest of the 2 to the power of k days from i on */
};

#endif

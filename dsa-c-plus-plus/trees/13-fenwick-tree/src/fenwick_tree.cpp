/** The Fenwick tree's operations. */
#include "fenwick_tree.hpp"

#include <stdexcept>

FenwickTree::FenwickTree(int days) {
    if (days < 0) {
        throw std::invalid_argument("the number of days must not be negative");
    }
    entries.assign(static_cast<size_t>(days) + 1, 0);
}

void FenwickTree::check(int day, int first) const {
    if (day < first || day > size()) {
        throw std::out_of_range("there is no such day");
    }
}

long long FenwickTree::entry(int i) const {
    check(i, 1);
    return entries[static_cast<size_t>(i)];
}

void FenwickTree::add(int day, long long amount) {
    check(day, 1);
    for (int i = day; i <= size(); i += covers(i)) {        /* on to the next entry that covers the day */
        entries[static_cast<size_t>(i)] += amount;
    }
}

long long FenwickTree::total(int day) const {
    check(day, 0);
    long long total = 0;
    for (int i = day; i > 0; i -= covers(i)) {              /* back to the day before this entry begins */
        total += entries[static_cast<size_t>(i)];
    }
    return total;
}

long long FenwickTree::sum(int from, int to) const {
    check(from, 1);
    check(to, from);
    return total(to) - total(from - 1);
}

int FenwickTree::day_of_reaching(long long goal) const {
    if (goal <= 0) {
        return 1;
    }
    int width = 1;
    while (width <= size() / 2) {
        width *= 2;
    }
    int day = 0;                                /* the goal is not yet reached on this day */
    for (; width > 0; width /= 2) {
        if (day + width <= size() && entries[static_cast<size_t>(day + width)] < goal) {
            day += width;
            goal -= entries[static_cast<size_t>(day)];
        }
    }
    return day + 1;
}

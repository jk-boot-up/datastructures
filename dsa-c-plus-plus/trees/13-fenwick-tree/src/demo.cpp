/** Follows a step counter: how far have I walked so far, when any day may still change? */
#include <iostream>

#include "costs.hpp"
#include "fenwick_tree.hpp"

static const int DAYS = 365;

static void print_entries(const FenwickTree &walked) {
    for (int i = 1; i <= walked.size(); i++) {
        std::cout << (i > 1 ? " " : "") << walked.entry(i);
    }
    std::cout << '\n';
}

/** How many entries make up the total up to a day. */
static int entries_read(int day) {
    int n = 0;
    for (int i = day; i > 0; i -= FenwickTree::covers(i)) {
        n++;
    }
    return n;
}

/** How many entries cover a day. */
static int entries_changed(int day, int days) {
    int n = 0;
    for (int i = day; i <= days; i += FenwickTree::covers(i)) {
        n++;
    }
    return n;
}

int main() {
    std::cout << "How far so far?\n";
    std::cout << "  a watch counts steps, in thousands, on each of eight days: 4 7 3 6 5 8 2 9\n";
    std::cout << "  running totals say at once how far it was up to any day: 4 11 14 20 25 33 35 44\n";
    std::cout << "  but a walk that is added late to day 3 changes six of them\n";

    std::cout << "\nTotals of a few days each\n";
    FenwickTree walked(8);
    int day = 1;
    for (int thousands : {4, 7, 3, 6, 5, 8, 2, 9}) {
        walked.add(day++, thousands);
    }
    std::cout << "  so let each entry cover only the last few days: ";
    print_entries(walked);
    std::cout << "  entries 1, 3, 5 and 7 cover one day, 2 and 6 cover two, 4 covers four, and 8 all eight\n";
    std::cout << "  the rule: the largest power of two that divides the number of the day\n";

    std::cout << "\nThe total up to a day\n";
    std::cout << "  total(7) = " << walked.total(7) << ", from " << entries_read(7) << " entries: 7 covers day 7, 6 covers days 5 and 6, 4 covers days 1 to 4\n";
    std::cout << "  sum(3, 6) = " << walked.sum(3, 6) << ": the total of day 6 without the total of day 2\n";

    std::cout << "\nA walk added late\n";
    walked.add(3, 2);
    std::cout << "  two thousand more on day 3 changes " << entries_changed(3, 8) << " entries, 3, 4 and 8: ";
    print_entries(walked);
    std::cout << "  total(7) = " << walked.total(7) << '\n';

    std::cout << "\nWhen was the goal reached?\n";
    std::cout << "  30 thousand steps were reached on day " << walked.day_of_reaching(30) << ": " << walked.total(5) << " after day 5, " << walked.total(6) << " after day 6\n";

    std::cout << "\nGood days and bad days\n";
    static long totals[DAYS], adds[DAYS], running[DAYS];
    for (int i = 1; i <= DAYS; i++) {
        totals[i - 1] = entries_read(i);
        adds[i - 1] = entries_changed(i, DAYS);
        running[i - 1] = DAYS - i + 1;
    }
    std::cout << "  a year of 365 days, asked and changed on each day\n";
    print_costs("running totals, one change", running, DAYS, "numbers changed");
    print_costs("this tree, one change", adds, DAYS, "entries changed");
    print_costs("this tree, one total", totals, DAYS, "entries read, where running totals read 1");
    std::cout << "  add and total: best O(1), average and worst O(log n)\n";
    std::cout << "  space: O(n), one number for each day, and one more that is not used\n";
    std::cout << "  it cannot find the best day of a week: a largest value cannot be taken away again\n";
    std::cout << "  already in C++: nothing; std::partial_sum only makes plain running totals\n";
    return 0;
}

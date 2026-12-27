/** Follows a weather station: how much rain fell between any two days, when old numbers may be corrected. */
#include <iostream>
#include <vector>

#include "costs.hpp"
#include "segment_tree.hpp"

static const int DAYS = 365;

/** Prints one row of the tree, from its first node. */
static void row(const char *label, const SegmentTree &rain, int first) {
    std::cout << "  " << label;
    for (int node = first; node < 2 * first; node++) {
        std::cout << (node > first ? " " : "") << rain.sum_at(node);
    }
    std::cout << '\n';
}

static void rows(const SegmentTree &rain) {
    row("the days:         ", rain, 8);
    row("two days each:    ", rain, 4);
    row("four days each:   ", rain, 2);
    row("all eight:        ", rain, 1);
}

/** How many ready sums make up the answer for a stretch. */
static int pieces(const SegmentTree &tree, int from, int to) {
    int n = 0;
    for (int left = tree.leaves() + from, right = tree.leaves() + to; left <= right; left /= 2, right /= 2) {
        if (left % 2 == 1) {
            left++;
            n++;
        }
        if (right % 2 == 0) {
            right--;
            n++;
        }
    }
    return n;
}

int main() {
    std::cout << "Rain between any two days\n";
    std::cout << "  a weather station writes down the rain of each day, in millimetres: 3 0 5 2 8 1 0 4\n";
    std::cout << "  how much fell from day 1 to day 6, counting from 0? adding up six numbers is easy\n";
    std::cout << "  for a whole year, and thousands of such questions, it is a lot of adding\n";
    std::cout << "  running totals answer at once, but one corrected day changes every total after it\n";

    std::cout << "\nSums of pairs, and pairs of those\n";
    SegmentTree rain({3, 0, 5, 2, 8, 1, 0, 4});
    rows(rain);

    std::cout << "\nA few ready sums make the answer\n";
    std::cout << "  sum(1, 6) = " << rain.sum(1, 6) << ", from " << pieces(rain, 1, 6) << " sums: day 1, days 2 and 3, days 4 and 5, day 6\n";
    std::cout << "  sum(4, 7) = " << rain.sum(4, 7) << ", from " << pieces(rain, 4, 7) << ": the second half is ready\n";

    std::cout << "\nA correction\n";
    rain.set(2, 7);
    std::cout << "  day 2 was 7, not 5, so one number changes in each row\n";
    rows(rain);
    std::cout << "  sum(1, 6) = " << rain.sum(1, 6) << '\n';

    std::cout << "\nThe wettest day\n";
    std::cout << "  keep the largest of each pair as well, and the same steps find it\n";
    std::cout << "  largest(0, 3) = " << rain.largest(0, 3) << ", largest(0, 7) = " << rain.largest(0, 7) << '\n';
    std::cout << "  running totals cannot do this: a largest value cannot be taken away again\n";

    std::cout << "\nGood days and bad days\n";
    SegmentTree tree(std::vector<int>(DAYS, 1));
    static long plain[DAYS * (DAYS + 1) / 2], costs[DAYS * (DAYS + 1) / 2];
    int n = 0;
    for (int from = 0; from < DAYS; from++) {
        for (int to = from; to < DAYS; to++) {
            plain[n] = to - from + 1;
            costs[n++] = pieces(tree, from, to);
        }
    }
    std::cout << "  all " << n << " questions about a year of 365 days\n";
    print_costs("adding up the days", plain, n, "numbers added");
    print_costs("with the tree", costs, n, "numbers added");
    std::cout << "  sum and largest: best O(1), average and worst O(log n)\n";
    int levels = 0;
    for (int node = tree.leaves(); node >= 1; node /= 2) {
        levels++;
    }
    std::cout << "  set: always O(log n), one number in each of the " << levels << " rows; building: O(n)\n";
    std::cout << "  call stack: one call for each row, " << levels << " deep for a year\n";
    std::cout << "  space: O(n), here " << 2 * tree.leaves() << " sums for 365 days, since the lowest row has " << tree.leaves() << " places\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}

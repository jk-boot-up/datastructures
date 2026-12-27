/** Follows a weather station: how much rain fell between any two days, when old numbers may be corrected. */
#include <stdio.h>

#include "costs.h"
#include "segment_tree.h"

enum { DAYS = 365, QUESTIONS = DAYS * (DAYS + 1) / 2 };

/** Prints one row of the tree, from its first node. */
static void row(const char *label, const SegmentTree *rain, int first) {
    printf("  %s", label);
    for (int node = first; node < 2 * first; node++) {
        printf("%s%lld", node > first ? " " : "", rain->nodes[node].sum);
    }
    printf("\n");
}

static void rows(const SegmentTree *rain) {
    row("the days:         ", rain, 8);
    row("two days each:    ", rain, 4);
    row("four days each:   ", rain, 2);
    row("all eight:        ", rain, 1);
}

static long long sum_of(const SegmentTree *tree, int from, int to) {
    long long answer = 0;
    sum(tree, from, to, &answer);
    return answer;
}

static int largest_of(const SegmentTree *tree, int from, int to) {
    int answer = 0;
    largest(tree, from, to, &answer);
    return answer;
}

/** How many ready sums make up the answer for a stretch. */
static int pieces(const SegmentTree *tree, int from, int to) {
    int n = 0;
    for (int left = tree->leaves + from, right = tree->leaves + to; left <= right; left /= 2, right /= 2) {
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

int main(void) {
    printf("Rain between any two days\n");
    printf("  a weather station writes down the rain of each day, in millimetres: 3 0 5 2 8 1 0 4\n");
    printf("  how much fell from day 1 to day 6, counting from 0? adding up six numbers is easy\n");
    printf("  for a whole year, and thousands of such questions, it is a lot of adding\n");
    printf("  running totals answer at once, but one corrected day changes every total after it\n");

    printf("\nSums of pairs, and pairs of those\n");
    SegmentTree rain;
    create(&rain, (int[]) {3, 0, 5, 2, 8, 1, 0, 4}, 8);
    rows(&rain);

    printf("\nA few ready sums make the answer\n");
    printf("  sum from 1 to 6: %lld, from %d sums: day 1, days 2 and 3, days 4 and 5, day 6\n", sum_of(&rain, 1, 6), pieces(&rain, 1, 6));
    printf("  sum from 4 to 7: %lld, from %d: the second half is ready\n", sum_of(&rain, 4, 7), pieces(&rain, 4, 7));

    printf("\nA correction\n");
    set(&rain, 2, 7);
    printf("  day 2 was 7, not 5, so one number changes in each row\n");
    rows(&rain);
    printf("  sum from 1 to 6: %lld\n", sum_of(&rain, 1, 6));

    printf("\nThe wettest day\n");
    printf("  keep the largest of each pair as well, and the same steps find it\n");
    printf("  largest from 0 to 3: %d, largest from 0 to 7: %d\n", largest_of(&rain, 0, 3), largest_of(&rain, 0, 7));
    printf("  running totals cannot do this: a largest value cannot be taken away again\n");
    destroy(&rain);

    printf("\nGood days and bad days\n");
    static int year[DAYS];
    static long plain[QUESTIONS], costs[QUESTIONS];
    SegmentTree tree;
    create(&tree, year, DAYS);
    int n = 0;
    for (int from = 0; from < DAYS; from++) {
        for (int to = from; to < DAYS; to++) {
            plain[n] = to - from + 1;
            costs[n++] = pieces(&tree, from, to);
        }
    }
    printf("  all %d questions about a year of 365 days\n", n);
    print_costs("adding up the days", plain, n, "numbers added");
    print_costs("with the tree", costs, n, "numbers added");
    printf("  sum and largest: best O(1), average and worst O(log n)\n");
    int levels = 0;
    for (int node = tree.leaves; node >= 1; node /= 2) {
        levels++;
    }
    printf("  set: always O(log n), one number in each of the %d rows; building: O(n)\n", levels);
    printf("  call stack: one call for each row, %d deep for a year\n", levels);
    printf("  space: O(n), here %d sums for 365 days, since the lowest row has %d places\n", 2 * tree.leaves, tree.leaves);
    printf("  already in C: nothing\n");
    destroy(&tree);
    return 0;
}

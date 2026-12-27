/** Follows a step counter: how far have I walked so far, when any day may still change? */
#include <stdio.h>

#include "costs.h"
#include "fenwick_tree.h"

enum { DAYS = 365 };

static void print_entries(const FenwickTree *walked) {
    for (int i = 1; i <= walked->size; i++) {
        printf("%s%lld", i > 1 ? " " : "", walked->entries[i]);
    }
    printf("\n");
}

static long long total_of(const FenwickTree *tree, int day) {
    long long answer = 0;
    total(tree, day, &answer);
    return answer;
}

/** How many entries make up the total up to a day. */
static int entries_read(int day) {
    int n = 0;
    for (int i = day; i > 0; i -= covers(i)) {
        n++;
    }
    return n;
}

/** How many entries cover a day. */
static int entries_changed(int day, int days) {
    int n = 0;
    for (int i = day; i <= days; i += covers(i)) {
        n++;
    }
    return n;
}

int main(void) {
    printf("How far so far?\n");
    printf("  a watch counts steps, in thousands, on each of eight days: 4 7 3 6 5 8 2 9\n");
    printf("  running totals say at once how far it was up to any day: 4 11 14 20 25 33 35 44\n");
    printf("  but a walk that is added late to day 3 changes six of them\n");

    printf("\nTotals of a few days each\n");
    static const int THOUSANDS[] = {4, 7, 3, 6, 5, 8, 2, 9};
    FenwickTree walked;
    create(&walked, 8);
    for (int i = 0; i < 8; i++) {
        add(&walked, i + 1, THOUSANDS[i]);
    }
    printf("  so let each entry cover only the last few days: ");
    print_entries(&walked);
    printf("  entries 1, 3, 5 and 7 cover one day, 2 and 6 cover two, 4 covers four, and 8 all eight\n");
    printf("  the rule: the largest power of two that divides the number of the day\n");

    printf("\nThe total up to a day\n");
    long long four_days = 0;
    sum(&walked, 3, 6, &four_days);
    printf("  total up to day 7: %lld, from %d entries: 7 covers day 7, 6 covers days 5 and 6, 4 covers days 1 to 4\n", total_of(&walked, 7), entries_read(7));
    printf("  sum from day 3 to 6: %lld, the total of day 6 without the total of day 2\n", four_days);

    printf("\nA walk added late\n");
    add(&walked, 3, 2);
    printf("  two thousand more on day 3 changes %d entries, 3, 4 and 8: ", entries_changed(3, 8));
    print_entries(&walked);
    printf("  total up to day 7: %lld\n", total_of(&walked, 7));

    printf("\nWhen was the goal reached?\n");
    printf("  30 thousand steps were reached on day %d: %lld after day 5, %lld after day 6\n", day_of_reaching(&walked, 30), total_of(&walked, 5), total_of(&walked, 6));
    destroy(&walked);

    printf("\nGood days and bad days\n");
    static long totals[DAYS], adds[DAYS], running[DAYS];
    for (int i = 1; i <= DAYS; i++) {
        totals[i - 1] = entries_read(i);
        adds[i - 1] = entries_changed(i, DAYS);
        running[i - 1] = DAYS - i + 1;
    }
    printf("  a year of 365 days, asked and changed on each day\n");
    print_costs("running totals, one change", running, DAYS, "numbers changed");
    print_costs("this tree, one change", adds, DAYS, "entries changed");
    print_costs("this tree, one total", totals, DAYS, "entries read, where running totals read 1");
    printf("  add and total: best O(1), average and worst O(log n)\n");
    printf("  space: O(n), one number for each day, and one more that is not used\n");
    printf("  it cannot find the best day of a week: a largest value cannot be taken away again\n");
    printf("  already in C: nothing\n");
    return 0;
}

/** Follows a weather station's week of temperatures: read, searched, corrected, and grown out of. */
#include <stdio.h>

#include "child.h"
#include "costs.h"
#include "static_array.h"

typedef StaticArray Week;

static const int WEEK[] = {21, 23, 19, 25, 24, 22, 20};

static void make_week(Week *a) {
    create(a, 10);
    for (int i = 0; i < 7; i++) {
        insert_at(a, i, WEEK[i]);
    }
}

static void show(const char *label, const Week *a) {
    printf("%s", label);
    traverse(a);
}

/** The comparisons binary search makes to find position at among n: count the halvings. */
static int halvings_to(int at, int n) {
    int low = 0, high = n - 1, looks = 1;
    while (low + (high - low) / 2 != at) {
        int mid = low + (high - low) / 2;
        if (mid < at) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
        looks++;
    }
    return looks;
}

static void search_a_million(void) {
    Week big;
    int missing = -1;
    create(&big, 1000000);
    big.n = 1000000;
    for (int i = 0; i < big.n; i++) {
        update(&big, i, i);
    }
    linear_search(&big, missing);
    destroy(&big);
}

int main(void) {
    Week a;
    printf("The total, one day at a time\n");
    make_week(&a);
    show("  ", &a);
    printf("  sum(from Monday) = %d + sum(from Tuesday), and so on until no days are left: 0\n", WEEK[0]);
    printf("  sum() = %ld, with %d calls waiting on the call stack at the deepest point\n", sum(&a), a.n + 1);

    printf("\nWhich day was the hottest?\n");
    int max = find_max(&a);
    printf("  find_max: index %d, %d C, after %d comparisons\n", max, a.arr[max], a.n - 1);

    printf("\nWhich day was 24 degrees?\n");
    int at = linear_search(&a, 24);
    printf("  linear search: index %d after %d comparisons\n", at, at + 1);
    static const int IN_ORDER[] = {19, 20, 21, 23, 24, 25, 26};
    Week sorted;
    create(&sorted, 10);
    for (int i = 0; i < 7; i++) {
        insert_at(&sorted, i, IN_ORDER[i]);
    }
    printf("  a sorted copy: ");
    traverse(&sorted);
    int found = binary_search(&sorted, 24);
    printf("  binary search: index %d after %d comparisons, because each one halves what is left\n", found, halvings_to(found, 7));
    destroy(&sorted);

    printf("\nA reading left out, and a reading that was wrong\n");
    int extra = 18, gone;
    insert_at(&a, 2, extra);
    printf("  insert_at 2: %d shifts%s", a.n - 1 - 2, ", one call each: ");
    show("", &a);
    delete_at(&a, 0, &gone);
    printf("  delete_at 0: %d shifts%s", a.n, ", one call each: ");
    show("", &a);
    reverse(&a);
    printf("  reverse: %d swaps, from the ends inward: ", a.n / 2);
    show("", &a);

    printf("\nNo room left\n");
    Status status;
    do {
        status = insert_at(&a, a.n, extra);
    } while (status == STATUS_OK);
    printf("  insert_at with %d of %d in use: %s\n", a.n, a.capacity, status == STATUS_OVERFLOW ? "overflow" : "error");
    destroy(&a);

    printf("\nA million readings\n");
    printf("  binary search: at most 20 calls deep, because 1,000,000 can be halved only 20 times\n");
    printf("  linear search: %s\n", run_in_child(search_a_million));
    printf("  a loop does the same search with one variable, so long arrays are walked with loops\n");

    printf("\nGood days and bad days\n");
    long linear[7], binary[7], insert[8], delete[7];
    for (int i = 0; i < 7; i++) {
        linear[i] = i + 1;                  /* found at index i after i + 1 comparisons */
        binary[i] = halvings_to(i, 7);
        delete[i] = 7 - 1 - i;              /* everything after index i shifts */
    }
    for (int pos = 0; pos <= 7; pos++) {
        insert[pos] = 7 - pos;              /* everything from pos onwards shifts */
    }
    print_costs("linear search", linear, 7, "comparisons");
    print_costs("binary search", binary, 7, "comparisons");
    print_costs("insert", insert, 8, "shifts");
    print_costs("delete", delete, 7, "shifts");
    printf("  get and update: 1 step in every case\n");
    printf("  extra space: one call-stack frame for each comparison or shift\n");
    printf("  already in C: the array itself, and qsort and bsearch in stdlib.h\n");
    return 0;
}

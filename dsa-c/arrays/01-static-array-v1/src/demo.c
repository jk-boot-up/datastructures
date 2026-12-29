/** Follows a weather station's week of temperatures: read, searched, corrected, and grown out of. */
#include <stdio.h>

#include "costs.h"
#include "static_array.h"

typedef StaticArray Week;
#include "week.h"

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

int main(void) {
    Week a;
    printf("A week in seven variables\n");
    WeekInVariables by_hand = {21, 23, 19, 25, 24, 22, 20};
    printf("  mon=21 tue=23 wed=19 thu=25 fri=24 sat=22 sun=20\n");
    printf("  the hottest day needs 6 comparisons written out by hand: %d C\n", hottest(&by_hand));
    printf("  and a month would need 31 variables\n");

    printf("\nThe same week in one array\n");
    make_week(&a);
    show("  ", &a);
    printf("  capacity %d, n = %d, %zu bytes in one block\n", a.capacity, a.n, (size_t) a.capacity * sizeof(int));
    int thursday;
    get(&a, 3, &thursday);
    printf("  arr[3] is at base + 3 x %zu = base + %zu: computed, not searched; %d C\n", sizeof(int), 3 * sizeof(int), thursday);

    printf("\nWhich day was the hottest?\n");
    int max = find_max(&a);
    printf("  find_max: index %d, %d C, after %d comparisons\n", max, a.arr[max], a.n - 1);

    printf("\nWhich day was 24 degrees?\n");
    int at = linear_search(&a, 24);
    printf("  linear search: index %d after %d comparisons\n", at, at + 1);
    static const int IN_ORDER[] = {19, 20, 21, 22, 23, 24, 25};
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
    printf("  insert_at 2: %d shifts%s", a.n - 1 - 2, ": ");
    show("", &a);
    delete_at(&a, 0, &gone);
    printf("  delete_at 0: %d shifts%s", a.n, ": ");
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
    Week month;
    copy_with_capacity(&a, &month, 31);
    printf("  a month needs a new array of 31, and %d copies\n", month.n);
    destroy(&month);
    destroy(&a);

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
    printf("  extra space: O(1); the array itself is O(capacity)\n");
    printf("  already in C: the array itself, and qsort and bsearch in stdlib.h\n");
    return 0;
}

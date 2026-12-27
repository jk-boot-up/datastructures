/** Follows a weather station's week of temperatures: read, searched, corrected, and grown out of. */
#include <stdio.h>

#include "child.h"
#include "costs.h"
#include "elements.h"
#include "generic_array.h"

typedef GenericArray Week;

static const int WEEK[] = {21, 23, 19, 25, 24, 22, 20};
static const char *DAYS[] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};

static Reading reading(const char *day, int celsius) {
    Reading r;
    snprintf(r.day, sizeof r.day, "%s", day);
    r.celsius = celsius;
    return r;
}

/* Comparison functions that count their calls: the array never knows it is being watched. */
static int calls = 0;

static int counting_compare_reading(const void *a, const void *b) {
    calls++;
    return compare_reading(a, b);
}

static int counting_compare_int(const void *a, const void *b) {
    calls++;
    return compare_int(a, b);
}

static void make_week(Week *a) {
    create(a, 10, sizeof(Reading));
    for (int i = 0; i < 7; i++) {
        Reading r = reading(DAYS[i], WEEK[i]);
        insert_at(a, i, &r);
    }
}

static void show(const char *label, const Week *a) {
    printf("%s", label);
    traverse(a, print_reading);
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
    create(&big, 1000000, sizeof(int));
    big.n = 1000000;
    for (int i = 0; i < big.n; i++) {
        update(&big, i, &i);
    }
    linear_search(&big, &missing, compare_int);
    destroy(&big);
}

int main(void) {
    Week a;
    printf("Numbers that have lost their days\n");
    Week temperatures, names;
    create(&temperatures, 10, sizeof(int));
    create(&names, 10, sizeof(const char *));
    for (int i = 0; i < 7; i++) {
        insert_at(&temperatures, i, &WEEK[i]);
        insert_at(&names, i, &DAYS[i]);
    }
    printf("  temperatures: ");
    traverse(&temperatures, print_int);
    printf("  days, in a second array: ");
    traverse(&names, print_name);
    printf("  sort or shorten one and forget the other, and every day has the wrong temperature\n");
    printf("  one array type holds both: it is told only the size of an element, %zu bytes and %zu bytes\n",
           temperatures.elem_size, names.elem_size);
    destroy(&temperatures);
    destroy(&names);

    printf("\nOne array of whole readings\n");
    make_week(&a);
    show("  ", &a);
    printf("  each reading is %zu bytes, so reading 3 starts at data + 3 x %zu = data + %zu: 1 step\n",
           a.elem_size, a.elem_size, 3 * a.elem_size);
    printf("  void * is never checked: inserting an int here would compile, and store nonsense\n");

    printf("\nWhich day was the hottest?\n");
    int max = find_max(&a, counting_compare_reading);
    printf("  find_max: index %d, ", max);
    print_reading(element_at(&a, max));
    printf(", after %d comparisons\n", calls);
    printf("  \"hottest\" is decided by compare_reading, which is handed to find_max; qsort works the same way\n");

    printf("\nWhich day was 24 degrees?\n");
    Reading friday = reading("Fri", 24);
    calls = 0;
    int at = linear_search(&a, &friday, counting_compare_reading);
    printf("  linear search: index %d after %d comparisons\n", at, calls);
    static const int IN_ORDER[] = {19, 20, 21, 23, 24, 25, 26};
    Week sorted;
    create(&sorted, 10, sizeof(int));
    for (int i = 0; i < 7; i++) {
        insert_at(&sorted, i, &IN_ORDER[i]);
    }
    printf("  a sorted copy: ");
    traverse(&sorted, print_int);
    calls = 0;
    int found = binary_search(&sorted, &IN_ORDER[4], counting_compare_int);
    printf("  binary search: index %d after %d comparisons, because each one halves what is left\n", found, calls);
    destroy(&sorted);

    printf("\nA reading left out, and a reading that was wrong\n");
    Reading extra = reading("Wed", 18), gone;
    insert_at(&a, 2, &extra);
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
        status = insert_at(&a, a.n, &extra);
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
    printf("  already in C: qsort and bsearch take exactly this: a block, an element size and a compare function\n");
    return 0;
}

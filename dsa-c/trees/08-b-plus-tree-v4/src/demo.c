/** Follows a bank that is asked for every payment between two days of the year. */
#include <stdio.h>

#include "b_plus_tree.h"
#include "costs.h"

enum { N = 1000 };

/** A day of the year: a type of our own, ordered by month and then by day. */
typedef struct {
    int month;
    int day;
} Day;

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

static int compare_days(const void *a, const void *b) {
    const Day *x = a, *y = b;
    return x->month != y->month ? x->month - y->month : x->day - y->day;
}

static void add_up(const void *key, const void *value, void *total) {
    (void) key;
    *(int *) total += *(const int *) value;
}

/* The tree keeps addresses, so the demo's numbers live here: the address of NUMBER[n] stands for n. */
static int NUMBER[N];
#define KEY(n) (&NUMBER[n])

static int number_of(const void *key) {
    return *(const int *) key;
}

/** Writes a page of entries as [its days], and a page of signposts as (page signpost page ...). */
static void shape(const struct node *node) {
    int lowest = node->below == NULL;
    printf(lowest ? "[" : "(");
    for (int i = 0; i <= node->count; i++) {
        if (!lowest) {
            shape(node->below[i]);
            printf(i < node->count ? " " : "");
        }
        if (i < node->count) {
            printf("%d%s", number_of(node->keys[i]), lowest && i == node->count - 1 ? "" : " ");
        }
    }
    printf(lowest ? "]" : ")");
}

static void show(const char *label, const BPlusTree *tree) {
    printf("  %s", label);
    shape(tree->root);
    printf("\n");
}

static void print(const void *day, const void *payment, void *comma) {
    const char **before = comma;
    printf("%s%d %s", *before, number_of(day), (const char *) payment);
    *before = ", ";
}

static void show_range(const char *label, const BPlusTree *tree, int from, int to) {
    const char *comma = "";
    printf("  %s", label);
    range(tree, KEY(from), KEY(to), print, &comma);
    printf("\n");
}

/** The pages a range opens: one in each row down to the first day, and then along the lowest row past the last. */
static int opened(const BPlusTree *tree, int from, int to) {
    int n = 1;
    const struct node *node = tree->root;
    while (node->below != NULL) {
        int i = 0;
        while (i < node->count && number_of(node->keys[i]) <= from) {
            i++;
        }
        node = node->below[i];
        n++;
    }
    while (node->next != NULL && (node->count == 0 || number_of(node->keys[node->count - 1]) <= to)) {
        node = node->next;
        n++;
    }
    return n;
}

static void skip(const void *day, const void *payment, void *context) {
    (void) day;
    (void) payment;
    (void) context;
}

int main(void) {
    for (int i = 0; i < N; i++) {
        NUMBER[i] = i;
    }
    printf("Everything from this day to that day\n");
    printf("  a bank keeps every payment under its day of the year, 1 to 365\n");
    printf("  people rarely ask for one payment; they ask for all of them between two days\n");
    printf("  so finding the first one must be quick, and so must going on to the next, and the next\n");

    printf("\nPages, and signposts to pages\n");
    BPlusTree tree;
    create(&tree, 3, compare_int);
    put(&tree, KEY(12), "books");
    put(&tree, KEY(5), "rent");
    put(&tree, KEY(20), "shoes");
    show("our pages are small, with room for 3 payments: ", &tree);
    put(&tree, KEY(33), "bread");
    show("day 33 does not fit, so the page is split: ", &tree);
    printf("  the 12 at the top is only a signpost, before 12 to the left, from 12 on to the right\n");
    printf("  the payment of day 12 is still below, with all the others\n");

    printf("\nMore payments\n");
    put(&tree, KEY(36), "rent");
    put(&tree, KEY(41), "train");
    put(&tree, KEY(48), "lamp");
    put(&tree, KEY(54), "soap");
    put(&tree, KEY(64), "rent");
    put(&tree, KEY(70), "chair");
    show("", &tree);
    printf("  every payment is in the lowest row, and each page there points to the page after it\n");

    printf("\nOne day\n");
    const void *payment = NULL;
    get(&tree, KEY(41), &payment);
    printf("  get 41: %s, after opening %d pages, one in each row\n", (const char *) payment, height(&tree));
    printf("  get 42: %s\n", get(&tree, KEY(42), &payment) == STATUS_NOT_FOUND ? "nothing" : "something");

    printf("\nFrom day 30 to day 60\n");
    show_range("", &tree, 30, 60);
    printf("  %d pages opened: %d on the way down, and the others by reading on to the next page\n", opened(&tree, 30, 60), height(&tree));

    printf("\nA payment taken back\n");
    delete_key(&tree, KEY(36));
    show("without 36: ", &tree);
    delete_key(&tree, KEY(41));
    delete_key(&tree, KEY(48));
    show("without 41 and 48: ", &tree);
    printf("  a signpost may keep a day that is gone, because it still points the right way\n");
    show_range("from 1 to 365: ", &tree, 1, 365);
    destroy(&tree);

    printf("\nAny key with an order, and any value\n");
    static const Day DAYS[] = {{3, 1}, {2, 14}, {3, 9}, {4, 1}, {3, 31}};
    static const int AMOUNTS[] = {700, 25, 60, 700};
    BPlusTree amounts;
    create(&amounts, 3, compare_days);
    for (int i = 0; i < 4; i++) {
        put(&amounts, &DAYS[i], &AMOUNTS[i]);
    }
    int total = 0;
    int payments = range(&amounts, &DAYS[0], &DAYS[4], add_up, &total);
    printf("  structs as keys and numbers as values: %d payments in March, %d in total\n", payments, total);
    destroy(&amounts);

    printf("\nGood days and bad days\n");
    static long opens[N];
    BPlusTree year;
    create(&year, 99, compare_int);
    for (int i = 0; i < N; i++) {
        put(&year, KEY(i), "p");
    }
    for (int i = 0; i < N; i++) {
        opens[i] = opened(&year, i, i - 1);     /* an empty range: only the way down */
    }
    print_costs("1,000 payments, up to 99 on a page, finding one", opens, N, "pages opened");
    printf("  get, put and delete: O(log n) in every case, since the entries are always in the lowest row\n");
    int read = range(&year, KEY(400), KEY(599), skip, NULL);
    printf("  reading %d in a row opens %d pages; finding each one on its own would open %d\n", read, opened(&year, 400, 599), read * height(&year));
    printf("  a range of m entries: O(log n + m)\n");
    printf("  call stack: one call for each row, %d deep here, so it cannot overflow\n", height(&year));
    printf("  space: O(n) for the entries, and a few signposts more\n");
    printf("  already in C: nothing; most databases use B+ trees for this question\n");
    destroy(&year);
    return 0;
}

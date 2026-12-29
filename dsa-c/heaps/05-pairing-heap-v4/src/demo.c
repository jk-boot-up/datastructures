/** Follows a help desk that must always know which request is the next to be answered. */
#include <stdio.h>

#include "child.h"
#include "costs.h"
#include "mixed.h"
#include "pairing_heap.h"

/** A request and the minutes until it must be answered: a type of our own, ordered by the minutes. */
typedef struct {
    const char *from;
    int minutes;
} Request;

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

static int compare_requests(const void *a, const void *b) {
    return compare_int(&((const Request *) a)->minutes, &((const Request *) b)->minutes);
}

/* The heap keeps addresses, so the numbers live here: the address of NUMBER[n] stands for n. */
static int NUMBER[1000];
#define ELEMENT(n) (&NUMBER[n])

static int number_of(const void *element) {
    return *(const int *) element;
}

static void fill(PairingHeap *desk, const int *minutes, int n) {
    create(desk, compare_int);
    for (int i = 0; i < n; i++) {
        insert(desk, ELEMENT(minutes[i]));
    }
}

/** Writes a node with the ones below it in brackets: value(below below). */
static void shape(const struct node *node) {
    printf("%d", number_of(node->value));
    for (const struct node *below = node->below; below != NULL; below = below->next) {
        printf("%c", below == node->below ? '(' : ' ');
        shape(below);
    }
    if (node->below != NULL) {
        printf(")");
    }
}

static void show(const char *label, const PairingHeap *desk) {
    printf("  %s", label);
    shape(desk->root);
    printf("\n");
}

/** To join a row of n nodes to one heap takes n - 1 comparisons, in whatever order they are joined. */
static long comparisons_to_remove(const PairingHeap *desk) {
    long row = 0;
    for (const struct node *node = desk->root->below; node != NULL; node = node->next) {
        row++;
    }
    return row == 0 ? 0 : row - 1;
}

static void answer_after_a_long_row(void) {
    PairingHeap deep;
    const void *first;
    fill(&deep, NULL, 0);
    for (int i = 0; i < 1000000; i++) {
        insert(&deep, ELEMENT(0));
    }
    remove_first(&deep, &first);
    destroy(&deep);
}

int main(void) {
    enum { N = 1000 };
    for (int i = 0; i < N; i++) {
        NUMBER[i] = i;
    }
    printf("A help desk on a busy day\n");
    printf("  each request has some minutes left until it must be answered, and the one with the fewest is next\n");
    printf("  requests pour in all the time, so taking one in must be quick\n");
    printf("  the idea: do as little as possible now, and tidy up only when a request is answered\n");

    printf("\nA new request is one comparison\n");
    PairingHeap desk, other;
    fill(&desk, (int[]) {5, 8}, 2);
    show("requests with 5 and 8 minutes, as top(those below): ", &desk);
    insert(&desk, ELEMENT(3));
    show("one with 3 minutes comes in, is compared with the top, and goes above it: ", &desk);
    insert(&desk, ELEMENT(9));
    insert(&desk, ELEMENT(6));
    insert(&desk, ELEMENT(7));
    show("9, 6 and 7 come in, and each is hung below the 3: ", &desk);

    printf("\nTwo desks become one\n");
    fill(&other, (int[]) {10, 4}, 2);
    show("the other desk: ", &other);
    merge(&desk, &other);
    printf("  the two tops are compared, and that is all: 1 comparison\n");
    show("", &desk);

    printf("\nThe first one leaves a row\n");
    const void *first;
    long needed = comparisons_to_remove(&desk);
    remove_first(&desk, &first);
    printf("  %d is answered, and 4, 7, 6, 9 and 5 are left in a row\n", number_of(first));
    printf("  first in pairs: 4 with 7, 6 with 9, and 5 stays alone\n");
    printf("  then from the last pair to the first: 5 with 6, and 4 with 5\n");
    printf("  %ld comparisons, and the row is short again: ", needed);
    shape(desk.root);

    printf("\n\nAnswered one after another\n  ");
    for (const char *comma = ""; remove_first(&desk, &first) == STATUS_OK; comma = ", ") {
        printf("%s%d", comma, number_of(first));
    }
    printf("\n");
    destroy(&desk);
    destroy(&other);

    printf("\nAny element with an order\n");
    static const Request ANN = {"Ann", 20}, BEN = {"Ben", 5}, CAT = {"Cat", 10};
    PairingHeap requests;
    create(&requests, compare_requests);
    insert(&requests, &ANN);
    insert(&requests, &BEN);
    insert(&requests, &CAT);
    printf("  a heap of structs: ");
    for (const char *comma = ""; remove_first(&requests, &first) == STATUS_OK; comma = ", then ") {
        const Request *request = first;
        printf("%s%s %d", comma, request->from, request->minutes);
    }
    printf("\n");
    destroy(&requests);

    printf("\nGood days and bad days\n");
    static int order[N];
    static long costs[N];
    mixed_order(order, N);
    PairingHeap many;
    fill(&many, order, N);
    for (int i = 0; i < N; i++) {
        costs[i] = comparisons_to_remove(&many);
        remove_first(&many, &first);
    }
    destroy(&many);
    printf("  call stack: one call for each pair, so %ld deep for the first of 1,000\n", (costs[0] + 1) / 2);
    printf("  1,000 requests come in, in a mixed order: 1 comparison each, and none for the first\n");
    printf("  the first answer after that tidies up everything: %ld comparisons\n", costs[0]);
    print_costs("all 1,000 answers", costs, N, "comparisons");
    printf("  first, insert and merge: O(1), always\n");
    printf("  remove_first: average O(log n) over many answers, worst O(n) for a single one\n");
    printf("  a row of 1,000,000: %s\n", run_in_child(answer_after_a_long_row));
    printf("  space: O(n), two pointers for each request\n");
    printf("  already in C: nothing\n");
    return 0;
}

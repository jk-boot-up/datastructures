/** Follows a satnav that knows a time for each town, and finds better times as it checks the roads. */
#include <stdio.h>

#include "costs.h"
#include "fibonacci_heap.h"
#include "mixed.h"

enum { HOME, ASH, BAY, COVE, DALE, TOWNS, ROADS = 7 };
static const char *const NAMES[TOWNS] = {"Home", "Ash", "Bay", "Cove", "Dale"};

static const struct {
    int from, to, minutes;
} ROAD[ROADS] = {{HOME, ASH, 4}, {HOME, BAY, 9}, {ASH, BAY, 3}, {ASH, COVE, 8}, {BAY, COVE, 2}, {BAY, DALE, 7}, {COVE, DALE, 3}};

/** The best way found so far: a type of our own, ordered by the minutes, and then by the kilometres. */
typedef struct {
    int minutes;
    int kilometres;
} Way;

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

static int compare_ways(const void *a, const void *b) {
    const Way *x = a, *y = b;
    return x->minutes != y->minutes ? compare_int(&x->minutes, &y->minutes) : compare_int(&x->kilometres, &y->kilometres);
}

/* The heap keeps addresses, so the numbers live here: the address of NUMBER[n] stands for n. */
static int NUMBER[2000];
#define ELEMENT(n) (&NUMBER[n])

static int number_of(const void *element) {
    return *(const int *) element;
}

/** Writes a node with the ones below it in brackets, and a star when it has lost one. */
static void shape(const struct node *node) {
    printf("%d%s", number_of(node->value), node->lost_one ? "*" : "");
    const struct node *below = node->below;
    for (int i = 0; i < node->children; i++) {
        printf("%c", i == 0 ? '(' : ' ');
        shape(below);
        below = below->right;
    }
    if (node->children > 0) {
        printf(")");
    }
}

/** All trees, from the one with the smallest top round the ring. */
static void show(const char *label, const FibonacciHeap *heap) {
    printf("  %s", label);
    shape(heap->first);
    for (const struct node *top = heap->first->right; top != heap->first; top = top->right) {
        printf(" | ");
        shape(top);
    }
    printf("\n");
}

static int trees(const FibonacciHeap *heap) {
    int n = 0;
    const struct node *top = heap->first;
    if (top != NULL) {
        do {
            n++;
            top = top->right;
        } while (top != heap->first);
    }
    return n;
}

/** Each node that is taken off is one more tree. */
static int cuts_to_decrease(FibonacciHeap *heap, struct node *node, int value) {
    int before = trees(heap);
    decrease(heap, node, ELEMENT(value));
    return trees(heap) - before;
}

/** Each joining makes one tree of two. */
static int joined_to_remove(FibonacciHeap *heap) {
    const void *value;
    int before = trees(heap) - 1 + heap->first->children;
    remove_first(heap, &value);
    return before - trees(heap);
}

/** Checks the roads from the nearest town on, and prints each better time. */
static void find_the_way(void) {
    FibonacciHeap open;
    struct node *towns[TOWNS] = {NULL};
    int times[TOWNS] = {0};
    create(&open, compare_int);
    insert(&open, ELEMENT(0), &towns[HOME]);
    while (open.size > 0) {
        int here = 0;
        while (towns[here] != open.first) {
            here++;
        }
        const void *time;
        remove_first(&open, &time);             /* and the node is gone, so nothing may point at it now */
        towns[here] = NULL;
        for (int i = 0; i < ROADS; i++) {
            int to = ROAD[i].to, by_here = number_of(time) + ROAD[i].minutes;
            if (ROAD[i].from != here || (times[to] != 0 && by_here >= times[to])) {
                continue;
            }
            printf("  %s in %d: %s", NAMES[here], number_of(time), NAMES[to]);
            if (times[to] == 0) {
                insert(&open, ELEMENT(by_here), &towns[to]);
                printf(" takes %d\n", by_here);
            } else {
                decrease(&open, towns[to], ELEMENT(by_here));
                printf(" took %d, and this way takes %d\n", times[to], by_here);
            }
            times[to] = by_here;
        }
    }
    printf("  the quickest way to Dale takes %d minutes\n", times[DALE]);
    destroy(&open);
}

int main(void) {
    for (int i = 0; i < 2000; i++) {
        NUMBER[i] = i;
    }
    printf("A satnav looks for the quickest way\n");
    find_the_way();
    printf("  it always goes on from the nearest town, and it often finds a better time for a town it knows\n");
    printf("  so there are few removals, and very many times that become smaller, and those should be quick\n");

    printf("\nA new time is a tree of its own\n");
    static const int TIMES[9] = {3, 12, 7, 15, 9, 20, 11, 18, 14};
    FibonacciHeap heap;
    struct node *nodes[9];
    create(&heap, compare_int);
    for (int i = 0; i < 9; i++) {
        if (insert(&heap, ELEMENT(TIMES[i]), &nodes[i]) != STATUS_OK) {
            return 1;
        }
    }
    show("nine times come in, and each stands alone in a ring: ", &heap);
    printf("  nothing is tidied up; the heap only remembers the smallest, %d\n", number_of(heap.first->value));

    printf("\nTidied up when the first one leaves\n");
    printf("  %d leaves, and trees with equally many right below the top are joined, ", number_of(heap.first->value));
    printf("%d times\n", joined_to_remove(&heap));
    show("as top(those below): ", &heap);

    printf("\nA time becomes smaller\n");
    printf("  the 20 becomes a 6, which is less than the 11 above it, so it is taken off: %d cut\n", cuts_to_decrease(&heap, nodes[5], 6));
    show("", &heap);
    printf("  the star says that the 11 has lost one\n");

    printf("\nNobody loses two\n");
    printf("  the 14 becomes a 5 and is taken off, and the 18 below it comes along\n");
    printf("  the 11 has now lost a second one, so it is taken off as well: %d cuts\n", cuts_to_decrease(&heap, nodes[8], 5));
    show("", &heap);
    printf("  so a tree always keeps many nodes for its height, and the numbers in the proof are the Fibonacci numbers\n");
    printf("  taken out one after another: ");
    const void *first;
    for (const char *comma = ""; remove_first(&heap, &first) == STATUS_OK; comma = ", ") {
        printf("%s%d", comma, number_of(first));
    }
    printf("\n");
    destroy(&heap);

    printf("\nAny element with an order\n");
    static const Way COAST = {50, 40}, HILLS = {45, 60}, COAST_NOW = {45, 38};
    FibonacciHeap ways;
    struct node *coast;
    create(&ways, compare_ways);
    if (insert(&ways, &COAST, &coast) != STATUS_OK || insert(&ways, &HILLS, NULL) != STATUS_OK) {
        return 1;
    }
    const Way *best = ways.first->value;
    printf("  a heap of structs: the best is %d min, %d km\n", best->minutes, best->kilometres);
    decrease(&ways, coast, &COAST_NOW);
    best = ways.first->value;
    printf("  the other way is now just as quick, and shorter, so the best is %d min, %d km\n", best->minutes, best->kilometres);
    destroy(&ways);

    printf("\nGood days and bad days\n");
    enum { N = 1000 };
    static int order[N];
    static long costs[N];
    static struct node *all[N];
    mixed_order(order, N);
    FibonacciHeap big;
    create(&big, compare_int);
    insert(&big, ELEMENT(0), NULL);
    for (int i = 0; i < N; i++) {
        if (insert(&big, ELEMENT(N + order[i]), &all[i]) != STATUS_OK) {
            return 1;
        }
    }
    printf("  1,000 times come in, with nothing to do; the first removal after that joins %d trees\n", joined_to_remove(&big));
    for (int i = 0; i < N; i++) {
        costs[i] = cuts_to_decrease(&big, all[i], order[i]);
    }
    print_costs("each of the 1,000 becomes smaller", costs, N, "cuts");
    for (int i = 0; i < N; i++) {
        costs[i] = joined_to_remove(&big);
    }
    print_costs("all 1,000 are taken out", costs, N, "trees joined");
    destroy(&big);
    printf("  first, insert and merge: O(1); decrease: O(1) on average over many\n");
    printf("  remove_first: average O(log n) over many, worst O(n) for a single one\n");
    printf("  space: O(n), but four pointers, a number and a mark for each element, so simpler heaps are often quicker\n");
    printf("  already in C: nothing\n");
    return 0;
}

/** Follows a treasure hunt: each clue says where the next one is, and the organiser changes the route. */
#include <stdio.h>
#include <string.h>

#include "child.h"
#include "costs.h"
#include "singly_linked_list.h"

/** One clue of the hunt: a type of our own, to show that the list holds any type. */
typedef struct {
    const char *place;
    int metres;
} Clue;

static const Clue OAK = {"oak", 40}, BRIDGE = {"bridge", 120}, BARN = {"barn", 75}, GATE = {"gate", 10},
    WELL = {"well", 60}, POND = {"pond", 5};

static void print_clue(const void *element) {
    const Clue *clue = element;
    printf("%s (%dm)", clue->place, clue->metres);
}

static int equal_clue(const void *a, const void *b) {
    const Clue *x = a, *y = b;
    return strcmp(x->place, y->place) == 0 && x->metres == y->metres;
}

static void print_int(const void *element) {
    printf("%d", *(const int *) element);
}

static int equal_int(const void *a, const void *b) {
    return *(const int *) a == *(const int *) b;
}

static void show(const char *label, const struct node *head) {
    printf("  %s", label);
    display(head, print_clue);
    printf("\n");
}

/** Counts a list of a million nodes, one waiting call for each node. */
static void count_a_million(void) {
    struct node *big = NULL;
    for (int i = 0; i < 1000000; i++) {
        insert_at_beginning(&big, "x");
    }
    int n = count(big);
    printf("  counted %d\n", n);
    destroy(&big);
}

int main(void) {
    printf("A route that keeps changing\n");
    printf("  the clues are at the oak, the bridge and the barn, in that order\n");
    printf("  in an array, a new first clue shifts all 3; in a route of 1,000 clues, all 1,000\n");

    printf("\nEach clue points at the next\n");
    struct node *hunt = NULL;
    insert_at_end(&hunt, &OAK);
    insert_at_end(&hunt, &BRIDGE);
    insert_at_end(&hunt, &BARN);
    show("", hunt);
    printf("  the list is only the pointer head, to ");
    print_clue(hunt->data);
    printf("\n  count = %d: %s\n", count(hunt), "one node, plus the count of the rest");

    printf("\nA new place to start\n");
    insert_at_beginning(&hunt, &GATE);
    show("the gate goes first, 2 pointers set and nothing shifted: ", hunt);
    insert_at_position(&hunt, 2, &WELL);
    show("the well goes in at position 2: ", hunt);

    printf("\nWhere is the barn?\n");
    int at = search(hunt, &BARN, equal_clue);
    printf("  search for the barn: position %d, %d nodes looked at, one after another\n", at, at + 1);
    printf("  search for the pond: %d, every node looked at\n", search(hunt, &POND, equal_clue));

    printf("\nClues taken away\n");
    const void *gone;
    delete_by_key(&hunt, &BRIDGE, equal_clue);
    show("the bridge is closed; the well now points past it: ", hunt);
    delete_at_beginning(&hunt, &gone);
    printf("  delete_at_beginning gives ");
    print_clue(gone);
    printf(": head moves on\n");
    delete_at_end(&hunt, &gone);
    printf("  delete_at_end gives ");
    print_clue(gone);
    printf(": the walk goes to the node before it\n");
    show("", hunt);

    printf("\nThe hunt in reverse\n");
    insert_at_end(&hunt, &BARN);
    reverse(&hunt);
    show("every pointer turned round: ", hunt);
    destroy(&hunt);
    printf("  and when every clue is gone: %s\n",
           delete_at_beginning(&hunt, &gone) == STATUS_UNDERFLOW ? "underflow, the list is empty" : "ok");

    printf("\nHow deep the calls go\n");
    printf("  counting n nodes keeps n calls waiting, each with its own frame on the call stack\n");
    printf("  a list of 1,000,000: %s\n", run_in_child(count_a_million));
    printf("  a loop needs one pointer for any length, so real code walks long lists with loops\n");

    printf("\nOne list, any type\n");
    static const int metres[] = {10, 60, 75};
    struct node *distances = NULL;
    for (int i = 0; i < 3; i++) {
        insert_at_end(&distances, &metres[i]);
    }
    printf("  the same list holding addresses of ints: ");
    display(distances, print_int);
    printf("\n  the list cannot compare or print what it holds, so it is given equal and print functions\n");
    destroy(&distances);

    printf("\nGood days and bad days\n");
    enum { N = 1000 };
    static int keys[N];
    static long looks[N];
    struct node *big = NULL;
    for (int i = N - 1; i >= 0; i--) {
        keys[i] = i;
        insert_at_beginning(&big, &keys[i]);
    }
    for (int i = 0; i < N; i++) {
        looks[i] = search(big, &keys[i], equal_int) + 1;
    }
    destroy(&big);
    printf("  insert or delete at the beginning: 1 step in the best, average and worst case\n");
    print_costs("search among 1,000", looks, N, "nodes");
    printf("  insert or delete at the end: the whole walk, O(n), every time\n");
    printf("  space: one node and one pointer for each element, O(n); and O(n) of call stack for each walk\n");
    printf("  already in C: nothing; the standard library has no linked list\n");
    return 0;
}

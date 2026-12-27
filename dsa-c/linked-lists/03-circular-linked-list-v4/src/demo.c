/** Follows a board game from the first turn to the last player left, round and round the table. */
#include <stdio.h>
#include <string.h>

#include "child.h"
#include "circular_linked_list.h"
#include "costs.h"

/** Someone at the table: a type of our own, to show that the list holds any type. */
typedef struct {
    const char *name;
    int score;
} Player;

static const Player ANN = {"Ann", 7}, BEN = {"Ben", 4}, CAT = {"Cat", 9}, DAN = {"Dan", 6}, EVE = {"Eve", 0};

static void print_player(const void *element) {
    const Player *p = element;
    printf("%s %d", p->name, p->score);
}

static int equal_player(const void *a, const void *b) {
    const Player *x = a, *y = b;
    return strcmp(x->name, y->name) == 0 && x->score == y->score;
}

static void print_light(const void *element) {
    printf("%c", *(const char *) element);
}

static int equal_int(const void *a, const void *b) {
    return *(const int *) a == *(const int *) b;
}

static void show(const char *label, const struct node *tail) {
    printf("  %s", label);
    display(tail, print_player);
    printf("\n");
}

static void count_a_million(void) {
    struct node *big = NULL;
    for (int i = 0; i < 1000000; i++) {
        insert_at_end(&big, "x");
    }
    printf("  counted %d\n", count(big));
    destroy(&big);
}

int main(void) {
    printf("After the last player\n");
    printf("  Ann, Ben, Cat, Dan; and after Dan it is Ann's turn again\n");
    printf("  a straight list ends at Dan: every turn needs a check for NULL, and a jump back to the start\n");

    printf("\nJoining the two ends\n");
    struct node *table = NULL;
    insert_at_end(&table, &ANN);
    show("a table for one points back at itself: ", table);
    insert_at_end(&table, &BEN);
    insert_at_end(&table, &CAT);
    insert_at_end(&table, &DAN);
    show("", table);
    printf("  six turns: ");
    for (int turn = 0; turn < 6; turn++) {
        print_player(table->next->data);
        printf(turn < 5 ? ", " : "\n");
        rotate(&table);
    }
    printf("  each turn moves one pointer, and nothing special happens after Dan\n");

    printf("\nJoining and leaving the game\n");
    show("two turns into the second round: ", table);
    insert_at_end(&table, &EVE);
    show("Eve joins and will play last: ", table);
    delete_by_key(&table, &ANN, equal_player);
    show("Ann leaves: ", table);
    printf("  search finds Dan %d turns away, and Ann at %d: not there\n", search(table, &DAN, equal_player),
           search(table, &ANN, equal_player));

    printf("\nLast one standing\n");
    insert_at_end(&table, &ANN);
    show("five players, and every third one is out: ", table);
    printf("  out: ");
    const void *gone;
    while (table->next != table) {
        rotate(&table);
        rotate(&table);
        delete_at_beginning(&table, &gone);
        print_player(gone);
        printf(table->next != table ? ", " : "; the winner is ");
    }
    print_player(table->data);
    delete_at_end(&table, &gone);
    printf("\n");
    show("the winner leaves too: ", table);
    printf("  deleting again: %s\n", delete_at_end(&table, &gone) == STATUS_UNDERFLOW ? "underflow" : "ok");

    printf("\nHow deep the calls go\n");
    printf("  there is no NULL to stop at: the base case is the last node of the lap\n");
    printf("  a lap of 1,000,000 players: %s\n", run_in_child(count_a_million));

    printf("\nOne list, any type\n");
    struct node *lights = NULL;
    for (const char *light = "RGY"; *light != '\0'; light++) {
        insert_at_end(&lights, light);
    }
    printf("  the same list holding addresses of chars, for a traffic light: ");
    display(lights, print_light);
    printf("\n");
    destroy(&lights);

    printf("\nGood days and bad days\n");
    enum { N = 1000 };
    static int keys[N];
    static long looks[N];
    struct node *big = NULL;
    for (int i = 0; i < N; i++) {
        keys[i] = i;
        insert_at_end(&big, &keys[i]);
    }
    for (int i = 0; i < N; i++) {
        looks[i] = search(big, &keys[i], equal_int) + 1;
    }
    destroy(&big);
    printf("  next turn, insert at either end, delete at the beginning: 1 step in every case\n");
    print_costs("search, and delete by key, among 1,000", looks, N, "nodes");
    printf("  delete at the end: a whole lap to find the node before the last, O(n), every time\n");
    printf("  space: one node and one pointer for each element, O(n); and O(n) of call stack for each lap\n");
    printf("  already in C: nothing; the standard library has no linked list\n");
    return 0;
}

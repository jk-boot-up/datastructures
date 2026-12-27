/** Follows a ticket office whose tickets come in order, and the random numbers that keep its tree low. */
#include <stdio.h>

#include "costs.h"
#include "mixed.h"
#include "treap.h"

/** A ticket and who holds it: a type of our own, ordered by the number on the ticket. */
typedef struct {
    int number;
    const char *holder;
} Ticket;

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

static int compare_tickets(const void *a, const void *b) {
    return compare_int(&((const Ticket *) a)->number, &((const Ticket *) b)->number);
}

static void print_ticket(const void *key, void *comma) {
    const char **before = comma;
    const Ticket *ticket = key;
    printf("%s%d %s", *before, ticket->number, ticket->holder);
    *before = ", ";
}

/* The treap keeps addresses, so the demo's numbers live here: the address of NUMBER[n] stands for n. */
static int NUMBER[1000];
#define KEY(n) (&NUMBER[n])

static int number_of(const void *key) {
    return *(const int *) key;
}

static void open_office(Treap *tree) {
    create(tree, compare_int);
}

/** Writes each part of the tree in brackets, (left key right), each key with the number it drew. */
static void shape(const struct node *node) {
    if (node == NULL) {
        printf("-");
    } else if (node->left == NULL && node->right == NULL) {
        printf("%d:%d", number_of(node->key), node->draw);
    } else {
        printf("(");
        shape(node->left);
        printf(" %d:%d ", number_of(node->key), node->draw);
        shape(node->right);
        printf(")");
    }
}

static void show(const char *label, const Treap *tree) {
    printf("  %s", label);
    shape(tree->root);
    printf("\n");
}

static void print(const void *key, void *comma) {
    const char **before = comma;
    printf("%s%d", *before, number_of(key));
    *before = ", ";
}

/** The tickets a search looks at: those from the top down to the number, or to where it would be. */
static int looks(const Treap *tree, int number) {
    int n = 0;
    const struct node *node = tree->root;
    while (node != NULL) {
        n++;
        if (number_of(node->key) == number) {
            break;
        }
        node = number < number_of(node->key) ? node->left : node->right;
    }
    return n;
}

static long costs(const char *what, const Treap *tree, int n) {
    static long looked[1000];
    long worst = 0;
    for (int i = 0; i < n; i++) {
        looked[i] = looks(tree, i);
        worst = looked[i] > worst ? looked[i] : worst;
    }
    print_costs(what, looked, n, "tickets looked at");
    return worst;
}

int main(void) {
    enum { N = 1000 };
    for (int i = 0; i < N; i++) {
        NUMBER[i] = i;
    }
    printf("Tickets come in order\n");
    printf("  a ticket office gives out ticket 1, then 2, then 3, and must find any of them quickly\n");
    printf("  that is the worst order for a plain search tree, which becomes one long line\n");
    printf("  tickets in a random order would make a low tree, but nobody can choose the order\n");

    printf("\nA number out of a hat\n");
    printf("  so every ticket also draws a number, and a higher number goes above a lower one\n");
    Treap tree;
    open_office(&tree);
    insert_with_draw(&tree, KEY(1), 40);
    insert_with_draw(&tree, KEY(2), 90);
    insert_with_draw(&tree, KEY(3), 10);
    printf("  ticket 1 draws 40, 2 draws 90 and 3 draws 10\n");
    show("as (left, ticket:draw, right): ", &tree);
    printf("  from left to right the tickets are in order; from top to bottom the draws go down\n");

    printf("\nA new ticket\n");
    insert_with_draw(&tree, KEY(4), 70);
    printf("  ticket 4 draws 70: below 90, but above 10, so 3 goes down on its left\n");
    show("", &tree);

    printf("\nA lucky draw\n");
    insert_with_draw(&tree, KEY(5), 95);
    printf("  ticket 5 draws 95, the highest, so it goes to the very top, with all smaller tickets on its left\n");
    show("", &tree);
    insert_with_draw(&tree, KEY(6), 60);
    insert_with_draw(&tree, KEY(7), 80);
    show("6 draws 60 and 7 draws 80: ", &tree);

    printf("\nA ticket is finished\n");
    delete_key(&tree, KEY(5));
    printf("  ticket 5 leaves two parts, the smaller tickets and the larger ones\n");
    show("they are merged: again and again, the top with the higher draw goes above: ", &tree);
    printf("  contains 5: %s, contains 6: %s; the tickets left are ", contains(&tree, KEY(5)) ? "yes" : "no", contains(&tree, KEY(6)) ? "yes" : "no");
    const char *comma = "";
    in_order(&tree, print, &comma);
    printf("\n");
    destroy(&tree);

    printf("\nThe order they came in does not matter\n");
    Treap other;
    open_office(&other);
    insert_with_draw(&other, KEY(7), 80);
    insert_with_draw(&other, KEY(3), 10);
    insert_with_draw(&other, KEY(6), 60);
    insert_with_draw(&other, KEY(1), 40);
    insert_with_draw(&other, KEY(4), 70);
    insert_with_draw(&other, KEY(2), 90);
    show("the same tickets with the same draws, given out in another order: ", &other);
    printf("  it is the same tree, because only the draws decide who is above whom\n");
    destroy(&other);

    printf("\nAny key with an order\n");
    static const Ticket TICKETS[] = {{12, "Ann"}, {10, "Ben"}, {11, "Cat"}};
    Treap tickets;
    create(&tickets, compare_tickets);
    for (int i = 0; i < 3; i++) {
        insert(&tickets, &TICKETS[i]);
    }
    comma = "";
    printf("  a treap of structs, ordered by number: ");
    in_order(&tickets, print_ticket, &comma);
    printf("\n");
    destroy(&tickets);

    printf("\nGood days and bad days\n");
    static int order[N];
    mixed_order(order, N);
    Treap mixed, sorted, unlucky;
    open_office(&mixed);
    open_office(&sorted);
    open_office(&unlucky);
    for (int i = 0; i < N; i++) {
        insert(&mixed, KEY(order[i]));
        insert(&sorted, KEY(i));
        insert_with_draw(&unlucky, KEY(i), i);
    }
    costs("1,000 tickets that arrived in a mixed order", &mixed, N);
    long deepest = costs("1,000 tickets that arrived in order", &sorted, N);
    costs("1,000 tickets whose draws happen to be in order too", &unlucky, N);
    printf("  no order of arrival can cause that bad day, only the draws, and they are next to impossible\n");
    printf("  contains, insert and delete: best O(1) for the ticket at the top, average O(log n), worst O(n)\n");
    printf("  call stack: one call for each row, %ld deep at most for the tickets that arrived in order\n", deepest);
    printf("  space: O(n), two pointers and one drawn number for each ticket\n");
    printf("  already in C: nothing in the standard library\n");
    destroy(&mixed);
    destroy(&sorted);
    destroy(&unlucky);
    return 0;
}

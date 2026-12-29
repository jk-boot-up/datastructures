/** Follows two chess clubs that keep their players in tournaments of 1, 2, 4 and 8. */
#include <stdio.h>

#include "binomial_heap.h"
#include "costs.h"
#include "mixed.h"

/** A player and the place in the ranking: a type of our own, ordered by the place, where 1 is the best. */
typedef struct {
    const char *name;
    int place;
} Player;

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

static int compare_players(const void *a, const void *b) {
    return compare_int(&((const Player *) a)->place, &((const Player *) b)->place);
}

/* The heap keeps addresses, so the numbers live here: the address of NUMBER[n] stands for n. */
static int NUMBER[2000];
#define ELEMENT(n) (&NUMBER[n])

static int number_of(const void *element) {
    return *(const int *) element;
}

static void fill(BinomialHeap *club, const int *places, int n) {
    create(club, compare_int);
    for (int i = 0; i < n; i++) {
        insert(club, ELEMENT(places[i]));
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

/** All trees of the heap, with a stroke between two of them. */
static void show(const char *label, const BinomialHeap *club) {
    printf("%s", label);
    for (const struct node *top = club->root; top != NULL; top = top->next) {
        printf("%s", top == club->root ? "" : " | ");
        shape(top);
    }
    printf("\n");
}

/** The number of trees for n players: the ones in n, written with ones and noughts. */
static int trees(int n) {
    int ones = 0;
    for (; n > 0; n /= 2) {
        ones += n % 2;
    }
    return ones;
}

/** Each comparison makes one tree of two, so what is missing after a merge was compared. */
static int comparisons_to_merge(int a, int b) {
    return trees(a) + trees(b) - trees(a + b);
}

static int comparisons_to_remove(const BinomialHeap *club) {
    const struct node *best = club->root;
    for (const struct node *top = best->next; top != NULL; top = top->next) {
        best = number_of(top->value) < number_of(best->value) ? top : best;
    }
    return trees(club->size) - 1 + comparisons_to_merge(club->size - best->size, best->size - 1);
}

int main(void) {
    enum { N = 1000 };
    for (int i = 0; i < 2 * N; i++) {
        NUMBER[i] = i;
    }
    printf("Two winners play\n");
    printf("  a chess club wants to know its best player, and each one has a place in the ranking, where 1 is the best\n");
    BinomialHeap two, four, north, south;
    fill(&two, (int[]) {6, 2}, 2);
    show("  players 6 and 2 play, and 2 wins, as winner(loser): ", &two);
    fill(&four, (int[]) {6, 2, 9, 4}, 4);
    show("  9 and 4 play, and then the two winners play: ", &four);
    printf("  so one game makes a tournament of twice the size: 1, 2, 4, 8 players\n");
    destroy(&two);
    destroy(&four);

    printf("\nEvery number is a sum of these\n");
    fill(&north, (int[]) {6, 2, 9, 4, 1, 8, 5}, 7);
    show("  the North club has 7 players, and 7 is 1 + 2 + 4: ", &north);
    fill(&south, (int[]) {7, 3, 10}, 3);
    show("  the South club has 3 players, and 3 is 1 + 2: ", &south);
    printf("  there are never two tournaments of the same size, for those two would become one\n");

    printf("\nMerging is adding\n");
    int games = comparisons_to_merge(north.size, south.size);
    merge(&north, &south);
    printf("  1 and 1 make a 2; now there are three of size 2, so two of them make a 4; and 4 and 4 make an 8\n");
    printf("  the clubs are one after %d games, with 10 players, and 10 is 2 + 8\n", games);
    show("  ", &north);

    printf("\nThe best player leaves\n");
    const void *first;
    games = comparisons_to_remove(&north);
    remove_first(&north, &first);
    printf("  the winners are compared, and %d is the best and leaves\n", number_of(first));
    printf("  the three below, with their own players, are tournaments of 1, 2 and 4, and are merged with the rest\n");
    printf("  %d comparisons in all", games);
    show(", and 9 is 1 + 8: ", &north);

    printf("\nFrom the best to the last\n  ");
    for (const char *comma = ""; remove_first(&north, &first) == STATUS_OK; comma = ", ") {
        printf("%s%d", comma, number_of(first));
    }
    printf("\n");
    destroy(&north);
    destroy(&south);

    printf("\nAny element with an order\n");
    static const Player ANN = {"Ann", 30}, BEN = {"Ben", 10}, CAT = {"Cat", 20};
    BinomialHeap players;
    create(&players, compare_players);
    insert(&players, &ANN);
    insert(&players, &BEN);
    insert(&players, &CAT);
    printf("  a heap of structs: ");
    for (const char *comma = ""; remove_first(&players, &first) == STATUS_OK; comma = ", then ") {
        const Player *player = first;
        printf("%s%s %d", comma, player->name, player->place);
    }
    printf("\n");
    destroy(&players);

    printf("\nGood days and bad days\n");
    static int order[2 * N];
    static long costs[2 * N];
    mixed_order(order, 2 * N);
    BinomialHeap a, b;
    fill(&a, order, N);
    fill(&b, order + N, N);
    for (int i = 0; i < N; i++) {
        costs[i] = comparisons_to_merge(i, 1);
    }
    print_costs("1,000 players join, one after another", costs, N, "comparisons");
    printf("  two clubs of 1,000 become one: %d comparisons\n", comparisons_to_merge(N, N));
    merge(&a, &b);
    for (int i = 0; i < 2 * N; i++) {
        costs[i] = comparisons_to_remove(&a);
        remove_first(&a, &first);
    }
    print_costs("the best one leaves, 2,000 times", costs, 2 * N, "comparisons");
    destroy(&a);
    destroy(&b);
    printf("  insert: O(1) on average, O(log n) at worst; first, merge and remove_first: O(log n)\n");
    printf("  call stack: one call for each size, never more than 12 deep here, so it cannot overflow\n");
    printf("  space: O(n), two pointers and one number for each player\n");
    printf("  already in C: nothing\n");
    return 0;
}

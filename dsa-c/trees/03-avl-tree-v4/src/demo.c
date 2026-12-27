/** Follows the game of higher or lower when the numbers arrive in order, and a tree that stays fair. */
#include <stdio.h>
#include <string.h>

#include "avl_tree.h"
#include "costs.h"
#include "mixed.h"

/** Someone who joins the game: a type of our own, ordered by name. */
typedef struct {
    const char *name;
    int age;
} Player;

static int compare_player(const void *a, const void *b) {
    return strcmp(((const Player *) a)->name, ((const Player *) b)->name);
}

static void print_player(const void *key, void *comma) {
    const char **before = comma;
    const Player *p = key;
    printf("%s%s (%d)", *before, p->name, p->age);
    *before = ", ";
}

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

/* The tree keeps addresses, so the demo's numbers live here: the address of NUMBER[n] stands for n. */
static int NUMBER[1000];
#define KEY(n) (&NUMBER[n])

static int number_of(const void *key) {
    return *(const int *) key;
}

static void open_game(AvlTree *tree) {
    create(tree, compare_int);
}

/** Writes each part of the tree in brackets: (left key right). */
static void shape(const struct node *node) {
    if (node == NULL) {
        printf("-");
    } else if (node->left == NULL && node->right == NULL) {
        printf("%d", number_of(node->key));
    } else {
        printf("(");
        shape(node->left);
        printf(" %d ", number_of(node->key));
        shape(node->right);
        printf(")");
    }
}

static void show(const char *label, const AvlTree *tree) {
    printf("  %s", label);
    shape(tree->root);
    printf("\n");
}

/** The questions a search asks: the nodes on the way to the number, or to the empty place where it would be. */
static int questions(const AvlTree *tree, int number) {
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

static void costs(const char *what, const AvlTree *tree, int n) {
    static long asked[1000];
    for (int i = 0; i < n; i++) {
        asked[i] = questions(tree, i);
    }
    print_costs(what, asked, n, "questions");
}

int main(void) {
    enum { N = 1000 };
    for (int i = 0; i < N; i++) {
        NUMBER[i] = i;
    }
    printf("An unfair game\n");
    printf("  in the game of higher or lower, a good first question splits the numbers in two halves\n");
    printf("  but let 1, 2, 3, 4, 5, 6, 7 arrive in that order, and a plain search tree asks: is it 1? is it 2? is it 3?\n");
    printf("  each number hangs to the right of the last, so finding 7 takes 7 questions\n");

    printf("\nA rule that keeps it fair\n");
    printf("  at every number, the left and right sides may differ by one row at most\n");
    AvlTree tree;
    open_game(&tree);
    insert(&tree, KEY(1));
    insert(&tree, KEY(2));
    show("1 and 2, as (left, key, right), with one row more on the right, which is allowed: ", &tree);

    printf("\nOne turn\n");
    printf("  3 would make it (- 1 (- 2 3)): no rows on the left of 1, but two on the right\n");
    insert(&tree, KEY(3));
    show("so 2 comes up and 1 goes down on its left: ", &tree);
    printf("  the order is still 1, 2, 3; only the first question has changed\n");

    printf("\nThe other numbers arrive\n");
    insert(&tree, KEY(4));
    show("4 arrives: ", &tree);
    insert(&tree, KEY(5));
    show("5 arrives: ", &tree);
    insert(&tree, KEY(6));
    show("6 arrives: ", &tree);
    insert(&tree, KEY(7));
    show("7 arrives: ", &tree);
    printf("  finding 7 now takes %d questions, not 7\n", questions(&tree, 7));

    printf("\nTwo turns\n");
    AvlTree bent;
    open_game(&bent);
    insert(&bent, KEY(10));
    insert(&bent, KEY(30));
    printf("  10, 30 and then 20 would make (- 10 (20 30 -)): the extra row is on the inside\n");
    insert(&bent, KEY(20));
    show("one turn puts 20 above 30, and a second puts it above 10: ", &bent);
    destroy(&bent);

    printf("\nNumbers taken out\n");
    delete_key(&tree, KEY(1));
    delete_key(&tree, KEY(3));
    show("without 1 and 3: ", &tree);
    delete_key(&tree, KEY(2));
    show("without 2 the left of 4 is empty and the right has two rows, so 6 comes up: ", &tree);
    destroy(&tree);

    printf("\nAny key with an order\n");
    static const Player PLAYERS[] = {{"Ann", 31}, {"Ben", 9}, {"Cat", 54}};
    AvlTree players;
    create(&players, compare_player);
    for (int i = 0; i < 3; i++) {
        insert(&players, &PLAYERS[i]);
    }
    const char *comma = "";
    printf("  a tree of structs, ordered by name: ");
    in_order(&players, print_player, &comma);
    comma = "";
    printf("\n  they came in order of name, and the first question is still the middle one: ");
    print_player(players.root->key, &comma);
    printf("\n");
    destroy(&players);

    printf("\nGood days and bad days\n");
    static int order[N];
    mixed_order(order, N);
    AvlTree mixed, sorted;
    open_game(&mixed);
    open_game(&sorted);
    for (int i = 0; i < N; i++) {
        insert(&mixed, KEY(order[i]));
        insert(&sorted, KEY(i));
    }
    costs("1,000 numbers that arrived in a mixed order", &mixed, N);
    costs("1,000 numbers that arrived sorted", &sorted, N);
    printf("  a plain search tree needs 1,000 questions for the worst of the sorted ones\n");
    printf("  the price: an insertion makes at most two turns, and a deletion at most two in each row, each O(1)\n");
    printf("  contains, insert and delete: O(log n) on average and at worst; best O(1), when the root is the one sought\n");
    printf("  call stack: %d calls deep to look for a number beyond the last one\n", height(&sorted) + 1);
    printf("  it cannot overflow: even a million numbers never make more than 28 rows\n");
    printf("  space: O(n), two pointers and a height for each key\n");
    printf("  already in C: nothing in the standard library; POSIX has tsearch, which may keep its tree even\n");
    destroy(&mixed);
    destroy(&sorted);
    return 0;
}

/** Follows a library catalogue: cards in drawers, and as few drawers to open as possible. */
#include <stdio.h>

#include "b_tree.h"
#include "costs.h"

enum { N = 1000 };

/** A book's number and title: a type of our own, ordered by the number. */
typedef struct {
    int number;
    const char *title;
} Book;

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

static int compare_books(const void *a, const void *b) {
    return compare_int(&((const Book *) a)->number, &((const Book *) b)->number);
}

static void print_book(const void *key, void *comma) {
    const char **before = comma;
    const Book *book = key;
    printf("%s%d %s", *before, book->number, book->title);
    *before = ", ";
}

/* The tree keeps addresses, so the demo's numbers live here: the address of NUMBER[n] stands for n. */
static int NUMBER[N];
#define KEY(n) (&NUMBER[n])

static int number_of(const void *key) {
    return *(const int *) key;
}

static void open_catalogue(BTree *tree, int most) {
    create(tree, most, compare_int);
}

/** Writes a drawer as [its cards], and one with drawers below it as (drawer card drawer ...). */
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

static void show(const char *label, const BTree *tree) {
    printf("  %s", label);
    shape(tree->root);
    printf("\n");
}

/** The drawers a search opens: one in each row, until the card is found or the lowest row is reached. */
static int opened(const BTree *tree, int card) {
    const struct node *node = tree->root;
    for (int n = 1;; n++) {
        int i = 0;
        while (i < node->count && number_of(node->keys[i]) < card) {
            i++;
        }
        if (node->below == NULL || (i < node->count && number_of(node->keys[i]) == card)) {
            return n;
        }
        node = node->below[i];
    }
}

static void costs(const char *what, int most) {
    static long opens[N];
    BTree tree;
    open_catalogue(&tree, most);
    for (int i = 0; i < N; i++) {
        insert(&tree, KEY(i));
    }
    for (int i = 0; i < N; i++) {
        opens[i] = opened(&tree, i);
    }
    print_costs(what, opens, N, "drawers opened");
    printf("    call stack: one call for each row, %d deep at most\n", height(&tree));
    destroy(&tree);
}

int main(void) {
    for (int i = 0; i < N; i++) {
        NUMBER[i] = i;
    }
    printf("A room full of drawers\n");
    printf("  a library has a card for every book, in order of the book's number, in drawers along the walls\n");
    printf("  walking to a drawer takes long; looking through the cards in an open one is quick\n");
    printf("  a search tree with one card in each drawer means ten walks to find one card in 1,000\n");
    printf("  so put many cards in each drawer; a disk works the same way, slow to reach a block, quick to read it\n");

    printf("\nThe first drawer\n");
    BTree tree;
    open_catalogue(&tree, 3);
    insert(&tree, KEY(20));
    insert(&tree, KEY(10));
    insert(&tree, KEY(30));
    show("our drawers are small, with room for 3 cards: ", &tree);

    printf("\nA full drawer is split\n");
    insert(&tree, KEY(40));
    printf("  card 40 does not fit, so the middle card, 20, goes up, and each half gets its own drawer\n");
    show("", &tree);
    printf("  the top drawer now says: below 20, open the left one; above 20, the right one\n");

    printf("\nThe catalogue grows at the top\n");
    for (int card = 50; card <= 100; card += 10) {
        insert(&tree, KEY(card));
        printf("  %d: ", card);
        shape(tree.root);
        printf("\n");
    }
    printf("  a new row only ever appears at the top, so all the lowest drawers are equally far away\n");

    printf("\nFinding a card\n");
    printf("  contains 70: %s, after opening %d drawers\n", contains(&tree, KEY(70)) ? "yes" : "no", opened(&tree, 70));
    printf("  contains 75: %s, after opening %d: below that there is nothing\n", contains(&tree, KEY(75)) ? "yes" : "no", opened(&tree, 75));

    printf("\nCards taken out\n");
    delete_key(&tree, KEY(90));
    show("without 90: ", &tree);
    delete_key(&tree, KEY(10));
    show("without 10 its drawer would be empty, so it is joined with the next one: ", &tree);
    delete_key(&tree, KEY(80));
    show("without 80 the drawers around it are joined as well, up to the top, and a whole row goes away: ", &tree);
    destroy(&tree);

    printf("\nAny key with an order\n");
    static const Book BOOKS[] = {{813, "Emma"}, {510, "Counting"}, {790, "Chess"}, {641, "Soups"}};
    BTree books;
    create(&books, 3, compare_books);
    for (int i = 0; i < 4; i++) {
        insert(&books, &BOOKS[i]);
    }
    const char *comma = "";
    printf("  a tree of structs, ordered by number: ");
    in_order(&books, print_book, &comma);
    printf("\n");
    destroy(&books);

    printf("\nGood days and bad days\n");
    costs("1,000 cards that arrived in order, up to 3 in a drawer", 3);
    costs("1,000 cards that arrived in order, up to 99 in a drawer", 99);
    printf("  about as many cards are compared, but far fewer drawers are opened\n");
    printf("  a million cards, up to 99 in a drawer, never need more than 4 drawers\n");
    printf("  contains, insert and delete: best O(1), average and worst O(log n), whatever order the cards arrive in\n");
    printf("  space: O(n), and every drawer but the top one is always about half full or more\n");
    printf("  already in C: nothing; databases and file systems are where B-trees live\n");
    return 0;
}

/** Follows a visitor in a park who looks for trees on the map of a phone, and zooms in. */
#include <stdio.h>

#include "costs.h"
#include "mixed.h"
#include "quadtree.h"

enum { N = 1000 };

/** Prints a square with its trees as [name name], an empty one as -, and a split one as (four quarters). */
static void shape(const struct square *square) {
    if (square->count == 0) {
        printf("-");
    } else if (square->quarters == NULL) {
        for (int i = 0; i < square->count; i++) {
            printf("%s%s", i > 0 ? " " : "[", square->trees[i].name);
        }
        printf("]");
    } else {
        for (int i = 0; i < 4; i++) {
            printf("%s", i > 0 ? " " : "(");
            shape(&square->quarters[i]);
        }
        printf(")");
    }
}

/** The number of squares, the split ones included. */
static int squares(const struct square *square) {
    int n = 1;
    for (int i = 0; square->quarters != NULL && i < 4; i++) {
        n += squares(&square->quarters[i]);
    }
    return n;
}

static int rows(const struct square *square) {
    int most = 0;
    for (int i = 0; square->quarters != NULL && i < 4; i++) {
        int here = rows(&square->quarters[i]);
        most = here > most ? here : most;
    }
    return most + 1;
}

/** Counts the squares that are opened to find the trees in an area, or only their number. */
static int opened(const struct square *square, struct area area, int only_number) {
    if (misses(&area, square) || (only_number && covers(&area, square))) {
        return 0;
    }
    int n = 1;
    for (int i = 0; square->quarters != NULL && i < 4; i++) {
        n += opened(&square->quarters[i], area, only_number);
    }
    return n;
}

static void print(const struct tree *tree, void *comma) {
    const char **before = comma;
    printf("%s%s", *before, tree->name);
    *before = ", ";
}

int main(void) {
    printf("Which trees are on the screen?\n");
    struct tree trees[] = {{"Oak", 2, 3}, {"Ash", 12, 4}, {"Elm", 5, 13}, {"Fir", 10, 11}, {"Yew", 3, 1},
                           {"Lime", 1, 2}, {"Pine", 6, 2}, {"Birch", 2, 1}, {"Maple", 13, 14}, {"Beech", 5, 6}};
    printf("  the map of a park is 16 wide and 16 high, and has ten trees: ");
    for (int i = 0; i < 10; i++) {
        printf("%s%s %d,%d", i > 0 ? ", " : "", trees[i].name, trees[i].x, trees[i].y);
    }
    printf("\n  the screen of a phone shows a part of the map, and has to find the trees on that part\n");
    printf("  a list would have to look at every tree each time the map moves, and a big park has thousands\n");

    printf("\nOne square, until it is full\n");
    Quadtree park;
    create(&park, 16);
    for (int i = 0; i < 4; i++) {
        insert(&park, trees[i]);
    }
    printf("  a square has room for four trees, so at first the whole park is one square: ");
    shape(&park.root);
    insert(&park, trees[4]);
    printf("\n  Yew is the fifth, so the square is split into four quarters, and each tree moves to its own\n");
    printf("  as (south-west south-east north-west north-east): ");
    shape(&park.root);

    printf("\n\nSmall squares only where it is crowded\n");
    for (int i = 5; i < 10; i++) {
        insert(&park, trees[i]);
    }
    printf("  with all ten trees: ");
    shape(&park.root);
    printf("\n  only the south-west was too full, so only the south-west was split again\n");

    printf("\nZooming in\n");
    printf("  zoomed out, there is one number for each quarter: ");
    for (int i = 0; i < 4; i++) {
        printf("%s%d", i > 0 ? ", " : "", park.root.quarters[i].count);
    }
    printf("\n  each square knows how many trees it has, so no tree had to be looked at\n");
    struct area screen = {4, 11, 0, 7};
    const char *comma = "";
    printf("  zoomed in on x from 4 to 11 and y from 0 to 7: ");
    inside(&park, screen, print, &comma);
    printf(", after opening %d squares of %d\n", opened(&park.root, screen, 0), squares(&park.root));
    printf("  the crowded corner is not on the screen, so its four trees were never looked at\n");

    printf("\nTwo trees are cut down\n");
    delete(&park, 6, 2);
    delete(&park, 1, 2);
    printf("  without Pine and Lime the south-west has four trees left, and they fit in one square again\n");
    printf("  now: ");
    shape(&park.root);
    destroy(&park);

    printf("\n\nGood days and bad days\n");
    static int mixed[N];
    static long find_costs[N], inside_costs[N], count_costs[N];
    mixed_order(mixed, N);
    Quadtree wood, huge;
    create(&wood, 1024);
    create(&huge, 1 << 20);
    for (int i = 0; i < N; i++) {
        insert(&wood, (struct tree) {"tree", mixed[i], i});
    }
    for (int i = 0; i < N; i++) {
        int x = i * 617 % 925, y = i * 389 % 925;
        struct area place = {mixed[i], mixed[i], i, i}, part = {x, x + 99, y, y + 99};
        find_costs[i] = opened(&wood.root, place, 0);
        inside_costs[i] = opened(&wood.root, part, 0);
        count_costs[i] = opened(&wood.root, part, 1);
    }
    printf("  1,000 trees all over a map of 1,024 by 1,024 make %d squares in %d rows\n", squares(&wood.root), rows(&wood.root));
    print_costs("finding one of them by its place", find_costs, N, "squares opened");
    print_costs("all trees on a screen of 100 by 100", inside_costs, N, "squares opened");
    print_costs("only the number of trees on it", count_costs, N, "squares opened");
    for (int i = 0; i < 5; i++) {
        insert(&huge, (struct tree) {"tree", i, 0});
    }
    printf("  five trees side by side on a map of 1,048,576 by 1,048,576: %d squares opened to find one of them\n",
           opened(&huge.root, (struct area) {0, 0, 0, 0}, 0));
    printf("  they stay together in the same quarter, so the squares are halved again and again\n");
    printf("  find, insert, delete: best O(1), average O(log n) with trees all over the map, worst O(log s) for a map with a side of s\n");
    printf("  trees on a screen: best O(1), average the few squares that the screen touches, worst all squares\n");
    printf("  call stack: one call for each row, %d deep here, and never more than 30\n", rows(&huge.root));
    printf("  space: average O(n), worst O(n log s), when crowded places need many rows of squares\n");
    printf("  already in C: nothing\n");
    destroy(&wood);
    destroy(&huge);
    return 0;
}

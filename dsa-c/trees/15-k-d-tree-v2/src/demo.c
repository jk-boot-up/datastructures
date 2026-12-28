/** Follows somebody in a town who wants to know the nearest bus stop. */
#include <stdio.h>

#include "costs.h"
#include "kd_tree.h"
#include "mixed.h"

enum { N = 1000, RADIUS = 65 };

/** Prints a node as (left name right). */
static void shape(const struct node *node) {
    if (node == NULL) {
        printf("-");
    } else if (node->left == NULL && node->right == NULL) {
        printf("%s", node->stop.name);
    } else {
        printf("(");
        shape(node->left);
        printf(" %s ", node->stop.name);
        shape(node->right);
        printf(")");
    }
}

static void print(const struct stop *stop, void *comma) {
    const char **before = comma;
    printf("%s%s", *before, stop->name);
    *before = ", ";
}

static const char *nearest_name(const KdTree *stops, int x, int y) {
    const struct stop *stop = NULL;
    return nearest(stops, x, y, &stop) == STATUS_OK ? stop->name : "none";
}

/** Counts the stops that a search for the nearest one looks at. best is the smallest distance so far. */
static int looked_at(const struct node *node, int x, int y, long *best) {
    if (node == NULL) {
        return 0;
    }
    long dx = x - node->stop.x, dy = y - node->stop.y, gap = node->by_x ? dx : dy;
    *best = dx * dx + dy * dy < *best ? dx * dx + dy * dy : *best;
    int n = 1 + looked_at(gap < 0 ? node->left : node->right, x, y, best);
    return gap * gap < *best ? n + looked_at(gap < 0 ? node->right : node->left, x, y, best) : n;
}

static int looks(const KdTree *stops, int x, int y) {
    long best = 1L << 40;
    return looked_at(stops->root, x, y, &best);
}

int main(void) {
    printf("Which bus stop is nearest?\n");
    struct stop town[] = {{"Harbour", 2, 3}, {"School", 4, 7}, {"Library", 5, 4}, {"Station", 7, 2}, {"Market", 8, 1}, {"Park", 9, 6}};
    printf("  a town has six stops, each with an x and a y on the map: ");
    for (int i = 0; i < 6; i++) {
        printf("%s%s %d,%d", i > 0 ? ", " : "", town[i].name, town[i].x, town[i].y);
    }
    printf("\n  a list would have to measure the way to every stop, and a big city has thousands\n");
    printf("  sorting them by x alone is no help: a stop with nearly the same x can be far away in y\n");

    printf("\nCut the map in two, again and again\n");
    KdTree stops;
    create(&stops);
    insert_balanced(&stops, town, 6);
    printf("  Station has the middle x, so a line through it cuts the map into left and right\n");
    printf("  the left part is cut by y through Library, the right part by y through Park\n");
    printf("  as (left stop right): ");
    shape(stops.root);

    printf("\n\nStanding at 9,2\n");
    printf("  nearest: %s, after looking at %d stops of %d\n", nearest_name(&stops, 9, 2), looks(&stops, 9, 2), stops.size);
    printf("  Station's line is 2 away and Market is nearer, so nothing to the left of the line can win\n");

    printf("\nStanding at 2,5\n");
    printf("  nearest: %s, after looking at %d\n", nearest_name(&stops, 2, 5), looks(&stops, 2, 5));
    printf("  on this side of Library's line the best is School, but the line is only 1 away\n");
    printf("  so the other side is looked at too, and Harbour is there\n");

    printf("\nStops on a part of the map\n");
    const char *comma = "";
    printf("  x from 4 to 8 and y from 1 to 4: ");
    inside(&stops, 4, 8, 1, 4, print, &comma);
    printf("\n");
    destroy(&stops);

    printf("\nGood days and bad days\n");
    static int mixed[N];
    static struct stop city[N];
    static long low_costs[N], line_costs[N];
    mixed_order(mixed, N);
    KdTree low, line, circle;
    create(&low);
    create(&line);
    create(&circle);
    for (int i = 0; i < N; i++) {
        city[i] = (struct stop) {"stop", mixed[i], i};
        insert(&line, (struct stop) {"stop", i, i});
    }
    insert_balanced(&low, city, N);
    for (int i = 0; i < N; i++) {
        low_costs[i] = looks(&low, i * 617 % N, i * 389 % N);
        line_costs[i] = looks(&line, i, i);
    }
    char what[100];
    snprintf(what, sizeof what, "1,000 stops all over a city, the middle one first, in %d rows", low.rows);
    print_costs(what, low_costs, N, "stops looked at");
    snprintf(what, sizeof what, "1,000 stops on one straight road, added from end to end, in %d rows", line.rows);
    print_costs(what, line_costs, N, "stops looked at");
    for (int x = -RADIUS; x <= RADIUS; x++) {
        for (int y = -RADIUS; y <= RADIUS; y++) {
            if (x * x + y * y == RADIUS * RADIUS) {
                insert(&circle, (struct stop) {"stop", x, y});
            }
        }
    }
    printf("  %d stops in a circle, and you in the middle: %d looked at, since all are equally far\n", circle.size, looks(&circle, 0, 0));
    printf("  nearest, in a low tree: best and average O(log n), since it always goes down to the last row; worst O(n)\n");
    printf("  insert: best O(1), average O(log n), worst O(n) when the tree is a line; all at once, middle first: O(n log n)\n");
    printf("  call stack: one call for each row, %d deep in the city and %d on the road\n", low.rows, line.rows);
    printf("  space: O(n), one node for each stop\n");
    printf("  already in C: nothing\n");
    destroy(&low);
    destroy(&line);
    destroy(&circle);
    return 0;
}

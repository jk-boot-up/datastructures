/** Follows the calendar of one meeting room: is it free, and if not, which meetings clash? */
#include <stdio.h>

#include "costs.h"
#include "interval_tree.h"
#include "mixed.h"

enum { N = 1000 };

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

/** The tree stores addresses, so every hour needs a place that stays. */
static const void *hour(int h) {
    static int hours[2 * N];
    hours[h] = h;
    return &hours[h];
}

static int number(const void *key) {
    return *(const int *) key;
}

/** A time of day of our own. All the tree needs is a function that compares two of them. */
struct time {
    int hour;
    int minute;
};

static int compare_time(const void *a, const void *b) {
    const struct time *x = a, *y = b;
    return x->hour != y->hour ? x->hour - y->hour : x->minute - y->minute;
}

static void print_time(const void *start, const void *end, void *comma) {
    const struct time *from = start, *to = end;
    const char **before = comma;
    printf("%s%d:%02d-%d:%02d", *before, from->hour, from->minute, to->hour, to->minute);
    *before = ", ";
}

/** Prints a node as (left start-end/latest right). */
static void shape(const struct node *node) {
    if (node == NULL) {
        printf("-");
    } else if (node->left == NULL && node->right == NULL) {
        printf("%d-%d", number(node->start), number(node->end));
    } else {
        printf("(");
        shape(node->left);
        printf(" %d-%d/%d ", number(node->start), number(node->end), number(node->latest));
        shape(node->right);
        printf(")");
    }
}

static void print(const void *start, const void *end, void *comma) {
    const char **before = comma;
    printf("%s%d-%d", *before, number(start), number(end));
    *before = ", ";
}

static const char *state(const IntervalTree *room, int start, int end) {
    return any_clash(room, hour(start), hour(end)) == NULL ? "free" : "taken";
}

/** How many meetings the search for one clash looks at. */
static int looked_at(const IntervalTree *room, int start, int end) {
    int n = 0;
    const struct node *node = room->root;
    while (node != NULL) {
        n++;
        if (number(node->start) < end && start < number(node->end)) {
            break;
        }
        node = node->left != NULL && number(node->left->latest) > start ? node->left : node->right;
    }
    return n;
}

static void costs(const char *what, const IntervalTree *room) {
    static long looks[N];
    for (int i = 0; i < N; i++) {
        looks[i] = looked_at(room, 2 * i, 2 * i + 1);
    }
    print_costs(what, looks, N, "meetings looked at");
}

int main(void) {
    printf("Is the room free?\n");
    printf("  a calendar holds the meetings of a room, such as 9-10, from nine to ten o'clock\n");
    printf("  before a new one goes in, somebody asks which meetings clash with it\n");
    printf("  in a list, every meeting has to be looked at, since a long one may have started early\n");

    printf("\nIn order of the start\n");
    static const int MEETINGS[][2] = {{11, 12}, {9, 10}, {14, 16}, {8, 11}, {13, 14}, {15, 18}};
    IntervalTree room;
    create(&room, compare_int);
    for (int i = 0; i < 6; i++) {
        insert(&room, hour(MEETINGS[i][0]), hour(MEETINGS[i][1]));
    }
    printf("  so keep them in a search tree, with earlier starts to the left and later ones to the right\n");
    printf("  and let each node know the latest end in its part, written here after a slash\n  ");
    shape(room.root);

    printf("\n\nWhole parts left out\n");
    printf("  12-13: %s, after looking at %d meetings of %d\n", state(&room, 12, 13), looked_at(&room, 12, 13), room.size);
    printf("  all to the left of 11-12 has ended by 11, so none of it was looked at\n");
    const struct node *found = any_clash(&room, hour(16), hour(17));
    printf("  16-17: clashes with %d-%d, found after %d\n", number(found->start), number(found->end), looked_at(&room, 16, 17));
    printf("  14-16 is no clash: it ends just when the new meeting starts\n");

    printf("\nEverybody to be asked\n");
    const char *comma = "";
    printf("  10-14 clashes with ");
    clashes(&room, hour(10), hour(14), print, &comma);
    printf("\n");

    printf("\nA meeting called off\n");
    delete_interval(&room, hour(15), hour(18));
    printf("  without 15-18, the latest ends above it are earlier: ");
    shape(room.root);
    printf("\n  now 16-17 is %s\n", state(&room, 16, 17));
    destroy(&room);

    printf("\nTimes of our own\n");
    static const struct time HALF_PAST_NINE = {9, 30}, TEN = {10, 0}, QUARTER_PAST_TEN = {10, 15}, HALF_PAST_TEN = {10, 30}, ELEVEN = {11, 0};
    IntervalTree exact;
    create(&exact, compare_time);
    insert(&exact, &HALF_PAST_NINE, &QUARTER_PAST_TEN);
    insert(&exact, &QUARTER_PAST_TEN, &ELEVEN);
    printf("  whole hours are not enough, so a struct with hours and minutes takes their place\n");
    printf("  10:00-10:15 clashes with ");
    comma = "";
    clashes(&exact, &TEN, &QUARTER_PAST_TEN, print_time, &comma);
    printf("\n  10:00-10:30 clashes with ");
    comma = "";
    clashes(&exact, &TEN, &HALF_PAST_TEN, print_time, &comma);
    printf("\n");
    destroy(&exact);

    printf("\nGood days and bad days\n");
    static int booked[N];
    mixed_order(booked, N);
    IntervalTree mixed, sorted;
    create(&mixed, compare_int);
    create(&sorted, compare_int);
    for (int i = 0; i < N; i++) {
        insert(&mixed, hour(2 * booked[i]), hour(2 * booked[i] + 1));
        insert(&sorted, hour(2 * i), hour(2 * i + 1));
    }
    costs("1,000 meetings booked in a mixed order", &mixed);
    costs("1,000 meetings booked from first to last", &sorted);
    printf("  in that order each one goes to the right of the last, and the tree is a line\n");
    printf("  one clash: best O(1), average O(log n), worst O(n); the same for insert and delete\n");
    printf("  all clashes: average O(k x log n) for k of them, worst O(n)\n");
    printf("  the turns of an AVL tree would keep it low, and make the worst case O(log n)\n");
    printf("  call stack: one call for each row, %d deep for the line; a much longer line would overflow it\n", looked_at(&sorted, 2 * N - 2, 2 * N - 1));
    printf("  space: O(n), one node for each meeting\n");
    printf("  already in C: nothing\n");
    destroy(&mixed);
    destroy(&sorted);
    return 0;
}

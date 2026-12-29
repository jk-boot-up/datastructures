/** Follows the board of an airport, where the next flight to leave is on top and every delay changes the order. */
#include <stdio.h>

#include "costs.h"
#include "indexed_priority_queue.h"
#include "mixed.h"

enum { OSLO, ROME, CAIRO, LIMA, PARIS, DELHI, FLIGHTS };
static const char *const CITIES[] = {"Oslo", "Rome", "Cairo", "Lima", "Paris", "Delhi"};

/** When a flight leaves: a type of our own, ordered by the day and then by the hour. */
typedef struct {
    int day;
    int hour;
} Departure;

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

static int compare_departures(const void *a, const void *b) {
    const Departure *x = a, *y = b;
    return x->day != y->day ? compare_int(&x->day, &y->day) : compare_int(&x->hour, &y->hour);
}

/* The queue keeps addresses, so the demo's times live here: the address of TIME[n] stands for n. */
static int TIME[1000];
#define PRIORITY(n) (&TIME[n])

static int time_of(const IndexedPriorityQueue *board, int item) {
    return *(const int *) board->priorities[item];
}

/** 905 is five past nine. */
static void print_flight(const IndexedPriorityQueue *board, int item) {
    int time = time_of(board, item);
    printf("%s %d:%02d", CITIES[item], time / 100, time % 100);
}

/** The rows of the heap, with a stroke between two rows. */
static void show(const char *label, const IndexedPriorityQueue *board) {
    printf("  %s", label);
    for (int i = 0; i < board->size; i++) {
        int new_row = (i & (i + 1)) == 0;       /* places 1, 3, 7, 15 ... begin a row */
        printf("%s", i == 0 ? "" : new_row ? " / " : ", ");
        print_flight(board, board->heap[i]);
    }
    printf("\n");
}

/** The row of a place, counted from 0 at the front. */
static int row(int place) {
    int rows = 0;
    while (place > 0) {
        place = (place - 1) / 2;
        rows++;
    }
    return rows;
}

/** Changes a flight's time. An item only climbs or only sinks, so the moves are the rows between its two places. */
static int moves_to_change(IndexedPriorityQueue *board, int item, int time) {
    int before = row(board->places[item]);
    change(board, item, PRIORITY(time));
    int after = row(board->places[item]);
    return before < after ? after - before : before - after;
}

static int open_board(IndexedPriorityQueue *board, int items) {
    return create(board, items, compare_int) == STATUS_OK;
}

int main(void) {
    enum { N = 1000 };
    IndexedPriorityQueue board, big;
    for (int i = 0; i < N; i++) {
        TIME[i] = i;
    }
    if (!open_board(&board, FLIGHTS)) {
        return 1;
    }
    printf("A board that keeps changing\n");
    printf("  an airport wants to know which flight leaves next, and a heap has that one always at the front\n");
    printf("  but then a flight is delayed, and a heap cannot say where that flight is\n");
    printf("  among 1,000 flights, looking for it takes 500.5 looks on average\n");

    printf("\nEvery flight knows its place\n");
    static const int TIMES[FLIGHTS] = {930, 905, 950, 910, 940, 920};
    for (int item = 0; item < FLIGHTS; item++) {
        insert(&board, item, PRIORITY(TIMES[item]));
    }
    show("the heap, row by row: ", &board);
    printf("  a second array has the place of each flight: ");
    for (int item = 0; item < FLIGHTS; item++) {
        printf("%s%s %d", item == 0 ? "" : ", ", CITIES[item], board.places[item]);
    }
    printf("\n  whenever a flight moves in the heap, its place is written down again\n");

    printf("\nA flight is delayed\n");
    int before = board.places[ROME];
    int moves = moves_to_change(&board, ROME, 945);
    printf("  Rome is now at 9:45; it is found at place %d in one step, and sinks: %d moves\n", before, moves);
    show("", &board);

    printf("\nA flight is brought forward\n");
    before = board.places[CAIRO];
    moves = moves_to_change(&board, CAIRO, 900);
    printf("  Cairo is now at 9:00; it is found at place %d, and climbs: %d moves\n", before, moves);
    show("", &board);

    printf("\nA flight is cancelled\n");
    before = board.places[OSLO];
    remove_item(&board, OSLO);
    printf("  Oslo is taken out of place %d, and the last flight in the heap, Delhi, goes there\n", before);
    show("it would climb or sink from there, but here it is right already: ", &board);

    printf("\nOne after another they leave\n  ");
    int item;
    for (const char *comma = ""; get_first(&board, &item) == STATUS_OK; comma = ", ") {
        printf("%s", comma);
        print_flight(&board, item);
        remove_first(&board, &item);
    }
    printf("\n  and once more: %s\n", remove_first(&board, &item) == STATUS_UNDERFLOW ? "underflow" : "ok");
    destroy(&board);

    printf("\nAny priority with an order\n");
    static const Departure MONDAY_6 = {1, 6}, MONDAY_17 = {1, 17}, TUESDAY_8 = {2, 8}, WEDNESDAY_6 = {3, 6};
    IndexedPriorityQueue week;
    if (create(&week, FLIGHTS, compare_departures) != STATUS_OK) {
        return 1;
    }
    insert(&week, OSLO, &TUESDAY_8);
    insert(&week, ROME, &MONDAY_17);
    insert(&week, CAIRO, &MONDAY_6);
    change(&week, CAIRO, &WEDNESDAY_6);
    const Departure *departure = week.priorities[CAIRO];
    printf("  structs with a day and an hour: Cairo was first, and is moved to day %d at %d\n", departure->day, departure->hour);
    get_first(&week, &item);
    departure = week.priorities[item];
    printf("  now the first is %s, on day %d at %d\n", CITIES[item], departure->day, departure->hour);
    destroy(&week);

    printf("\nGood days and bad days\n");
    static int order[N];
    static long moved[N];
    mixed_order(order, N);
    if (!open_board(&big, N)) {
        return 1;
    }
    for (int i = 0; i < N; i++) {
        insert(&big, i, PRIORITY(order[i]));
    }
    for (int i = 0; i < N; i++) {
        moved[i] = moves_to_change(&big, i, order[N - 1 - i]);
    }
    print_costs("1,000 flights, and each gets a new time", moved, N, "moves");
    printf("  first, contains and an item's place: O(1); insert: O(1) on average, O(log n) at worst\n");
    printf("  change, remove_item and remove_first: O(log n) at worst\n");
    printf("  in a plain heap, a change is O(n), because the flight has to be looked for\n");
    printf("  space: O(n), three arrays with one place for each flight\n");
    printf("  a satnav looks for the shortest way like this: a better way to a town changes its place in the queue\n");
    printf("  already in C: nothing\n");
    destroy(&big);
    return 0;
}

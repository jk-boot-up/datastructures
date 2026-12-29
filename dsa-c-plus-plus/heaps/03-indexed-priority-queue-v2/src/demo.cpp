/** Follows the board of an airport, where the next flight to leave is on top and every delay changes the order. */
#include <iostream>

#include "costs.hpp"
#include "indexed_priority_queue.hpp"
#include "mixed.hpp"

using Board = IndexedPriorityQueue<int>;

enum { OSLO, ROME, CAIRO, LIMA, PARIS, DELHI, FLIGHTS };
static const char *const CITIES[] = {"Oslo", "Rome", "Cairo", "Lima", "Paris", "Delhi"};

/** When a flight leaves: a type of our own, ordered by the day and then by the hour. */
struct Departure {
    int day = 0;
    int hour = 0;
};

static bool operator<(const Departure &a, const Departure &b) {
    return a.day != b.day ? a.day < b.day : a.hour < b.hour;
}

static std::ostream &operator<<(std::ostream &out, const Departure &departure) {
    return out << "day " << departure.day << " at " << departure.hour;
}

/** 905 is five past nine. */
static void print_flight(const Board &board, int item) {
    int time = board.priority_of(item);
    std::cout << CITIES[item] << ' ' << time / 100 << ':' << time % 100 / 10 << time % 10;
}

/** The rows of the heap, with a stroke between two rows. */
static void show(const char *label, const Board &board) {
    std::cout << "  " << label;
    for (int i = 0; i < board.size(); i++) {
        bool new_row = (i & (i + 1)) == 0;      /* places 1, 3, 7, 15 ... begin a row */
        std::cout << (i == 0 ? "" : new_row ? " / " : ", ");
        print_flight(board, board.item_at(i));
    }
    std::cout << '\n';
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
static int moves_to_change(Board &board, int item, int time) {
    int before = row(board.place_of(item));
    board.change(item, time);
    int after = row(board.place_of(item));
    return before < after ? after - before : before - after;
}

int main() {
    std::cout << "A board that keeps changing\n";
    std::cout << "  an airport wants to know which flight leaves next, and a heap has that one always at the front\n";
    std::cout << "  but then a flight is delayed, and a heap cannot say where that flight is\n";
    std::cout << "  among 1,000 flights, looking for it takes 500.5 looks on average\n";

    std::cout << "\nEvery flight knows its place\n";
    Board board(FLIGHTS);
    const int times[FLIGHTS] = {930, 905, 950, 910, 940, 920};
    for (int item = 0; item < FLIGHTS; item++) {
        board.insert(item, times[item]);
    }
    show("the heap, row by row: ", board);
    std::cout << "  a second array has the place of each flight: ";
    for (int item = 0; item < FLIGHTS; item++) {
        std::cout << (item == 0 ? "" : ", ") << CITIES[item] << ' ' << board.place_of(item);
    }
    std::cout << "\n  whenever a flight moves in the heap, its place is written down again\n";

    std::cout << "\nA flight is delayed\n";
    int before = board.place_of(ROME);
    int moves = moves_to_change(board, ROME, 945);
    std::cout << "  Rome is now at 9:45; it is found at place " << before << " in one step, and sinks: " << moves << " moves\n";
    show("", board);

    std::cout << "\nA flight is brought forward\n";
    before = board.place_of(CAIRO);
    moves = moves_to_change(board, CAIRO, 900);
    std::cout << "  Cairo is now at 9:00; it is found at place " << before << ", and climbs: " << moves << " moves\n";
    show("", board);

    std::cout << "\nA flight is cancelled\n";
    before = board.place_of(OSLO);
    board.remove(OSLO);
    std::cout << "  Oslo is taken out of place " << before << ", and the last flight in the heap, Delhi, goes there\n";
    show("it would climb or sink from there, but here it is right already: ", board);

    std::cout << "\nOne after another they leave\n  ";
    for (const char *comma = ""; board.size() > 0; comma = ", ") {
        std::cout << comma;
        print_flight(board, board.first());
        board.remove_first();
    }
    std::cout << '\n';
    try {
        board.remove_first();
    } catch (const std::underflow_error &e) {
        std::cout << "  and once more: " << e.what() << '\n';
    }

    std::cout << "\nAny priority with an order\n";
    IndexedPriorityQueue<Departure> week(FLIGHTS);
    week.insert(OSLO, {2, 8});
    week.insert(ROME, {1, 17});
    week.insert(CAIRO, {1, 6});
    week.change(CAIRO, {3, 6});
    std::cout << "  IndexedPriorityQueue<Departure>: Cairo was first, and is moved to " << week.priority_of(CAIRO) << '\n';
    std::cout << "  now the first is " << CITIES[week.first()] << ", on " << week.priority_of(week.first()) << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    static long moved[n];
    mixed_order(order, n);
    Board big(n);
    for (int item = 0; item < n; item++) {
        big.insert(item, order[item]);
    }
    for (int item = 0; item < n; item++) {
        moved[item] = moves_to_change(big, item, order[n - 1 - item]);
    }
    print_costs("1,000 flights, and each gets a new time", moved, n, "moves");
    std::cout << "  first, contains and place_of: O(1); insert: O(1) on average, O(log n) at worst\n";
    std::cout << "  change, remove and remove_first: O(log n) at worst\n";
    std::cout << "  in a plain heap, a change is O(n), because the flight has to be looked for\n";
    std::cout << "  space: O(n), three arrays with one place for each flight\n";
    std::cout << "  a satnav looks for the shortest way like this: a better way to a town changes its place in the queue\n";
    std::cout << "  already in C++: nothing; std::priority_queue cannot change what is in it\n";
    return 0;
}

/** Follows a big emergency department, where a heap with more ways down has fewer rows to climb. */
#include <iostream>
#include <string>

#include "costs.hpp"
#include "d_ary_heap.hpp"
#include "mixed.hpp"

using Waiting = DAryHeap<int>;

/** What one patient costs who comes in or is called in. */
struct Work {
    int moves;
    int comparisons;
};

/** A patient and how urgent the case is: a type of our own, ordered by the urgency, where 1 is the most urgent. */
struct Patient {
    std::string name;
    int urgency = 0;
};

static bool operator<(const Patient &a, const Patient &b) {
    return a.urgency < b.urgency;
}

static std::ostream &operator<<(std::ostream &out, const Patient &patient) {
    return out << patient.name << ' ' << patient.urgency;
}

/** The rows of the tree, with a stroke between two rows. */
static void show(const char *label, const Waiting &heap) {
    int new_row = 1;                            /* with 4 ways down, the places 1, 5, 21 ... begin a row */
    std::cout << "  " << label;
    for (int i = 0; i < heap.size(); i++) {
        std::cout << (i == 0 ? "" : i == new_row ? " / " : " ") << heap.at(i);
        new_row = i == new_row ? heap.ways() * i + 1 : new_row;
    }
    std::cout << '\n';
}

static int place_of(const Waiting &heap, int urgency) {
    int place = 0;
    while (heap.at(place) != urgency) {
        place++;
    }
    return place;
}

/** Puts a patient in who has a number of their own. The work is seen from where they are now. */
static Work put_in(Waiting &heap, int urgency) {
    heap.insert(urgency);
    int now = place_of(heap, urgency), moves = 0;
    for (int place = heap.size() - 1; place != now; place = (place - 1) / heap.ways()) {
        moves++;
    }
    return {moves, moves + (now > 0)};          /* one comparison for each move, and one more that ends the way */
}

/** Calls the first one in. The work is seen from where the last one is now: in each row, all those below are compared. */
static Work call_in(Waiting &heap) {
    int last = heap.at(heap.size() - 1);
    heap.remove_first();
    if (heap.size() == 0) {
        return {0, 0};
    }
    Work work = {-1, 0};
    for (int place = place_of(heap, last);; place = (place - 1) / heap.ways()) {
        int below = heap.size() - (heap.ways() * place + 1);
        work.comparisons += below < 0 ? 0 : below < heap.ways() ? below : heap.ways();
        work.moves++;
        if (place == 0) {
            return work;
        }
    }
}

static int rows(int ways, int n) {
    int rows = 0;
    for (long full = 0, row = 1; full < n; row *= ways) {
        full += row;
        rows++;
    }
    return rows;
}

static void print_number(long number) {
    if (number >= 1000) {
        std::cout << number / 1000 << ',' << number % 1000 / 100 << number % 100 / 10 << number % 10;
    } else {
        std::cout << number;
    }
}

int main() {
    std::cout << "A long way up\n";
    std::cout << "  in a binary heap two patients are below each one, so a million patients make " << rows(2, 1000000) << " rows\n";
    std::cout << "  somebody very urgent, who comes in at the end, has to climb them all\n";

    std::cout << "\nFour below each, instead of two\n";
    Waiting heap(4);
    for (int urgency : {5, 3, 8, 6, 4, 7, 9, 2, 6}) {
        heap.insert(urgency);
    }
    std::cout << "  nobody is more urgent than the one above, as before, but now four are below each\n";
    show("5, 3, 8, 6, 4, 7, 9, 2, 6 have arrived, row by row: ", heap);
    std::cout << "  a million patients make " << rows(4, 1000000) << " rows\n";
    std::cout << "  above place i is place (i - 1) / 4, and below it are places 4i + 1 to 4i + 4\n";

    std::cout << "\nSomebody very urgent\n";
    Work work = put_in(heap, 1);
    std::cout << "  a 1 comes in at the end and climbs: " << work.moves << " moves, " << work.comparisons << " comparisons\n";
    show("", heap);
    std::cout << "  only the one above is asked, so more ways down make climbing cheaper\n";

    std::cout << "\nThe first is called in\n";
    std::cout << "  " << heap.first() << " leaves, and the last one takes the empty place and sinks\n";
    work = call_in(heap);
    std::cout << "  in each row, the most urgent of the four below has to be found first: " << work.moves << " move, "
              << work.comparisons << " comparisons\n";
    show("", heap);

    std::cout << "\nHow many ways are best?\n";
    const int n = 1000;
    static int order[n];
    static long moved[n];
    mixed_order(order, n);
    std::cout << "  1,000 patients in a mixed order:\n";
    for (int ways : {2, 3, 4, 8, 16}) {
        Waiting trial(ways);
        long in = 0, out = 0;
        for (int urgency : order) {
            in += put_in(trial, urgency).comparisons;
        }
        while (trial.size() > 0) {
            out += call_in(trial).comparisons;
        }
        std::cout << "  " << ways << " ways down: " << rows(ways, n) << " rows, ";
        print_number(in);
        std::cout << " comparisons to put all in, ";
        print_number(out);
        std::cout << " to call all in\n";
    }
    std::cout << "  many more come in than are called: take more ways; as many: three or four are a good choice\n";

    std::cout << "\nAny element with an order\n";
    DAryHeap<Patient> patients(4);
    patients.insert({"Ann", 6});
    patients.insert({"Ben", 2});
    patients.insert({"Cat", 4});
    std::cout << "  DAryHeap<Patient>, ordered by urgency: " << patients.remove_first();
    std::cout << ", then " << patients.remove_first();
    std::cout << ", then " << patients.remove_first() << '\n';

    std::cout << "\nGood days and bad days\n";
    Waiting four(4);
    for (int i = 0; i < n; i++) {
        moved[i] = put_in(four, order[i]).moves;
    }
    print_costs("four ways, 1,000 patients in a mixed order, each put in", moved, n, "moves");
    for (int i = 0; i < n; i++) {
        moved[i] = call_in(four).moves;
    }
    print_costs("and each called in", moved, n, "moves");
    std::cout << "  first: O(1); insert, with d ways: O(1) on average, O(log n / log d) at worst\n";
    std::cout << "  remove_first: O(d x log n / log d), since d patients are compared in each row\n";
    std::cout << "  call stack: one call for each row, " << rows(4, n) << " deep at most for 1,000 patients\n";
    std::cout << "  space: O(n), one array and no pointers\n";
    std::cout << "  the four below a place lie side by side in memory, which a real computer reads quickly\n";
    std::cout << "  already in C++: nothing; std::priority_queue has two ways down\n";
    return 0;
}

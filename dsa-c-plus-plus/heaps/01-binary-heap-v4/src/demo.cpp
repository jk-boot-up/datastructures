/** Follows a hospital's emergency department, where the most urgent patient is always seen first. */
#include <iostream>
#include <string>

#include "binary_heap.hpp"
#include "costs.hpp"
#include "mixed.hpp"

using Waiting = BinaryHeap<int>;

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
    std::cout << "  " << label;
    for (int i = 0; i < heap.size(); i++) {
        bool new_row = (i & (i + 1)) == 0;      /* places 1, 3, 7, 15 ... begin a row */
        std::cout << (i == 0 ? "" : new_row ? " / " : " ") << heap.at(i);
    }
    std::cout << '\n';
}

/** The row of a place, counted from 0 at the front: so many moves lead from there to the front. */
static int row(int place) {
    int rows = 0;
    while (place > 0) {
        place = (place - 1) / 2;
        rows++;
    }
    return rows;
}

static int place_of(const Waiting &heap, int urgency) {
    int place = 0;
    while (heap.at(place) != urgency) {
        place++;
    }
    return place;
}

/** Puts a patient in who has a number of their own. The moves are the rows between the end and where they are now. */
static int moves_to_insert(Waiting &heap, int urgency) {
    heap.insert(urgency);
    return row(heap.size() - 1) - row(place_of(heap, urgency));
}

/** Calls the first one in. The moves are the rows that the last one has sunk from the front. */
static int moves_to_remove(Waiting &heap) {
    int last = heap.at(heap.size() - 1);
    heap.remove_first();
    return heap.size() == 0 ? 0 : row(place_of(heap, last));
}

int main() {
    std::cout << "Who is seen next?\n";
    std::cout << "  in an emergency department, every patient gets a number: 1 is the most urgent, 9 can wait\n";
    std::cout << "  in order of arrival, somebody with a 1 might sit behind ten with a 9\n";
    std::cout << "  in a list kept in order, every new patient pushes others along, and in a big one that is slow\n";

    std::cout << "\nOnly the front has to be right\n";
    Waiting heap;
    for (int urgency : {5, 3, 8, 6, 4, 7}) {
        heap.insert(urgency);
    }
    std::cout << "  nobody asks who is fifth; only who is first has to be known, so a little order is enough\n";
    std::cout << "  the rule: nobody is more urgent than the one just above\n";
    show("5, 3, 8, 6, 4, 7 have arrived, row by row: ", heap);

    std::cout << "\nA tree without pointers\n";
    std::cout << "  every row is full before the next begins, so the rows fit in an array without gaps: ";
    for (int i = 0; i < heap.size(); i++) {
        std::cout << (i == 0 ? "[" : ", ") << heap.at(i);
    }
    std::cout << "]\n";
    std::cout << "  above place i is place (i - 1) / 2, and below it are places 2i + 1 and 2i + 2\n";
    std::cout << "  the " << heap.at(4) << " is at place 4, so above it is place 1, the " << heap.at(1) << '\n';

    std::cout << "\nSomebody very urgent\n";
    int moves = moves_to_insert(heap, 1);
    std::cout << "  a 1 comes in at the end, below the 7, and climbs while it is more urgent than the one above\n";
    show(("after " + std::to_string(moves) + " moves it is at the front: ").c_str(), heap);

    std::cout << "\nThe first is called in\n";
    std::cout << "  " << heap.first() << " leaves, and the last one, 7, takes the empty place at the front\n";
    moves = moves_to_remove(heap);
    std::cout << "  there it sinks, always changing places with the more urgent of the two below: " << moves << " move\n";
    show("", heap);
    std::cout << "  called in one after another: ";
    const char *comma = "";
    while (heap.size() > 0) {
        std::cout << comma << heap.remove_first();
        comma = ", ";
    }
    std::cout << '\n';
    try {
        heap.remove_first();
    } catch (const std::underflow_error &e) {
        std::cout << "  and once more: " << e.what() << '\n';
    }

    std::cout << "\nA whole bus at once\n";
    const int bus[] = {9, 5, 7, 2, 6, 1, 4};
    std::cout << "  seven people from one accident, as they come: 9 / 5 7 / 2 6 1 4\n";
    std::cout << "  the lowest row is left as it is, and everybody above it sinks to the right place, from the last to the first\n";
    show("", Waiting(bus, 7));

    std::cout << "\nAny element with an order\n";
    BinaryHeap<Patient> patients;
    patients.insert({"Ann", 6});
    patients.insert({"Ben", 2});
    patients.insert({"Cat", 4});
    std::cout << "  BinaryHeap<Patient>, ordered by urgency: " << patients.remove_first();
    std::cout << ", then " << patients.remove_first();
    std::cout << ", then " << patients.remove_first() << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    static long moved[n];
    mixed_order(order, n);
    Waiting mixed;
    for (int i = 0; i < n; i++) {
        moved[i] = moves_to_insert(mixed, order[i]);
    }
    print_costs("1,000 patients in a mixed order, each put in", moved, n, "moves");
    for (int i = 0; i < n; i++) {
        moved[i] = moves_to_remove(mixed);
    }
    print_costs("and each called in", moved, n, "moves");
    Waiting falling;
    long one_by_one = 0, together = 0;
    for (int i = 0; i < n; i++) {
        one_by_one += moves_to_insert(falling, n - i);
        for (int below = 2 * i + 1; below < n; below = 2 * below + 1) {
            together++;                         /* the rows below this place, so the most it can sink */
        }
    }
    std::cout << "  1,000 who each are more urgent than all before: " << one_by_one / 1000 << ',' << one_by_one % 1000
              << " moves one by one, and never more than " << together << " all at once\n";
    std::cout << "  first: O(1); insert: O(1) on average, O(log n) at worst; remove_first: O(log n); all at once: O(n)\n";
    std::cout << "  finding any other patient: O(n), because only the front is in order\n";
    std::cout << "  call stack: one call for each row, 10 deep at most for 1,000 patients\n";
    std::cout << "  space: O(n), one array and no pointers\n";
    std::cout << "  already in C++: std::priority_queue is such a heap, with the largest at the front\n";
    return 0;
}

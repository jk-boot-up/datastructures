/** Follows a help desk that must always know which request is the next to be answered. */
#include <iostream>
#include <string>

#include "child.hpp"
#include "costs.hpp"
#include "mixed.hpp"
#include "pairing_heap.hpp"

using Desk = PairingHeap<int>;

/** A request and the minutes until it must be answered: a type of our own, ordered by the minutes. */
struct Request {
    std::string from;
    int minutes;
};

static bool operator<(const Request &a, const Request &b) {
    return a.minutes < b.minutes;
}

static std::ostream &operator<<(std::ostream &out, const Request &request) {
    return out << request.from << ' ' << request.minutes;
}

/** Writes a node with the ones below it in brackets: value(below below). */
static void shape(const Desk::Node *node) {
    std::cout << node->value;
    for (const Desk::Node *below = node->below; below != nullptr; below = below->next) {
        std::cout << (below == node->below ? '(' : ' ');
        shape(below);
    }
    if (node->below != nullptr) {
        std::cout << ')';
    }
}

static void show(const char *label, const Desk &desk) {
    std::cout << "  " << label;
    shape(desk.root());
    std::cout << '\n';
}

/** To join a row of n nodes to one heap takes n - 1 comparisons, in whatever order they are joined. */
static long comparisons_to_remove(const Desk &desk) {
    long row = 0;
    for (const Desk::Node *node = desk.root()->below; node != nullptr; node = node->next) {
        row++;
    }
    return row == 0 ? 0 : row - 1;
}

static void answer_after_a_long_row() {
    Desk deep;
    for (int i = 0; i < 1000000; i++) {
        deep.insert(i);
    }
    deep.remove_first();
}

int main() {
    std::cout << "A help desk on a busy day\n";
    std::cout << "  each request has some minutes left until it must be answered, and the one with the fewest is next\n";
    std::cout << "  requests pour in all the time, so taking one in must be quick\n";
    std::cout << "  the idea: do as little as possible now, and tidy up only when a request is answered\n";

    std::cout << "\nA new request is one comparison\n";
    Desk desk, other;
    desk.insert(5);
    desk.insert(8);
    show("requests with 5 and 8 minutes, as top(those below): ", desk);
    desk.insert(3);
    show("one with 3 minutes comes in, is compared with the top, and goes above it: ", desk);
    desk.insert(9);
    desk.insert(6);
    desk.insert(7);
    show("9, 6 and 7 come in, and each is hung below the 3: ", desk);

    std::cout << "\nTwo desks become one\n";
    other.insert(10);
    other.insert(4);
    show("the other desk: ", other);
    desk.merge(other);
    std::cout << "  the two tops are compared, and that is all: 1 comparison\n";
    show("", desk);

    std::cout << "\nThe first one leaves a row\n";
    long needed = comparisons_to_remove(desk);
    std::cout << "  " << desk.remove_first() << " is answered, and 4, 7, 6, 9 and 5 are left in a row\n";
    std::cout << "  first in pairs: 4 with 7, 6 with 9, and 5 stays alone\n";
    std::cout << "  then from the last pair to the first: 5 with 6, and 4 with 5\n";
    std::cout << "  " << needed << " comparisons, and the row is short again: ";
    shape(desk.root());

    std::cout << "\n\nAnswered one after another\n  ";
    for (const char *comma = ""; desk.size() > 0; comma = ", ") {
        std::cout << comma << desk.remove_first();
    }
    std::cout << '\n';

    std::cout << "\nAny element with an order\n";
    PairingHeap<Request> requests;
    requests.insert({"Ann", 20});
    requests.insert({"Ben", 5});
    requests.insert({"Cat", 10});
    std::cout << "  PairingHeap<Request>: " << requests.remove_first();
    std::cout << ", then " << requests.remove_first();
    std::cout << ", then " << requests.remove_first() << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    static long costs[n];
    mixed_order(order, n);
    Desk many;
    for (int minutes : order) {
        many.insert(minutes);
    }
    for (long &cost : costs) {
        cost = comparisons_to_remove(many);
        many.remove_first();
    }
    std::cout << "  call stack: one call for each pair, so " << (costs[0] + 1) / 2 << " deep for the first of 1,000\n";
    std::cout << "  1,000 requests come in, in a mixed order: 1 comparison each, and none for the first\n";
    std::cout << "  the first answer after that tidies up everything: " << costs[0] << " comparisons\n";
    print_costs("all 1,000 answers", costs, n, "comparisons");
    std::cout << "  first, insert and merge: O(1), always\n";
    std::cout << "  remove_first: average O(log n) over many answers, worst O(n) for a single one\n";
    std::cout << "  a row of 1,000,000: " << run_in_child(answer_after_a_long_row) << '\n';
    std::cout << "  space: O(n), two pointers for each request\n";
    std::cout << "  already in C++: nothing that can be merged like this\n";
    return 0;
}

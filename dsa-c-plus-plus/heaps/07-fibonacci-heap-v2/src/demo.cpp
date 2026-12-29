/** Follows a satnav that knows a time for each town, and finds better times as it checks the roads. */
#include <iostream>

#include "costs.hpp"
#include "fibonacci_heap.hpp"
#include "mixed.hpp"

using Heap = FibonacciHeap<int>;

struct Road {
    int from, to, minutes;
};

static const char *const TOWNS[] = {"Home", "Ash", "Bay", "Cove", "Dale"};
static const Road ROADS[] = {{0, 1, 4}, {0, 2, 9}, {1, 2, 3}, {1, 3, 8}, {2, 3, 2}, {2, 4, 7}, {3, 4, 3}};

/** The best way found so far: a type of our own, ordered by the minutes, and then by the kilometres. */
struct Way {
    int minutes;
    int kilometres;
};

static bool operator<(const Way &a, const Way &b) {
    return a.minutes != b.minutes ? a.minutes < b.minutes : a.kilometres < b.kilometres;
}

static std::ostream &operator<<(std::ostream &out, const Way &way) {
    return out << way.minutes << " min, " << way.kilometres << " km";
}

/** Writes a node with the ones below it in brackets, and a star when it has lost one. */
static void shape(const Heap::Node *node) {
    std::cout << node->value << (node->lost_one ? "*" : "");
    const Heap::Node *below = node->below;
    for (int i = 0; i < node->children; i++) {
        std::cout << (i == 0 ? '(' : ' ');
        shape(below);
        below = below->right;
    }
    if (node->children > 0) {
        std::cout << ')';
    }
}

/** All trees, from the one with the smallest top round the ring. */
static void show(const char *label, const Heap &heap) {
    std::cout << "  " << label;
    shape(heap.first());
    for (const Heap::Node *top = heap.first()->right; top != heap.first(); top = top->right) {
        std::cout << " | ";
        shape(top);
    }
    std::cout << '\n';
}

static int trees(const Heap &heap) {
    int n = 0;
    if (heap.size() > 0) {
        const Heap::Node *top = heap.first();
        do {
            n++;
            top = top->right;
        } while (top != heap.first());
    }
    return n;
}

/** Each node that is taken off is one more tree. */
static int cuts_to_decrease(Heap &heap, Heap::Node *node, int value) {
    int before = trees(heap);
    heap.decrease(node, value);
    return trees(heap) - before;
}

/** Each joining makes one tree of two. */
static int joined_to_remove(Heap &heap) {
    int before = trees(heap) - 1 + heap.first()->children;
    heap.remove_first();
    return before - trees(heap);
}

/** Checks the roads from the nearest town on, and prints each better time. */
static void find_the_way() {
    Heap open;
    Heap::Node *towns[5] = {};
    int times[5] = {};
    towns[0] = open.insert(0);
    while (open.size() > 0) {
        int here = 0;
        while (towns[here] != open.first()) {
            here++;
        }
        int time = open.remove_first();         /* and the node is gone, so nothing may point at it now */
        towns[here] = nullptr;
        for (const Road &road : ROADS) {
            if (road.from != here) {
                continue;
            }
            int by_here = time + road.minutes, &known = times[road.to];
            std::cout << "  " << TOWNS[here] << " in " << time << ": " << TOWNS[road.to];
            if (known == 0) {
                towns[road.to] = open.insert(by_here);
                std::cout << " takes " << by_here << '\n';
                known = by_here;
            } else if (by_here < known) {
                std::cout << " took " << known << ", and this way takes " << by_here << '\n';
                open.decrease(towns[road.to], by_here);
                known = by_here;
            }
        }
    }
    std::cout << "  the quickest way to Dale takes " << times[4] << " minutes\n";
}

int main() {
    std::cout << "A satnav looks for the quickest way\n";
    find_the_way();
    std::cout << "  it always goes on from the nearest town, and it often finds a better time for a town it knows\n";
    std::cout << "  so there are few removals, and very many times that become smaller, and those should be quick\n";

    std::cout << "\nA new time is a tree of its own\n";
    Heap heap;
    Heap::Node *nodes[9];
    const int times[9] = {3, 12, 7, 15, 9, 20, 11, 18, 14};
    for (int i = 0; i < 9; i++) {
        nodes[i] = heap.insert(times[i]);
    }
    show("nine times come in, and each stands alone in a ring: ", heap);
    std::cout << "  nothing is tidied up; the heap only remembers the smallest, " << heap.first()->value << '\n';

    std::cout << "\nTidied up when the first one leaves\n";
    std::cout << "  " << heap.first()->value << " leaves, and trees with equally many right below the top are joined, ";
    std::cout << joined_to_remove(heap) << " times\n";
    show("as top(those below): ", heap);

    std::cout << "\nA time becomes smaller\n";
    std::cout << "  the 20 becomes a 6, which is less than the 11 above it, so it is taken off: ";
    std::cout << cuts_to_decrease(heap, nodes[5], 6) << " cut\n";
    show("", heap);
    std::cout << "  the star says that the 11 has lost one\n";

    std::cout << "\nNobody loses two\n";
    std::cout << "  the 14 becomes a 5 and is taken off, and the 18 below it comes along\n";
    std::cout << "  the 11 has now lost a second one, so it is taken off as well: ";
    std::cout << cuts_to_decrease(heap, nodes[8], 5) << " cuts\n";
    show("", heap);
    std::cout << "  so a tree always keeps many nodes for its height, and the numbers in the proof are the Fibonacci numbers\n";
    std::cout << "  taken out one after another: ";
    for (const char *comma = ""; heap.size() > 0; comma = ", ") {
        std::cout << comma << heap.remove_first();
    }
    std::cout << '\n';

    std::cout << "\nAny element with an order\n";
    FibonacciHeap<Way> ways;
    FibonacciHeap<Way>::Node *coast = ways.insert({50, 40});
    ways.insert({45, 60});
    std::cout << "  FibonacciHeap<Way>: the best is " << ways.first()->value << '\n';
    ways.decrease(coast, {45, 38});
    std::cout << "  the other way is now just as quick, and shorter, so the best is " << ways.first()->value << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    static long costs[n];
    static Heap::Node *all[n];
    mixed_order(order, n);
    Heap big;
    big.insert(0);
    for (int i = 0; i < n; i++) {
        all[i] = big.insert(n + order[i]);
    }
    std::cout << "  1,000 times come in, with nothing to do; the first removal after that joins " << joined_to_remove(big) << " trees\n";
    for (int i = 0; i < n; i++) {
        costs[i] = cuts_to_decrease(big, all[i], order[i]);
    }
    print_costs("each of the 1,000 becomes smaller", costs, n, "cuts");
    for (long &cost : costs) {
        cost = joined_to_remove(big);
    }
    print_costs("all 1,000 are taken out", costs, n, "trees joined");
    std::cout << "  first, insert and merge: O(1); decrease: O(1) on average over many\n";
    std::cout << "  remove_first: average O(log n) over many, worst O(n) for a single one\n";
    std::cout << "  space: O(n), but four pointers, a number and a mark for each element, so simpler heaps are often quicker\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}

/** Follows two hospitals whose waiting lists become one. */
#include <iostream>
#include <string>

#include "costs.hpp"
#include "leftist_heap.hpp"
#include "mixed.hpp"

using Waiting = LeftistHeap<int>;

/** A patient and how urgent the case is: a type of our own, ordered by the urgency, where 1 is the most urgent. */
struct Patient {
    std::string name;
    int urgency;
};

static bool operator<(const Patient &a, const Patient &b) {
    return a.urgency < b.urgency;
}

static std::ostream &operator<<(std::ostream &out, const Patient &patient) {
    return out << patient.name << ' ' << patient.urgency;
}

/** Writes each part of the tree in brackets, (left urgency right). */
static void shape(const Waiting::Node *node) {
    if (node == nullptr) {
        std::cout << '-';
    } else if (node->left == nullptr && node->right == nullptr) {
        std::cout << node->value;
    } else {
        std::cout << '(';
        shape(node->left);
        std::cout << ' ' << node->value << ' ';
        shape(node->right);
        std::cout << ')';
    }
}

/** The comparisons it takes to merge two parts: one for each step along their right sides, until one side ends. */
static int comparisons(const Waiting::Node *one, const Waiting::Node *two) {
    int n = 0;
    for (; one != nullptr && two != nullptr; n++) {
        if (two->value < one->value) {
            two = two->right;
        } else {
            one = one->right;
        }
    }
    return n;
}

static int put_in(Waiting &heap, int urgency) {
    Waiting::Node fresh{urgency};
    int n = comparisons(heap.root(), &fresh);
    heap.insert(urgency);
    return n;
}

int main() {
    std::cout << "One of two hospitals closes\n";
    std::cout << "  two hospitals call in the most urgent patient first, 1 before 9, and tonight one of them closes\n";
    std::cout << "  all its patients move to the other one, and there must be one waiting list\n";
    std::cout << "  a heap in an array would let them in one by one, and for 1,000 patients that is 1,000 insertions\n";

    std::cout << "\nA heap with pointers\n";
    Waiting north, south;
    for (int urgency : {4, 7, 5, 9}) {
        north.insert(urgency);
    }
    for (int urgency : {3, 8, 6}) {
        south.insert(urgency);
    }
    std::cout << "  North, as (left urgency right): ";
    shape(north.root());
    std::cout << "\n  South: ";
    shape(south.root());
    std::cout << "\n  nobody is more urgent than the one above, as in every heap\n";

    std::cout << "\nOne side is always short\n";
    std::cout << "  the rule: an empty place is never nearer on the left than on the right\n";
    std::cout << "  so whoever always goes right is soon at the end: with 1,000,000 patients, after 19 at most\n";

    std::cout << "\nThe two lists are merged\n";
    std::cout << "  only the two right sides are walked, and the more urgent one goes above: "
              << comparisons(north.root(), south.root()) << " comparisons\n  ";
    north.merge(south);
    shape(north.root());
    std::cout << "\n  on the way back, where the right side has become the longer one, the two sides change places\n";

    std::cout << "\nEverything is a merge\n";
    int n2 = put_in(north, 2);
    std::cout << "  a new patient with a 2 is a heap of one, and is merged: " << n2 << " comparison, ";
    shape(north.root());
    n2 = comparisons(north.root()->left, north.root()->right);
    std::cout << "\n  " << north.remove_first() << " is called in, and the two parts below are merged: " << n2 << " comparisons, ";
    shape(north.root());
    std::cout << "\n  called in one after another: ";
    for (const char *comma = ""; north.size() > 0; comma = ", ") {
        std::cout << comma << north.remove_first();
    }
    std::cout << '\n';

    std::cout << "\nAny element with an order\n";
    LeftistHeap<Patient> one, two;
    one.insert({"Ann", 6});
    one.insert({"Ben", 4});
    two.insert({"Cat", 2});
    one.merge(two);
    std::cout << "  LeftistHeap<Patient>, merged from two: " << one.remove_first();
    std::cout << ", then " << one.remove_first();
    std::cout << ", then " << one.remove_first() << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[2 * n];
    static long costs[2 * n];
    mixed_order(order, 2 * n);
    Waiting a, b;
    for (int i = 0; i < n; i++) {
        costs[i] = put_in(a, order[i]);
        b.insert(order[n + i]);
    }
    print_costs("1,000 patients in a mixed order, each put in", costs, n, "comparisons");
    std::cout << "  two lists of 1,000 merged: " << comparisons(a.root(), b.root()) << " comparisons, instead of 1,000 insertions\n";
    a.merge(b);
    long deepest = 0;
    for (int i = 0; i < 2 * n; i++) {
        costs[i] = comparisons(a.root()->left, a.root()->right);
        deepest = costs[i] + 1 > deepest ? costs[i] + 1 : deepest;
        a.remove_first();
    }
    print_costs("the 2,000 called in, one after another", costs, 2 * n, "comparisons");
    std::cout << "  first: O(1); merge, insert and remove_first: O(log n) at worst, whatever the order of arrival\n";
    std::cout << "  call stack: one call for each step along the right sides, " << deepest << " deep at most here, so it cannot overflow\n";
    std::cout << "  space: O(n), two pointers and one number for each patient, where a heap in an array needs neither\n";
    std::cout << "  already in C++: nothing that can be merged like this\n";
    return 0;
}

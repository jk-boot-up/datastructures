/** Follows the calendar of one meeting room: is it free, and if not, which meetings clash? */
#include <iostream>

#include "costs.hpp"
#include "interval_tree.hpp"
#include "mixed.hpp"

using Room = IntervalTree<int>;

/** A time of day of our own. All the tree needs from it is <. */
struct Time {
    int hour;
    int minute;

    bool operator<(const Time &other) const {
        return hour != other.hour ? hour < other.hour : minute < other.minute;
    }
};

static std::ostream &operator<<(std::ostream &out, const Time &time) {
    return out << time.hour << (time.minute < 10 ? ":0" : ":") << time.minute;
}

/** Prints a node as (left start-end/latest right). */
static void shape(const Room::Node *node) {
    if (node == nullptr) {
        std::cout << '-';
    } else if (node->left == nullptr && node->right == nullptr) {
        std::cout << node->start << '-' << node->end;
    } else {
        std::cout << '(';
        shape(node->left);
        std::cout << ' ' << node->start << '-' << node->end << '/' << node->latest << ' ';
        shape(node->right);
        std::cout << ')';
    }
}

template <typename K>
static void print(const K &start, const K &end, void *comma) {
    const char **before = static_cast<const char **>(comma);
    std::cout << *before << start << '-' << end;
    *before = ", ";
}

template <typename K>
static void show_clashes(const char *label, const IntervalTree<K> &room, K start, K end) {
    const char *comma = "";
    std::cout << "  " << label << " clashes with ";
    room.clashes(start, end, print, &comma);
    std::cout << '\n';
}

/** How many meetings the search for one clash looks at. */
static int looked_at(const Room &room, int start, int end) {
    int n = 0;
    const Room::Node *node = room.root();
    while (node != nullptr) {
        n++;
        if (node->start < end && start < node->end) {
            break;
        }
        node = node->left != nullptr && node->left->latest > start ? node->left : node->right;
    }
    return n;
}

static void costs(const char *what, const Room &room, int n) {
    static long looks[1000];
    for (int i = 0; i < n; i++) {
        looks[i] = looked_at(room, 2 * i, 2 * i + 1);
    }
    print_costs(what, looks, n, "meetings looked at");
}

int main() {
    std::cout << "Is the room free?\n";
    std::cout << "  a calendar holds the meetings of a room, such as 9-10, from nine to ten o'clock\n";
    std::cout << "  before a new one goes in, somebody asks which meetings clash with it\n";
    std::cout << "  in a list, every meeting has to be looked at, since a long one may have started early\n";

    std::cout << "\nIn order of the start\n";
    Room room;
    room.insert(11, 12);
    room.insert(9, 10);
    room.insert(14, 16);
    room.insert(8, 11);
    room.insert(13, 14);
    room.insert(15, 18);
    std::cout << "  so keep them in a search tree, with earlier starts to the left and later ones to the right\n";
    std::cout << "  and let each node know the latest end in its part, written here after a slash\n  ";
    shape(room.root());

    std::cout << "\n\nWhole parts left out\n";
    std::cout << "  12-13: " << (room.any_clash(12, 13) == nullptr ? "free" : "taken") << ", after looking at " << looked_at(room, 12, 13) << " meetings of " << room.size() << '\n';
    std::cout << "  all to the left of 11-12 has ended by 11, so none of it was looked at\n";
    const Room::Node *found = room.any_clash(16, 17);
    std::cout << "  16-17: clashes with " << found->start << '-' << found->end << ", found after " << looked_at(room, 16, 17) << '\n';
    std::cout << "  14-16 is no clash: it ends just when the new meeting starts\n";

    std::cout << "\nEverybody to be asked\n";
    show_clashes("10-14", room, 10, 14);

    std::cout << "\nA meeting called off\n";
    room.remove(15, 18);
    std::cout << "  without 15-18, the latest ends above it are earlier: ";
    shape(room.root());
    std::cout << "\n  now 16-17 is " << (room.any_clash(16, 17) == nullptr ? "free" : "taken") << '\n';

    std::cout << "\nTimes of our own\n";
    IntervalTree<Time> exact;
    exact.insert({9, 30}, {10, 15});
    exact.insert({10, 15}, {11, 0});
    std::cout << "  whole hours are not enough, so a struct with hours and minutes takes their place\n";
    show_clashes("10:00-10:15", exact, Time{10, 0}, Time{10, 15});
    show_clashes("10:00-10:30", exact, Time{10, 0}, Time{10, 30});

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    mixed_order(order, n);
    Room mixed, sorted;
    for (int i = 0; i < n; i++) {
        mixed.insert(2 * order[i], 2 * order[i] + 1);
        sorted.insert(2 * i, 2 * i + 1);
    }
    costs("1,000 meetings booked in a mixed order", mixed, n);
    costs("1,000 meetings booked from first to last", sorted, n);
    std::cout << "  in that order each one goes to the right of the last, and the tree is a line\n";
    std::cout << "  one clash: best O(1), average O(log n), worst O(n); the same for insert and remove\n";
    std::cout << "  all clashes: average O(k x log n) for k of them, worst O(n)\n";
    std::cout << "  the turns of an AVL tree would keep it low, and make the worst case O(log n)\n";
    std::cout << "  call stack: one call for each row, " << looked_at(sorted, 2 * n - 2, 2 * n - 1) << " deep for the line; a much longer line would overflow it\n";
    std::cout << "  space: O(n), one node for each meeting\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}

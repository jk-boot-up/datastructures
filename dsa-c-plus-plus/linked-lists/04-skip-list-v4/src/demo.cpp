/** Follows a train line whose express trains skip most stations, and what that does for a search. */
#include <iostream>

#include "child.hpp"
#include "costs.hpp"
#include "skip_list.hpp"

static const char *const STATIONS[] = {"Ashford", "Bexley", "Carlton", "Denby", "Elstow", "Farley", "Garston",
    "Hailey", "Ickford", "Jarrow", "Kelby", "Lydd", "Marden", "Norley", "Oakley", "Pinner"};
static const int KM[] = {3, 8, 12, 17, 21, 26, 30, 35, 39, 44, 48, 53, 57, 62, 66, 71};

/** A station on the line: a type of our own, to show that the values can be any type. */
struct Station {
    std::string name;
    int platforms = 2;
};

static std::ostream &operator<<(std::ostream &out, const Station &s) {
    return out << s.name;
}

using Line = SkipList<int, Station>;
using Numbers = SkipList<int, int>;

static Station station(const char *name) {
    return Station{name, 2};
}

/** Fills the line with a regular pattern: every 2nd station on level 2, every 4th on 3, every 8th on 4; or none. */
static void open_stations(Line &line, bool express) {
    for (int i = 0; i < 16; i++) {
        int height = 1;
        for (int every = 2; express && every <= 8 && (i + 1) % every == 0; every *= 2) {
            height++;
        }
        line.insert_with_levels(KM[i], station(STATIONS[i]), height);
    }
}

/** Follows the same path as find, from outside, and counts the stations stepped on. */
template <typename List>
static int steps_to(const List &list, int key, int *moves = nullptr) {
    const typename List::Node *x = list.head();
    int steps = 1;                          /* the last look, on the bottom level */
    for (int i = list.levels() - 1; i >= 0; i--) {
        for (; x->forward[i] != nullptr && x->forward[i]->key < key; x = x->forward[i]) {
            steps++;
        }
    }
    if (moves != nullptr) {
        *moves = steps - 1 + list.levels();
    }
    return steps;
}

template <typename List>
static int pointers(const List &list) {
    int n = 0;
    for (const typename List::Node *x = list.head()->forward[0]; x != nullptr; x = x->forward[0]) {
        n += x->levels;
    }
    return n;
}

/** With an unlucky coin every station is on one level, and the search needs one call for each. */
static void search_a_million() {
    Numbers line(Coin(0));
    for (int i = 1000000; i > 0; i--) {
        line.insert(i, i);
    }
    line.find(1000000);
}

int main() {
    std::cout << "A train that stops everywhere\n";
    Line stopping(Coin(2026));
    open_stations(stopping, false);
    std::cout << "  " << stopping.size() << " stations in order of kilometre, in one sorted linked list\n";
    std::cout << "  find Marden, km 57: " << *stopping.find(57) << " after " << steps_to(stopping, 57) << " steps, one station at a time\n";
    std::cout << "  binary search cannot help: a linked list has no middle to jump to\n";

    std::cout << "\nExpress lines above it\n";
    Line line(Coin(2026));
    open_stations(line, true);
    for (int i = line.levels() - 1; i >= 0; i--) {
        std::cout << "  level " << i + 1 << ':';
        for (const Line::Node *x = line.head()->forward[i]; x != nullptr; x = x->forward[i]) {
            std::cout << ' ' << x->value;
        }
        std::cout << '\n';
    }
    std::cout << "  " << pointers(line) << " forward pointers for " << line.size() << " stations, instead of 16\n";

    std::cout << "\nRide the express, then change\n";
    int calls = 0;
    std::cout << "  find km 57: " << *line.find(57) << " after " << steps_to(line, 57, &calls) << " steps, ";
    std::cout << calls << " calls deep: each call is one move, forward or down\n";
    std::cout << "  find km 60: " << (line.find(60) == nullptr ? "no station" : "a station") << " after " << steps_to(line, 60)
              << " steps, because Norley at km 62 is already too far\n";

    std::cout << "\nA station opens, and one closes\n";
    int height = line.insert(50, station("Quarry"));
    std::cout << "  insert Quarry at km 50: the coin puts it on " << height << (height == 1 ? " level, " : " levels, ")
              << 2 * height << " pointers set\n";
    line.remove(35);
    std::cout << "  remove Hailey, which was on 4 levels: 4 pointers changed, one on each, and " << line.levels() << " levels are left\n";
    std::cout << "  nothing is shifted, and no other station changes its levels\n";
    try {
        line.insert(50, station("Quarry"));
    } catch (const std::invalid_argument &e) {
        std::cout << "  insert at km 50 again: " << e.what() << '\n';
    }

    std::cout << "\nAny key that has an order\n";
    SkipList<std::string, int> by_name(Coin(7));
    for (int i = 15; i >= 0; i--) {
        by_name.insert(STATIONS[i], KM[i]);
    }
    std::cout << "  SkipList<std::string, int>, from a name to its kilometre: Marden is at " << *by_name.find("Marden") << '\n';
    std::cout << "  the keys are compared with < and ==, so a key type without them does not compile\n";

    std::cout << "\nAn unlucky coin\n";
    Line unlucky(Coin(0));
    for (int i = 15; i >= 0; i--) {
        unlucky.insert(KM[i], station(STATIONS[i]));
    }
    std::cout << "  every toss is tails, so there is " << unlucky.levels() << " level and no express: " << steps_to(unlucky, 57)
              << " steps to Marden again\n";
    std::cout << "  the shape depends on the coin and never on the order the stations are added\n";
    std::cout << "  the recursive search of 1,000,000 stations with that coin: " << run_in_child(search_a_million) << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    long fair[n];
    Numbers big(Coin(2026));
    for (int i = 0; i < n; i++) {
        big.insert(i * 2, i);
    }
    int deepest = 0;
    for (int i = 0; i < n; i++) {
        int moves = 0;
        fair[i] = steps_to(big, i * 2, &moves);
        deepest = moves > deepest ? moves : deepest;
    }
    print_costs("find among 1,000", fair, n, "steps");
    std::cout << "  one sorted linked list: best 1, average 500.5, worst 1000 steps\n";
    std::cout << "  find, insert and remove: O(log n) on average, O(n) if every toss is tails, which hardly ever happens\n";
    std::cout << "  call stack: at most " << deepest << " calls deep, one for each move; the loop needs O(1)\n";
    std::cout << "  space: " << pointers(big) << " forward pointers for 1,000 stations, about 2 each: O(n)\n";
    std::cout << "  already in C++: nothing with this shape; std::map does the same job with a balanced tree\n";
    return 0;
}

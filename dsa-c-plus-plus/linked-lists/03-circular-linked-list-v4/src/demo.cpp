/** Follows a board game from the first turn to the last player left, round and round the table. */
#include <iostream>

#include "child.hpp"
#include "circular_linked_list.hpp"
#include "costs.hpp"

/** Someone at the table: a type of our own, to show that the list holds any type. */
struct Player {
    std::string name;
    int score = 0;

    bool operator==(const Player &) const = default;
};

static std::ostream &operator<<(std::ostream &out, const Player &p) {
    return out << p.name << ' ' << p.score;
}

static Player player(const char *name, int score) {
    return {name, score};
}

template <typename T>
static void show(const char *label, const CircularLinkedList<T> &list) {
    std::cout << "  " << label;
    list.display(std::cout);
    std::cout << '\n';
}

static void count_a_million() {
    CircularLinkedList<int> big;
    for (int i = 0; i < 1000000; i++) {
        big.insert_at_end(i);
    }
    big.count();
}

int main() {
    std::cout << "After the last player\n";
    std::cout << "  Ann, Ben, Cat, Dan; and after Dan it is Ann's turn again\n";
    std::cout << "  a straight list ends at Dan: every turn needs a check for null, and a jump back to the start\n";

    std::cout << "\nJoining the two ends\n";
    CircularLinkedList<Player> table;
    table.insert_at_end(player("Ann", 7));
    show("a table for one points back at itself: ", table);
    table.insert_at_end(player("Ben", 4));
    table.insert_at_end(player("Cat", 9));
    table.insert_at_end(player("Dan", 6));
    show("", table);
    std::cout << "  six turns:";
    for (int turn = 0; turn < 6; turn++) {
        std::cout << ' ' << table.first();
        table.rotate();
        std::cout << (turn < 5 ? "," : "\n");
    }
    std::cout << "  each turn moves one pointer, and nothing special happens after Dan\n";

    std::cout << "\nJoining and leaving the game\n";
    show("two turns into the second round: ", table);
    table.insert_at_end(player("Eve", 0));
    show("Eve joins and will play last: ", table);
    table.delete_by_key(player("Ann", 7));
    show("Ann leaves: ", table);
    std::cout << "  search(Dan) = " << table.search(player("Dan", 6)) << ": that many turns to wait; search(Ann) = "
              << table.search(player("Ann", 7)) << '\n';

    std::cout << "\nLast one standing\n";
    table.insert_at_end(player("Ann", 7));
    show("five players, and every third one is out: ", table);
    std::cout << "  out:";
    while (table.count() > 1) {
        table.rotate();
        table.rotate();
        std::cout << ' ' << table.delete_at_beginning() << (table.count() > 1 ? "," : "");
    }
    std::cout << "; the winner is " << table.first() << '\n';
    std::cout << "  delete_at_end() = " << table.delete_at_end() << ", and now nobody is left\n";
    try {
        table.rotate();
    } catch (const std::underflow_error &e) {
        std::cout << "  one more turn: " << e.what() << '\n';
    }

    std::cout << "\nHow deep the calls go\n";
    std::cout << "  there is no null to stop at: the base case is the last node of the lap\n";
    std::cout << "  a lap of 1,000,000 players: " << run_in_child(count_a_million) << '\n';

    std::cout << "\nOne list, any type\n";
    CircularLinkedList<char> lights;
    for (char light : {'R', 'G', 'Y'}) {
        lights.insert_at_end(light);
    }
    show("CircularLinkedList<char> for a traffic light: ", lights);

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    CircularLinkedList<int> big;
    for (int i = 0; i < n; i++) {
        big.insert_at_end(i);
    }
    long looks[n];
    for (int i = 0; i < n; i++) {
        looks[i] = big.search(i) + 1;
    }
    std::cout << "  next turn, insert at either end, delete at the beginning: 1 step in every case\n";
    print_costs("search, and delete by key, among 1,000", looks, n, "nodes");
    std::cout << "  delete at the end: a whole lap to find the node before the last, O(n), every time\n";
    std::cout << "  space: one node and one pointer for each element, O(n); and O(n) of call stack for each lap\n";
    std::cout << "  already in C++: nothing circular; a std::list goes back to begin() by hand\n";
    return 0;
}

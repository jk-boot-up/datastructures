/** Follows a treasure hunt: each clue says where the next one is, and the organiser changes the route. */
#include <iostream>

#include "costs.hpp"
#include "singly_linked_list.hpp"

static std::string clue(const char *place, int) {
    return place;
}

static void show(const char *label, const SinglyLinkedList &list) {
    std::cout << "  " << label;
    list.display(std::cout);
    std::cout << '\n';
}

int main() {
    std::cout << "A route that keeps changing\n";
    std::cout << "  the clues are at the oak, the bridge and the barn, in that order\n";
    std::cout << "  in an array, a new first clue shifts all 3; in a route of 1,000 clues, all 1,000\n";

    std::cout << "\nEach clue points at the next\n";
    SinglyLinkedList hunt;
    hunt.insert_at_end(clue("oak", 40));
    hunt.insert_at_end(clue("bridge", 120));
    hunt.insert_at_end(clue("barn", 75));
    show("", hunt);
    std::cout << "  the list itself keeps only the first pointer, head, to " << hunt.first() << '\n';
    std::cout << "  count() = " << hunt.count() << ": " << "walk from head until next is null" << '\n';

    std::cout << "\nA new place to start\n";
    hunt.insert_at_beginning(clue("gate", 10));
    show("the gate goes first, 2 pointers set and nothing shifted: ", hunt);
    hunt.insert_at_position(2, clue("well", 60));
    show("the well goes in at position 2: ", hunt);

    std::cout << "\nWhere is the barn?\n";
    int at = hunt.search(clue("barn", 75));
    std::cout << "  search(barn) = " << at << ": " << at + 1 << " nodes looked at, one after another\n";
    std::cout << "  search(pond) = " << hunt.search(clue("pond", 5)) << ": every node looked at\n";

    std::cout << "\nClues taken away\n";
    hunt.delete_by_key(clue("bridge", 120));
    show("the bridge is closed; the well now points past it: ", hunt);
    std::cout << "  delete_at_beginning() = " << hunt.delete_at_beginning() << ": head moves on\n";
    std::cout << "  delete_at_end() = " << hunt.delete_at_end() << ": the walk goes to the node before it\n";
    show("", hunt);

    std::cout << "\nThe hunt in reverse\n";
    hunt.insert_at_end(clue("barn", 75));
    hunt.reverse();
    show("every pointer turned round: ", hunt);
    while (!hunt.is_empty()) {
        hunt.delete_at_beginning();
    }
    try {
        hunt.delete_at_beginning();
    } catch (const std::underflow_error &e) {
        std::cout << "  and when every clue is gone: " << e.what() << '\n';
    }

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    SinglyLinkedList big;
    for (int i = n - 1; i >= 0; i--) {
        big.insert_at_beginning(std::to_string(i));
    }
    long looks[n];
    for (int i = 0; i < n; i++) {
        looks[i] = big.search(std::to_string(i)) + 1;
    }
    std::cout << "  insert or delete at the beginning: 1 step in the best, average and worst case\n";
    print_costs("search among 1,000", looks, n, "nodes");
    std::cout << "  insert or delete at the end: the whole walk, O(n), every time\n";
    std::cout << "  space: one node and one pointer for each element, O(n); a walk needs O(1) more\n";
    std::cout << "  already in C++: std::forward_list\n";
    return 0;
}

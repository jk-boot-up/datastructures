/** Follows two chess clubs that keep their players in tournaments of 1, 2, 4 and 8. */
#include <initializer_list>
#include <iostream>
#include <string>

#include "binomial_heap.hpp"
#include "costs.hpp"
#include "mixed.hpp"

using Club = BinomialHeap<int>;

/** A player and the place in the ranking: a type of our own, ordered by the place, where 1 is the best. */
struct Player {
    std::string name;
    int place;
};

static bool operator<(const Player &a, const Player &b) {
    return a.place < b.place;
}

static std::ostream &operator<<(std::ostream &out, const Player &player) {
    return out << player.name << ' ' << player.place;
}

/** Writes a node with the ones below it in brackets: value(below below). */
static void shape(const Club::Node *node) {
    std::cout << node->value;
    for (const Club::Node *below = node->below; below != nullptr; below = below->next) {
        std::cout << (below == node->below ? '(' : ' ');
        shape(below);
    }
    if (node->below != nullptr) {
        std::cout << ')';
    }
}

/** All trees of the heap, with a stroke between two of them. */
static void show(const char *label, const Club &club) {
    std::cout << label;
    for (const Club::Node *top = club.root(); top != nullptr; top = top->next) {
        std::cout << (top == club.root() ? "" : " | ");
        shape(top);
    }
    std::cout << '\n';
}

static void fill(Club &club, std::initializer_list<int> places) {
    for (int place : places) {
        club.insert(place);
    }
}

/** The number of trees for n players: the ones in n, written with ones and noughts. */
static int trees(int n) {
    int ones = 0;
    for (; n > 0; n /= 2) {
        ones += n % 2;
    }
    return ones;
}

/** Each comparison makes one tree of two, so what is missing after a merge was compared. */
static int comparisons_to_merge(int a, int b) {
    return trees(a) + trees(b) - trees(a + b);
}

static int comparisons_to_remove(const Club &club) {
    const Club::Node *best = club.root();
    for (const Club::Node *top = best->next; top != nullptr; top = top->next) {
        best = top->value < best->value ? top : best;
    }
    return trees(club.size()) - 1 + comparisons_to_merge(club.size() - best->size, best->size - 1);
}

int main() {
    std::cout << "Two winners play\n";
    std::cout << "  a chess club wants to know its best player, and each one has a place in the ranking, where 1 is the best\n";
    Club two, four, north, south;
    fill(two, {6, 2});
    show("  players 6 and 2 play, and 2 wins, as winner(loser): ", two);
    fill(four, {6, 2, 9, 4});
    show("  9 and 4 play, and then the two winners play: ", four);
    std::cout << "  so one game makes a tournament of twice the size: 1, 2, 4, 8 players\n";

    std::cout << "\nEvery number is a sum of these\n";
    fill(north, {6, 2, 9, 4, 1, 8, 5});
    show("  the North club has 7 players, and 7 is 1 + 2 + 4: ", north);
    fill(south, {7, 3, 10});
    show("  the South club has 3 players, and 3 is 1 + 2: ", south);
    std::cout << "  there are never two tournaments of the same size, for those two would become one\n";

    std::cout << "\nMerging is adding\n";
    int games = comparisons_to_merge(north.size(), south.size());
    north.merge(south);
    std::cout << "  1 and 1 make a 2; now there are three of size 2, so two of them make a 4; and 4 and 4 make an 8\n";
    std::cout << "  the clubs are one after " << games << " games, with 10 players, and 10 is 2 + 8\n";
    show("  ", north);

    std::cout << "\nThe best player leaves\n";
    games = comparisons_to_remove(north);
    std::cout << "  the winners are compared, and " << north.remove_first() << " is the best and leaves\n";
    std::cout << "  the three below, with their own players, are tournaments of 1, 2 and 4, and are merged with the rest\n";
    std::cout << "  " << games << " comparisons in all";
    show(", and 9 is 1 + 8: ", north);

    std::cout << "\nFrom the best to the last\n  ";
    for (const char *comma = ""; north.size() > 0; comma = ", ") {
        std::cout << comma << north.remove_first();
    }
    std::cout << '\n';

    std::cout << "\nAny element with an order\n";
    BinomialHeap<Player> players;
    players.insert({"Ann", 30});
    players.insert({"Ben", 10});
    players.insert({"Cat", 20});
    std::cout << "  BinomialHeap<Player>: " << players.remove_first();
    std::cout << ", then " << players.remove_first();
    std::cout << ", then " << players.remove_first() << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[2 * n];
    static long costs[2 * n];
    mixed_order(order, 2 * n);
    Club a, b;
    for (int i = 0; i < n; i++) {
        costs[i] = comparisons_to_merge(i, 1);
        a.insert(order[i]);
        b.insert(order[n + i]);
    }
    print_costs("1,000 players join, one after another", costs, n, "comparisons");
    std::cout << "  two clubs of 1,000 become one: " << comparisons_to_merge(n, n) << " comparisons\n";
    a.merge(b);
    for (long &cost : costs) {
        cost = comparisons_to_remove(a);
        a.remove_first();
    }
    print_costs("the best one leaves, 2,000 times", costs, 2 * n, "comparisons");
    std::cout << "  insert: O(1) on average, O(log n) at worst; first, merge and remove_first: O(log n)\n";
    std::cout << "  call stack: one call for each size, never more than 12 deep here, so it cannot overflow\n";
    std::cout << "  space: O(n), two pointers and one number for each player\n";
    std::cout << "  already in C++: nothing that can be merged like this\n";
    return 0;
}

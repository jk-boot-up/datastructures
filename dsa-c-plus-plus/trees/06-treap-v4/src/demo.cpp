/** Follows a ticket office whose tickets come in order, and the random numbers that keep its tree low. */
#include <iostream>
#include <string>

#include "costs.hpp"
#include "mixed.hpp"
#include "treap.hpp"

using Office = Treap<int>;

/** A ticket and who holds it: a type of our own, ordered by the number on the ticket. */
struct Ticket {
    int number;
    std::string holder;
};

static bool operator<(const Ticket &a, const Ticket &b) {
    return a.number < b.number;
}

static std::ostream &operator<<(std::ostream &out, const Ticket &ticket) {
    return out << ticket.number << ' ' << ticket.holder;
}

/** Writes each part of the tree in brackets, (left key right), each key with the number it drew. */
static void shape(const Office::Node *node) {
    if (node == nullptr) {
        std::cout << '-';
    } else if (node->left == nullptr && node->right == nullptr) {
        std::cout << node->key << ':' << node->draw;
    } else {
        std::cout << '(';
        shape(node->left);
        std::cout << ' ' << node->key << ':' << node->draw << ' ';
        shape(node->right);
        std::cout << ')';
    }
}

static void show(const char *label, const Office &tree) {
    std::cout << "  " << label;
    shape(tree.root());
    std::cout << '\n';
}

template <typename K>
static void print(const K &key, void *comma) {
    const char *&before = *static_cast<const char **>(comma);
    std::cout << before << key;
    before = ", ";
}

/** The tickets a search looks at: those from the top down to the number, or to where it would be. */
static int looks(const Office &tree, int number) {
    int n = 0;
    for (const Office::Node *node = tree.root(); node != nullptr; node = number < node->key ? node->left : node->right) {
        n++;
        if (node->key == number) {
            break;
        }
    }
    return n;
}

static long costs(const char *what, const Office &tree, int n) {
    static long looked[1000];
    long worst = 0;
    for (int i = 0; i < n; i++) {
        looked[i] = looks(tree, i);
        worst = looked[i] > worst ? looked[i] : worst;
    }
    print_costs(what, looked, n, "tickets looked at");
    return worst;
}

int main() {
    std::cout << std::boolalpha;
    std::cout << "Tickets come in order\n";
    std::cout << "  a ticket office gives out ticket 1, then 2, then 3, and must find any of them quickly\n";
    std::cout << "  that is the worst order for a plain search tree, which becomes one long line\n";
    std::cout << "  tickets in a random order would make a low tree, but nobody can choose the order\n";

    std::cout << "\nA number out of a hat\n";
    std::cout << "  so every ticket also draws a number, and a higher number goes above a lower one\n";
    Office tree;
    tree.insert(1, 40);
    tree.insert(2, 90);
    tree.insert(3, 10);
    std::cout << "  ticket 1 draws 40, 2 draws 90 and 3 draws 10\n";
    show("as (left, ticket:draw, right): ", tree);
    std::cout << "  from left to right the tickets are in order; from top to bottom the draws go down\n";

    std::cout << "\nA new ticket\n";
    tree.insert(4, 70);
    std::cout << "  ticket 4 draws 70: below 90, but above 10, so 3 goes down on its left\n";
    show("", tree);

    std::cout << "\nA lucky draw\n";
    tree.insert(5, 95);
    std::cout << "  ticket 5 draws 95, the highest, so it goes to the very top, with all smaller tickets on its left\n";
    show("", tree);
    tree.insert(6, 60);
    tree.insert(7, 80);
    show("6 draws 60 and 7 draws 80: ", tree);

    std::cout << "\nA ticket is finished\n";
    tree.remove(5);
    std::cout << "  ticket 5 leaves two parts, the smaller tickets and the larger ones\n";
    show("they are merged: again and again, the top with the higher draw goes above: ", tree);
    std::cout << "  contains(5) = " << tree.contains(5) << " and contains(6) = " << tree.contains(6) << "; the tickets left are ";
    const char *comma = "";
    tree.in_order(print, &comma);
    std::cout << '\n';

    std::cout << "\nThe order they came in does not matter\n";
    Office other;
    other.insert(7, 80);
    other.insert(3, 10);
    other.insert(6, 60);
    other.insert(1, 40);
    other.insert(4, 70);
    other.insert(2, 90);
    show("the same tickets with the same draws, given out in another order: ", other);
    std::cout << "  it is the same tree, because only the draws decide who is above whom\n";

    std::cout << "\nAny key with an order\n";
    Treap<Ticket> tickets;
    tickets.insert({12, "Ann"});
    tickets.insert({10, "Ben"});
    tickets.insert({11, "Cat"});
    comma = "";
    std::cout << "  Treap<Ticket>, ordered by number: ";
    tickets.in_order(print, &comma);
    std::cout << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    mixed_order(order, n);
    Office mixed, sorted, unlucky;
    for (int i = 0; i < n; i++) {
        mixed.insert(order[i]);
        sorted.insert(i);
        unlucky.insert(i, i);
    }
    costs("1,000 tickets that arrived in a mixed order", mixed, n);
    long deepest = costs("1,000 tickets that arrived in order", sorted, n);
    costs("1,000 tickets whose draws happen to be in order too", unlucky, n);
    std::cout << "  no order of arrival can cause that bad day, only the draws, and they are next to impossible\n";
    std::cout << "  contains, insert and remove: best O(1) for the ticket at the top, average O(log n), worst O(n)\n";
    std::cout << "  call stack: one call for each row, " << deepest << " deep at most for the tickets that arrived in order\n";
    std::cout << "  space: O(n), two pointers and one drawn number for each ticket\n";
    std::cout << "  already in C++: nothing; std::set keeps its tree low without using chance\n";
    return 0;
}

/** Follows the game of higher or lower when the numbers arrive in order, and a tree that stays fair. */
#include <iostream>
#include <string>

#include "avl_tree.hpp"
#include "costs.hpp"
#include "mixed.hpp"

using Numbers = AvlTree<int>;

/** Someone who joins the game: a type of our own, ordered by name. */
struct Player {
    std::string name;
    int age;
};

static bool operator<(const Player &a, const Player &b) {
    return a.name < b.name;
}

static std::ostream &operator<<(std::ostream &out, const Player &p) {
    return out << p.name << " (" << p.age << ")";
}

static void print(const Player &player, void *comma) {
    const char *&before = *static_cast<const char **>(comma);
    std::cout << before << player;
    before = ", ";
}

/** Writes each part of the tree in brackets: (left key right). */
static void shape(const Numbers::Node *node) {
    if (node == nullptr) {
        std::cout << '-';
    } else if (node->left == nullptr && node->right == nullptr) {
        std::cout << node->key;
    } else {
        std::cout << '(';
        shape(node->left);
        std::cout << ' ' << node->key << ' ';
        shape(node->right);
        std::cout << ')';
    }
}

static void show(const char *label, const Numbers &tree) {
    std::cout << "  " << label;
    shape(tree.root());
    std::cout << '\n';
}

/** The questions a search asks: the nodes on the way to the key, or to the empty place where it would be. */
static int questions(const Numbers &tree, int key) {
    int n = 0;
    for (const Numbers::Node *node = tree.root(); node != nullptr; node = key < node->key ? node->left : node->right) {
        n++;
        if (node->key == key) {
            break;
        }
    }
    return n;
}

static void costs(const char *what, const Numbers &tree, int n) {
    static long asked[1000];
    for (int i = 0; i < n; i++) {
        asked[i] = questions(tree, i);
    }
    print_costs(what, asked, n, "questions");
}

int main() {
    std::cout << "An unfair game\n";
    std::cout << "  in the game of higher or lower, a good first question splits the numbers in two halves\n";
    std::cout << "  but let 1, 2, 3, 4, 5, 6, 7 arrive in that order, and a plain search tree asks: is it 1? is it 2? is it 3?\n";
    std::cout << "  each number hangs to the right of the last, so finding 7 takes 7 questions\n";

    std::cout << "\nA rule that keeps it fair\n";
    std::cout << "  at every number, the left and right sides may differ by one row at most\n";
    Numbers tree;
    tree.insert(1);
    tree.insert(2);
    show("1 and 2, as (left, key, right), with one row more on the right, which is allowed: ", tree);

    std::cout << "\nOne turn\n";
    std::cout << "  3 would make it (- 1 (- 2 3)): no rows on the left of 1, but two on the right\n";
    tree.insert(3);
    show("so 2 comes up and 1 goes down on its left: ", tree);
    std::cout << "  the order is still 1, 2, 3; only the first question has changed\n";

    std::cout << "\nThe other numbers arrive\n";
    tree.insert(4);
    show("4 arrives: ", tree);
    tree.insert(5);
    show("5 arrives: ", tree);
    tree.insert(6);
    show("6 arrives: ", tree);
    tree.insert(7);
    show("7 arrives: ", tree);
    std::cout << "  finding 7 now takes " << questions(tree, 7) << " questions, not 7\n";

    std::cout << "\nTwo turns\n";
    Numbers bent;
    bent.insert(10);
    bent.insert(30);
    std::cout << "  10, 30 and then 20 would make (- 10 (20 30 -)): the extra row is on the inside\n";
    bent.insert(20);
    show("one turn puts 20 above 30, and a second puts it above 10: ", bent);

    std::cout << "\nNumbers taken out\n";
    tree.remove(1);
    tree.remove(3);
    show("without 1 and 3: ", tree);
    tree.remove(2);
    show("without 2 the left of 4 is empty and the right has two rows, so 6 comes up: ", tree);

    std::cout << "\nAny key with an order\n";
    AvlTree<Player> players;
    players.insert({"Ann", 31});
    players.insert({"Ben", 9});
    players.insert({"Cat", 54});
    const char *comma = "";
    std::cout << "  AvlTree<Player>, ordered by name: ";
    players.in_order(print, &comma);
    std::cout << "\n  they came in order of name, and the first question is still the middle one: " << players.root()->key << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    mixed_order(order, n);
    Numbers mixed, sorted;
    for (int i = 0; i < n; i++) {
        mixed.insert(order[i]);
        sorted.insert(i);
    }
    costs("1,000 numbers that arrived in a mixed order", mixed, n);
    costs("1,000 numbers that arrived sorted", sorted, n);
    std::cout << "  a plain search tree needs 1,000 questions for the worst of the sorted ones\n";
    std::cout << "  the price: an insertion makes at most two turns, and a removal at most two in each row, each O(1)\n";
    std::cout << "  contains, insert and remove: O(log n) on average and at worst; best O(1), when the root is the one sought\n";
    std::cout << "  call stack: " << sorted.height() + 1 << " calls deep to look for a number beyond the last one\n";
    std::cout << "  it cannot overflow: even a million numbers never make more than 28 rows\n";
    std::cout << "  space: O(n), two pointers and a height for each key\n";
    std::cout << "  already in C++: std::set does the same job, usually with a red-black tree inside\n";
    return 0;
}

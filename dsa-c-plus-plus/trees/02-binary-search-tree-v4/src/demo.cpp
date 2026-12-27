/** Follows a guessing game, higher or lower, and the tree that its questions make. */
#include <iostream>
#include <string>

#include "binary_search_tree.hpp"
#include "costs.hpp"
#include "mixed.hpp"

using Numbers = BinarySearchTree<int>;

/** A guess and the player who made it: a type of our own, ordered by the number. */
struct Guess {
    int number;
    std::string player;
};

static bool operator<(const Guess &a, const Guess &b) {
    return a.number < b.number;
}

static std::ostream &operator<<(std::ostream &out, const Guess &g) {
    return out << g.number << " by " << g.player;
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

template <typename K>
static void print(const K &key, void *comma) {
    const char *&before = *static_cast<const char **>(comma);
    std::cout << before << key;
    before = ", ";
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

static long costs(const char *what, const Numbers &tree, int n) {
    static long asked[1000];
    long worst = 0;
    for (int i = 0; i < n; i++) {
        asked[i] = questions(tree, i);
        worst = asked[i] > worst ? asked[i] : worst;
    }
    print_costs(what, asked, n, "questions");
    return worst;
}

int main() {
    std::cout << std::boolalpha;
    std::cout << "Higher or lower?\n";
    std::cout << "  a number between 1 and 100: is it 50? higher; is it 75? lower; is it 62? yes\n";
    std::cout << "  every answer throws away half of what is left, so 7 questions are always enough\n";
    std::cout << "  a sorted array can be searched like that, but a new number has to push the others along\n";

    std::cout << "\nQuestions in a tree\n";
    Numbers tree;
    for (int number : {50, 25, 75, 12, 37, 62, 87}) {
        tree.insert(number);
    }
    std::cout << "  50 is asked first, so it is the root; 25 is lower and goes left; 75 is higher and goes right\n";
    show("as (left, key, right): ", tree);

    std::cout << "\nPlaying the game\n";
    std::cout << "  contains(37) = " << tree.contains(37) << ": lower than 50, higher than 25, found: " << questions(tree, 37) << " questions\n";
    std::cout << "  contains(40) = " << tree.contains(40) << ": higher than 37, and nothing is there: " << questions(tree, 40) << " questions\n";
    tree.insert(40);
    show("that empty place is exactly where 40 belongs, so insert(40) puts it there: ", tree);

    std::cout << "\nAll in order\n";
    const char *comma = "";
    std::cout << "  left side, key, right side: ";
    tree.in_order(print, &comma);
    std::cout << "\n  min() = " << tree.min() << ", as far left as possible; max() = " << tree.max() << ", as far right\n";

    std::cout << "\nNumbers taken out\n";
    tree.remove(12);
    show("12 has nothing below it, so it just goes: ", tree);
    tree.remove(37);
    show("37 has one side, and that side takes its place: ", tree);
    tree.remove(50);
    show("50 has two sides, so the next larger number, 62, takes its place: ", tree);

    std::cout << "\nAny key with an order\n";
    BinarySearchTree<Guess> guesses;
    guesses.insert({41, "Ann"});
    guesses.insert({73, "Ben"});
    guesses.insert({18, "Cat"});
    comma = "";
    std::cout << "  BinarySearchTree<Guess>, ordered by the number: ";
    guesses.in_order(print, &comma);
    std::cout << "\n  the tree uses < and nothing else, so a type without it does not compile\n";

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    mixed_order(order, n);
    Numbers mixed, sorted;
    for (int i = 0; i < n; i++) {
        mixed.insert(order[i]);
        sorted.insert(i);
    }
    long deepest = costs("1,000 numbers that arrived in a mixed order", mixed, n);
    costs("1,000 numbers that arrived sorted", sorted, n);
    std::cout << "  sorted, every number is higher than the last, so the tree is one long line to the right\n";
    std::cout << "  contains, insert and remove: O(height), which is O(log n) on average and O(n) at worst\n";
    std::cout << "  call stack: one call for each question, up to " << deepest << " in the mixed tree and 1000 in the sorted one\n";
    std::cout << "  space: O(n), two pointers for each key\n";
    std::cout << "  already in C++: std::set, which also keeps itself balanced\n";
    return 0;
}

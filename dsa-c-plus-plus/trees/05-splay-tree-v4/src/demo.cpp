/** Follows a phone that keeps the contacts you call most at the top. */
#include <iostream>
#include <string>

#include "child.hpp"
#include "costs.hpp"
#include "mixed.hpp"
#include "splay_tree.hpp"

using Phone = SplayTree<std::string>;

/** A name and a phone number: a type of our own, ordered by the name. */
struct Contact {
    std::string name;
    std::string number;
};

static bool operator<(const Contact &a, const Contact &b) {
    return a.name < b.name;
}

static void print(const Contact &contact, void *comma) {
    const char *&before = *static_cast<const char **>(comma);
    std::cout << before << contact.name << " on " << contact.number;
    before = ", ";
}

/** Writes each part of the tree in brackets: (left key right). */
static void shape(const Phone::Node *node) {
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

static void show(const char *label, const Phone &phone) {
    std::cout << "  " << label;
    shape(phone.root());
    std::cout << '\n';
}

/** The contacts a search looks at: those from the top down to the name, or to where it would be. */
static int looks(const Phone &phone, const std::string &name) {
    int n = 0;
    for (const Phone::Node *node = phone.root(); node != nullptr; node = name < node->key ? node->left : node->right) {
        n++;
        if (node->key == name) {
            break;
        }
    }
    return n;
}

/** One of 1,000 made-up names, c000 to c999, which are in order. */
static std::string made_up(int i) {
    return "c" + std::to_string(i / 100) + std::to_string(i / 10 % 10) + std::to_string(i % 10);
}

static void call_the_end_of_a_long_line() {
    SplayTree<int> line;
    for (int i = 0; i < 1000000; i++) {
        line.insert(i);
    }
    line.contains(0);
}

int main() {
    std::cout << std::boolalpha;
    std::cout << "Some contacts are called more than others\n";
    std::cout << "  you call Ann every day and the plumber once a year\n";
    std::cout << "  a tree that keeps all its sides even makes both of them equally hard to find\n";
    std::cout << "  this one keeps no sides even: it puts whoever you just called at the top\n";

    std::cout << "\nSeven contacts\n";
    Phone phone;
    for (const char *name : {"Ann", "Ben", "Cat", "Dan", "Eve", "Fay", "Gus"}) {
        phone.insert(name);
    }
    std::cout << "  a new contact goes on top, so from Ann to Gus they make one long line\n";
    show("as (left, name, right): ", phone);

    std::cout << "\nCalling Ann\n";
    std::cout << "  Ann is at the bottom, so the search looks at " << looks(phone, "Ann") << " contacts\n";
    phone.contains("Ann");
    show("then turns bring Ann to the top: ", phone);
    std::cout << "  calling Ann again looks at " << looks(phone, "Ann") << '\n';
    std::cout << "  Ben was just above Ann, sixth from the top, and now needs " << looks(phone, "Ben") << ": the whole path became shorter\n";

    std::cout << "\nCalling two others\n";
    phone.contains("Dan");
    show("Dan: ", phone);
    phone.contains("Ann");
    show("Ann: ", phone);
    std::cout << "  those called lately are near the top, and the rest sink slowly\n";

    std::cout << "\nSomeone who is not there\n";
    bool found = phone.contains("Bob");
    std::cout << "  contains(Bob) = " << found << ", and the last contact looked at, " << phone.root()->key << ", comes to the top\n";
    phone.insert("Bob");
    show("that is a neighbour of Bob, so Bob can go right above: ", phone);

    std::cout << "\nA contact deleted\n";
    phone.remove("Bob");
    show("Bob comes to the top and is taken off, and the two sides are joined: ", phone);

    std::cout << "\nAny key with an order\n";
    SplayTree<Contact> contacts;
    contacts.insert({"Gus", "555 0103"});
    contacts.insert({"Ann", "555 0101"});
    contacts.insert({"Dan", "555 0102"});
    const char *comma = "";
    std::cout << "  SplayTree<Contact>, ordered by name: ";
    contacts.in_order(print, &comma);
    std::cout << "\n  at the top, the last one added: " << contacts.root()->key.name << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    static long looked[n];
    mixed_order(order, n);
    Phone tree;
    for (int i = 0; i < n; i++) {
        tree.insert(made_up(i));
    }
    std::cout << "  1,000 contacts typed in from A to Z make a line: calling the first looks at " << looks(tree, made_up(0)) << '\n';
    tree.contains(made_up(0));
    std::cout << "  calling the same one again looks at " << looks(tree, made_up(0)) << '\n';
    for (int i = 0; i < n; i++) {
        looked[i] = looks(tree, made_up(order[i]));
        tree.contains(made_up(order[i]));
    }
    print_costs("calling everyone once, in a mixed order", looked, n, "contacts looked at");
    for (int i = 0; i < n; i++) {               /* nine calls in ten go to one of five favourites */
        std::string name = made_up(order[i] % 10 == 0 ? order[i] : order[i] % 5 * 200);
        looked[i] = looks(tree, name);
        tree.contains(name);
    }
    print_costs("1,000 calls, nine in ten to the same five", looked, n, "contacts looked at");
    std::cout << "  contains, insert and remove: best O(1), average O(log n) over many calls, worst O(n) for a single one\n";
    std::cout << "  call stack: one call for two rows, so about " << n / 2 << " calls deep for that line of 1,000\n";
    std::cout << "  a line of 1,000,000: " << run_in_child(call_the_end_of_a_long_line) << '\n';
    std::cout << "  space: O(n), two pointers for each contact and nothing to keep the tree in shape\n";
    std::cout << "  the price: even a search changes the tree, so two threads cannot search at the same time\n";
    std::cout << "  already in C++: nothing; std::map usually keeps its sides even instead\n";
    return 0;
}

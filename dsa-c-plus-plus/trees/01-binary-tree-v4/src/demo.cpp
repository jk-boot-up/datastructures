/** Follows someone who draws a family tree: a person, two parents above, and their parents above them. */
#include <iostream>
#include <string>

#include "binary_tree.hpp"
#include "child.hpp"

/** A person in the family: a type of our own, to show that the tree holds any type. */
struct Person {
    std::string name;
    int born;

    bool operator==(const Person &) const = default;
};

static std::ostream &operator<<(std::ostream &out, const Person &p) {
    return out << p.name << ' ' << p.born;
}

using Family = BinaryTree<Person>;
using Numbers = BinaryTree<int>;

static Person person(const char *name, int born) {
    return Person{name, born};
}

/** Prints an element of a walk, with a comma before every one but the first. */
template <typename T>
static void print(const T &data, void *comma) {
    const char *&before = *static_cast<const char **>(comma);
    std::cout << before << data;
    before = ", ";
}

template <typename T>
static void show(const char *label, const BinaryTree<T> &tree, void (BinaryTree<T>::*walk)(typename BinaryTree<T>::Visit, void *) const) {
    const char *comma = "";
    std::cout << "  " << label;
    (tree.*walk)(print, &comma);
    std::cout << '\n';
}

static void count(const int &, void *visits) {
    ++*static_cast<int *>(visits);
}

static int visits(const Numbers &tree) {
    int n = 0;
    tree.in_order(count, &n);
    return n;
}

/** The nodes find looks at until it meets the one sought, or all of them: they come in pre-order. */
static int looked_at(const Family::Node *node, const Family::Node *sought, bool &met) {
    if (node == nullptr || met) {
        return 0;
    }
    met = node == sought;
    int n = 1 + looked_at(node->left, sought, met);
    return n + looked_at(node->right, sought, met);
}

/** Fills the tree with n nodes: a chain to the left, or one that fills every row. */
static void fill(Numbers &tree, int n, bool chain) {
    Numbers::Node **nodes = new Numbers::Node *[n];
    nodes[0] = tree.set_root(0);
    for (int i = 1; i < n; i++) {
        Numbers::Node *above = nodes[chain ? i - 1 : (i - 1) / 2];
        nodes[i] = chain || i % 2 == 1 ? tree.set_left(above, i) : tree.set_right(above, i);
    }
    delete[] nodes;
}

static void walk_a_long_chain() {
    Numbers deep;
    fill(deep, 1000000, true);
    visits(deep);
}

int main() {
    std::cout << "Everyone has two parents\n";
    Family tree;
    Family::Node *ida = tree.set_root(person("Ida", 2001));
    Family::Node *ruth = tree.set_left(ida, person("Ruth", 1972));
    Family::Node *omar = tree.set_right(ida, person("Omar", 1970));
    tree.set_left(ruth, person("Nell", 1945));
    tree.set_right(ruth, person("Karl", 1941));
    tree.set_right(omar, person("Vera", 1938));
    std::cout << "  Ida's parents are Ruth and Omar; Ruth's are Nell and Karl; only Vera is known of Omar's\n";
    std::cout << "  a list cannot show this: after Ruth, who comes next, Omar or Nell?\n";
    std::cout << "  in a tree each person has a place on the left and a place on the right for the two above them\n";
    std::cout << "  it holds " << tree.size() << " people in " << tree.height() << " generations, and the root is " << tree.root()->data << '\n';

    std::cout << "\nReading it generation by generation\n";
    show("level order: ", tree, &Family::level_order);

    std::cout << "\nFollowing one side to the end\n";
    show("pre-order, a person before the parents: ", tree, &Family::pre_order);
    show("in-order, a person between the parents: ", tree, &Family::in_order);
    show("post-order, a person after both parents: ", tree, &Family::post_order);
    std::cout << "  the three take the same path; they differ only in when they write the name down\n";

    std::cout << "\nThe way back\n";
    std::cout << "  in_order(Ida) calls in_order(Ruth), which calls in_order(Nell); each call waits for the one it made\n";
    std::cout << "  " << tree.height() + 1 << " calls deep: the " << tree.height() << " generations, and one call that finds nobody\n";

    std::cout << "\nIs Karl in the family?\n";
    bool met = false;
    std::cout << "  find(Karl) visits " << looked_at(tree.root(), tree.find(person("Karl", 1941)), met) << " people\n";
    met = false;
    std::cout << "  find(Zoe) finds " << (tree.find(person("Zoe", 1990)) == nullptr ? "nobody" : "someone");
    std::cout << ", after all " << looked_at(tree.root(), nullptr, met) << ", because nothing says which side to try\n";

    std::cout << "\nOne tree, any type\n";
    BinaryTree<char> sum;
    BinaryTree<char>::Node *times = sum.set_root('x');
    BinaryTree<char>::Node *plus = sum.set_left(times, '+');
    sum.set_left(plus, '2');
    sum.set_right(plus, '3');
    sum.set_right(times, '4');
    show("BinaryTree<char> for the sum (2 + 3) x 4, in post-order: ", sum, &BinaryTree<char>::post_order);
    std::cout << "  a calculator works in that order: both numbers first, and then what to do with them\n";

    std::cout << "\nGood days and bad days\n";
    Numbers full, chain;
    fill(full, 1023, false);
    fill(chain, 1023, true);
    std::cout << "  1,023 people with every row full: " << visits(full) << " visits, height " << full.height() << '\n';
    std::cout << "  1,023 people, each with one known parent: " << visits(chain) << " visits, height " << chain.height() << '\n';
    std::cout << "  every walk visits every node once: O(n) time in the best, average and worst case\n";
    std::cout << "  space for the way back: O(height), from about log2(n) in a full tree to n in a chain\n";
    std::cout << "  a chain of 1,000,000: " << run_in_child(walk_a_long_chain) << '\n';
    std::cout << "  a full tree of that size is only 21 calls deep\n";
    std::cout << "  already in C++: nothing general; std::map has a tree inside, but does not show it\n";
    return 0;
}

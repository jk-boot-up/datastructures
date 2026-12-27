/** Every behaviour the B-tree must have, including its edge cases. */
#include <initializer_list>
#include <random>
#include <set>
#include <string>

#include "b_tree.hpp"
#include "check.hpp"

using Tree = BTree<int>;

static std::string shape(const Tree::Node *node) {
    std::string text;
    for (int i = 0; i <= node->count; i++) {
        text += node->leaf ? "" : shape(node->below[i]);
        text += i < node->count ? " " + std::to_string(node->keys[i]) + " " : "";
    }
    return "(" + text + ")";
}

static void append(const int &key, void *text) {
    *static_cast<std::string *>(text) += std::to_string(key) + " ";
}

static std::string in_order(const Tree &tree) {
    std::string text;
    tree.in_order(append, &text);
    return text;
}

static void fill(Tree &tree, std::initializer_list<int> keys) {
    for (int key : keys) {
        CHECK(tree.insert(key));
    }
}

/** Checks how full each node is and that the lowest nodes are all in one row, and returns the number of rows. */
static int check(const Tree::Node *node, int fewest, bool top) {
    CHECK(top || node->count >= fewest);
    if (node->leaf) {
        return 1;
    }
    int rows = check(node->below[0], fewest, false);
    for (int i = 1; i <= node->count; i++) {
        CHECK_EQ(check(node->below[i], fewest, false), rows);
    }
    return rows + 1;
}

static void an_empty_tree_has_nothing() {
    Tree tree(3);
    CHECK(!tree.contains(1));
    CHECK(!tree.remove(1));
    CHECK_EQ(in_order(tree), "");
    CHECK_EQ(tree.height(), 1);
}

static void a_node_holds_an_odd_number_of_keys() {
    CHECK_THROWS(Tree(1), std::invalid_argument);
    CHECK_THROWS(Tree(4), std::invalid_argument);
}

static void the_middle_key_of_a_full_node_goes_up() {
    Tree tree(3);
    fill(tree, {1, 2, 3, 4});
    CHECK_EQ(shape(tree.root()), "(( 1 ) 2 ( 3  4 ))");
    CHECK_EQ(in_order(tree), "1 2 3 4 ");
}

static void a_key_is_kept_once_even_when_a_split_moves_it() {
    Tree tree(3);
    fill(tree, {1, 2, 3});
    CHECK(!tree.insert(2));
    CHECK(!tree.insert(1));
    CHECK_EQ(tree.size(), 3);
    CHECK_EQ(in_order(tree), "1 2 3 ");
}

static void a_neighbour_lends_a_key() {
    Tree tree(3);
    fill(tree, {1, 2, 3, 4});
    CHECK(tree.remove(1));
    CHECK_EQ(shape(tree.root()), "(( 2 ) 3 ( 4 ))");
    CHECK(tree.remove(4));
    CHECK_EQ(shape(tree.root()), "( 2  3 )");
}

static void it_behaves_like_a_set_for_nodes_of_every_size() {
    for (int most = 3; most <= 11; most += 2) {
        std::mt19937 random(static_cast<unsigned>(most));
        std::set<int> expected;
        Tree tree(most);
        for (int i = 0; i < 4000; i++) {
            int key = static_cast<int>(random() % 300);
            if (random() % 100 < (i / 1000 % 2 == 0 ? 70u : 30u)) {
                CHECK_EQ(tree.insert(key), expected.insert(key).second);
            } else {
                CHECK_EQ(tree.remove(key), expected.erase(key) == 1);
            }
            int probe = static_cast<int>(random() % 300);
            CHECK_EQ(tree.contains(probe), expected.count(probe) == 1);
            CHECK_EQ(tree.size(), static_cast<int>(expected.size()));
            if (i % 20 == 0) {
                CHECK_EQ(check(tree.root(), most / 2, true), tree.height());
                std::string text;
                for (int k : expected) {
                    append(k, &text);
                }
                CHECK_EQ(in_order(tree), text);
            }
        }
    }
}

void run_tests() {
    RUN(an_empty_tree_has_nothing);
    RUN(a_node_holds_an_odd_number_of_keys);
    RUN(the_middle_key_of_a_full_node_goes_up);
    RUN(a_key_is_kept_once_even_when_a_split_moves_it);
    RUN(a_neighbour_lends_a_key);
    RUN(it_behaves_like_a_set_for_nodes_of_every_size);
}

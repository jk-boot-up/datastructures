/** Every behaviour the binary search tree must have, including its edge cases. */
#include <initializer_list>
#include <random>
#include <set>
#include <string>

#include "binary_search_tree.hpp"
#include "check.hpp"

using Tree = BinarySearchTree<int>;

static std::string shape(const Tree::Node *node) {
    if (node == nullptr) {
        return "-";
    }
    std::string key = std::to_string(node->key);
    return node->left == nullptr && node->right == nullptr ? key : "(" + shape(node->left) + " " + key + " " + shape(node->right) + ")";
}

static void append(const int &key, void *text) {
    *static_cast<std::string *>(text) += std::to_string(key) + " ";
}

static std::string in_order(Tree &tree) {
    std::string text;
    tree.in_order(append, &text);
    return text;
}

static void fill(Tree &tree, std::initializer_list<int> keys) {
    for (int key : keys) {
        CHECK(tree.insert(key));
    }
}

static void an_empty_tree_has_nothing() {
    Tree tree;
    CHECK(!tree.contains(1));
    CHECK(!tree.remove(1));
    CHECK_EQ(in_order(tree), "");
    CHECK_THROWS(tree.min(), std::logic_error);
    CHECK_THROWS(tree.max(), std::logic_error);
}

static void smaller_goes_left_and_larger_right() {
    Tree tree;
    fill(tree, {5, 2, 8, 1, 3});
    CHECK_EQ(shape(tree.root()), "((1 2 3) 5 8)");
    CHECK_EQ(in_order(tree), "1 2 3 5 8 ");
    CHECK_EQ(shape(tree.root()), "((1 2 3) 5 8)");      /* the walk left the tree as it was */
    CHECK_EQ(tree.min(), 1);
    CHECK_EQ(tree.max(), 8);
    CHECK(!tree.insert(3));
    CHECK_EQ(tree.size(), 5);
}

static void a_node_with_none_one_or_two_sides_can_be_removed() {
    Tree tree;
    fill(tree, {5, 2, 8, 3, 7, 9});
    CHECK(tree.remove(9));
    CHECK_EQ(shape(tree.root()), "((- 2 3) 5 (7 8 -))");
    CHECK(tree.remove(2));
    CHECK_EQ(shape(tree.root()), "(3 5 (7 8 -))");
    CHECK(tree.remove(5));
    CHECK_EQ(shape(tree.root()), "(3 7 8)");
    CHECK(tree.remove(7) && tree.remove(8) && tree.remove(3));
    CHECK(tree.root() == nullptr);
    CHECK_EQ(tree.size(), 0);
}

static void it_behaves_like_a_set_on_random_work() {
    std::mt19937 random(59);
    std::set<int> expected;
    Tree tree;
    for (int i = 0; i < 8000; i++) {
        int key = static_cast<int>(random() % 200);
        if (random() % 2 == 0) {
            CHECK_EQ(tree.insert(key), expected.insert(key).second);
        } else {
            CHECK_EQ(tree.remove(key), expected.erase(key) == 1);
        }
        int probe = static_cast<int>(random() % 200);
        CHECK_EQ(tree.contains(probe), expected.count(probe) == 1);
        CHECK_EQ(tree.size(), static_cast<int>(expected.size()));
        if (i % 50 == 0) {
            std::string text;
            for (int k : expected) {
                append(k, &text);
            }
            CHECK_EQ(in_order(tree), text);
        }
    }
}

void run_tests() {
    RUN(an_empty_tree_has_nothing);
    RUN(smaller_goes_left_and_larger_right);
    RUN(a_node_with_none_one_or_two_sides_can_be_removed);
    RUN(it_behaves_like_a_set_on_random_work);
}

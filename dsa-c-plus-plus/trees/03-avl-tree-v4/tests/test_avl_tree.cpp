/** Every behaviour the AVL tree must have, including its edge cases. */
#include <cstdlib>
#include <initializer_list>
#include <random>
#include <set>
#include <string>

#include "avl_tree.hpp"
#include "check.hpp"

using Tree = AvlTree<int>;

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

/** Checks every height and every balance, and returns the number of rows. */
static int check(const Tree::Node *node) {
    if (node == nullptr) {
        return 0;
    }
    int left = check(node->left), right = check(node->right);
    CHECK(std::abs(left - right) <= 1);
    CHECK_EQ(node->height, 1 + (left > right ? left : right));
    return node->height;
}

static void an_empty_tree_has_nothing() {
    Tree tree;
    CHECK(!tree.contains(1));
    CHECK(!tree.remove(1));
    CHECK_EQ(in_order(tree), "");
    CHECK_EQ(tree.height(), 0);
}

static void the_four_ways_to_become_uneven_all_end_the_same() {
    for (std::initializer_list<int> keys : {std::initializer_list<int>{1, 2, 3}, {3, 2, 1}, {1, 3, 2}, {3, 1, 2}}) {
        Tree tree;
        fill(tree, keys);
        CHECK_EQ(shape(tree.root()), "(1 2 3)");
    }
}

static void a_key_is_kept_once() {
    Tree tree;
    fill(tree, {5, 2, 8});
    CHECK(!tree.insert(2));
    CHECK_EQ(tree.size(), 3);
    CHECK_EQ(in_order(tree), "2 5 8 ");
}

static void removing_can_turn_the_path_too() {
    Tree tree;
    fill(tree, {4, 2, 6, 5, 7});
    CHECK(tree.remove(2));
    CHECK_EQ(shape(tree.root()), "((- 4 5) 6 7)");
    CHECK(tree.remove(6));
    check(tree.root());
    CHECK_EQ(in_order(tree), "4 5 7 ");
}

static void sorted_keys_make_a_low_tree() {
    Tree tree;
    for (int i = 0; i < 20000; i++) {
        tree.insert(i);
    }
    CHECK_EQ(check(tree.root()), 15);
}

static void it_behaves_like_a_set_and_stays_even_on_random_work() {
    std::mt19937 random(61);
    std::set<int> expected;
    Tree tree;
    for (int i = 0; i < 8000; i++) {
        int key = static_cast<int>(random() % 300);
        if (random() % 2 == 0) {
            CHECK_EQ(tree.insert(key), expected.insert(key).second);
        } else {
            CHECK_EQ(tree.remove(key), expected.erase(key) == 1);
        }
        int probe = static_cast<int>(random() % 300);
        CHECK_EQ(tree.contains(probe), expected.count(probe) == 1);
        CHECK_EQ(tree.size(), static_cast<int>(expected.size()));
        if (i % 20 == 0) {
            check(tree.root());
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
    RUN(the_four_ways_to_become_uneven_all_end_the_same);
    RUN(a_key_is_kept_once);
    RUN(removing_can_turn_the_path_too);
    RUN(sorted_keys_make_a_low_tree);
    RUN(it_behaves_like_a_set_and_stays_even_on_random_work);
}

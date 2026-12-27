/** Every behaviour the red-black tree must have, including its edge cases. */
#include <random>
#include <set>
#include <string>

#include "check.hpp"
#include "red_black_tree.hpp"

using Tree = RedBlackTree<std::string>;

static std::string shape(const Tree::Node *node) {
    if (node == nullptr) {
        return "-";
    }
    std::string key = node->key + (node->red ? "*" : "");
    return node->left == nullptr && node->right == nullptr ? key : "(" + shape(node->left) + " " + key + " " + shape(node->right) + ")";
}

static void append(const std::string &key, void *text) {
    *static_cast<std::string *>(text) += key + " ";
}

static std::string in_order(const Tree &tree) {
    std::string text;
    tree.in_order(append, &text);
    return text;
}

static void fill(Tree &tree, const std::string &keys) {
    for (char key : keys) {
        CHECK(tree.insert(std::string(1, key)));
    }
}

/** Checks both rules, and returns the number of black nodes on every way down. */
static int check(const Tree::Node *node) {
    if (node == nullptr) {
        return 0;
    }
    CHECK(!(node->red && node->left != nullptr && node->left->red));
    CHECK(!(node->red && node->right != nullptr && node->right->red));
    int left = check(node->left);
    CHECK_EQ(left, check(node->right));
    return left + (node->red ? 0 : 1);
}

static void an_empty_tree_has_nothing() {
    Tree tree;
    CHECK(!tree.contains("a"));
    CHECK(!tree.remove("a"));
    CHECK_EQ(in_order(tree), "");
    CHECK(tree.root() == nullptr);
}

static void the_four_ways_to_have_two_reds_all_end_the_same() {
    for (const char *keys : {"abc", "cba", "acb", "cab"}) {
        Tree tree;
        fill(tree, keys);
        CHECK_EQ(shape(tree.root()), "(a* b c*)");
    }
}

static void reds_on_both_sides_only_change_colour() {
    Tree tree;
    fill(tree, "abcd");
    CHECK_EQ(shape(tree.root()), "(a b (- c d*))");
}

static void a_key_is_kept_once() {
    Tree tree;
    fill(tree, "bac");
    CHECK(!tree.insert("a"));
    CHECK_EQ(tree.size(), 3);
    CHECK_EQ(in_order(tree), "a b c ");
}

static void every_key_can_be_removed_from_every_tree_of_a_few_keys() {
    const std::string letters = "abcdefghijklmnop";
    for (size_t n = 1; n <= letters.size(); n++) {
        for (size_t gone = 0; gone < n; gone++) {
            for (bool backwards : {false, true}) {
                std::string keys = letters.substr(0, n);
                Tree tree;
                fill(tree, backwards ? std::string(keys.rbegin(), keys.rend()) : keys);
                CHECK(tree.remove(letters.substr(gone, 1)));
                check(tree.root());
                CHECK_EQ(tree.size(), static_cast<int>(n) - 1);
            }
        }
    }
}

static void it_behaves_like_a_set_and_keeps_the_rules_on_random_work() {
    std::mt19937 random(67);
    std::set<std::string> expected;
    Tree tree;
    for (int i = 0; i < 8000; i++) {
        std::string key = std::to_string(random() % 300);
        if (random() % 2 == 0) {
            CHECK_EQ(tree.insert(key), expected.insert(key).second);
        } else {
            CHECK_EQ(tree.remove(key), expected.erase(key) == 1);
        }
        std::string probe = std::to_string(random() % 300);
        CHECK_EQ(tree.contains(probe), expected.count(probe) == 1);
        CHECK_EQ(tree.size(), static_cast<int>(expected.size()));
        CHECK(tree.root() == nullptr || !tree.root()->red);
        if (i % 20 == 0) {
            check(tree.root());
            std::string text;
            for (const std::string &k : expected) {
                append(k, &text);
            }
            CHECK_EQ(in_order(tree), text);
        }
    }
}

void run_tests() {
    RUN(an_empty_tree_has_nothing);
    RUN(the_four_ways_to_have_two_reds_all_end_the_same);
    RUN(reds_on_both_sides_only_change_colour);
    RUN(a_key_is_kept_once);
    RUN(every_key_can_be_removed_from_every_tree_of_a_few_keys);
    RUN(it_behaves_like_a_set_and_keeps_the_rules_on_random_work);
}

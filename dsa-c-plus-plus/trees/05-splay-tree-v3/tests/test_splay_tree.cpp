/** Every behaviour the splay tree must have, including its edge cases. */
#include <random>
#include <set>
#include <string>

#include "check.hpp"
#include "splay_tree.hpp"

using Tree = SplayTree<std::string>;

static std::string shape(const Tree::Node *node) {
    if (node == nullptr) {
        return "-";
    }
    return node->left == nullptr && node->right == nullptr ? node->key
         : "(" + shape(node->left) + " " + node->key + " " + shape(node->right) + ")";
}

static void append(const std::string &key, void *text) {
    *static_cast<std::string *>(text) += key + " ";
}

static std::string in_order(Tree &tree) {
    std::string text;
    tree.in_order(append, &text);
    return text;
}

static void fill(Tree &tree, const std::string &keys) {
    for (char key : keys) {
        CHECK(tree.insert(std::string(1, key)));
    }
}

static void an_empty_tree_has_nothing() {
    Tree tree;
    CHECK(!tree.contains("a"));
    CHECK(!tree.remove("a"));
    CHECK_EQ(in_order(tree), "");
    CHECK(tree.root() == nullptr);
}

static void the_key_sought_comes_to_the_top() {
    Tree tree;
    fill(tree, "abcdefg");
    for (const char *key : {"d", "a", "g", "c", "b", "f", "e"}) {
        CHECK(tree.contains(key));
        CHECK_EQ(tree.root()->key, key);
        CHECK_EQ(in_order(tree), "a b c d e f g ");
    }
}

static void two_turns_the_same_way_start_at_the_top() {
    Tree tree;
    fill(tree, "abc");
    CHECK_EQ(shape(tree.root()), "((a b -) c -)");
    tree.contains("a");
    CHECK_EQ(shape(tree.root()), "(- a (- b c))");
}

static void a_neighbour_comes_up_when_the_key_is_not_there() {
    Tree tree;
    fill(tree, "aceg");
    CHECK(!tree.contains("d"));
    CHECK(tree.root()->key == "c" || tree.root()->key == "e");
    CHECK(!tree.contains("z"));
    CHECK_EQ(tree.root()->key, "g");
}

static void keys_can_be_removed_from_the_ends_and_the_middle() {
    Tree tree;
    fill(tree, "abcde");
    CHECK(!tree.insert("c"));
    CHECK_EQ(tree.size(), 5);
    CHECK(tree.remove("a") && tree.remove("e") && tree.remove("c"));
    CHECK(!tree.remove("c"));
    CHECK_EQ(in_order(tree), "b d ");
    CHECK(tree.remove("d") && tree.remove("b"));
    CHECK(tree.root() == nullptr);
    CHECK_EQ(tree.size(), 0);
}

static void it_behaves_like_a_set_on_random_work() {
    std::mt19937 random(71);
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
        if (i % 50 == 0) {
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
    RUN(the_key_sought_comes_to_the_top);
    RUN(two_turns_the_same_way_start_at_the_top);
    RUN(a_neighbour_comes_up_when_the_key_is_not_there);
    RUN(keys_can_be_removed_from_the_ends_and_the_middle);
    RUN(it_behaves_like_a_set_on_random_work);
}

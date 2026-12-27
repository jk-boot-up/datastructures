/** Every behaviour the treap must have, including its edge cases. */
#include <random>
#include <set>
#include <string>

#include "check.hpp"
#include "treap.hpp"

using Tree = Treap<int>;

static std::string shape(const Tree::Node *node) {
    if (node == nullptr) {
        return "-";
    }
    std::string key = std::to_string(node->key) + ":" + std::to_string(node->draw);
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

/** Checks that no node has a higher number below it, and returns the number of rows. */
static int check(const Tree::Node *node) {
    if (node == nullptr) {
        return 0;
    }
    CHECK(node->left == nullptr || node->left->draw <= node->draw);
    CHECK(node->right == nullptr || node->right->draw <= node->draw);
    int left = check(node->left), right = check(node->right);
    return 1 + (left > right ? left : right);
}

static void an_empty_treap_has_nothing() {
    Tree tree;
    CHECK(!tree.contains(1));
    CHECK(!tree.remove(1));
    CHECK_EQ(in_order(tree), "");
    CHECK(tree.root() == nullptr);
}

static void the_highest_draw_is_at_the_top() {
    Tree tree;
    CHECK(tree.insert(1, 5) && tree.insert(2, 9) && tree.insert(3, 7));
    CHECK_EQ(shape(tree.root()), "(1:5 2:9 3:7)");
}

static void the_shape_depends_on_the_draws_and_not_on_the_order() {
    const int draws[] = {31, 41, 59, 26, 53, 58, 97, 93};
    std::set<std::string> shapes;
    for (int step : {1, 3, 5, 7}) {             /* four different orders of the same eight keys */
        Tree tree;
        for (int i = 0; i < 8; i++) {
            tree.insert(i * step % 8, draws[i * step % 8]);
        }
        shapes.insert(shape(tree.root()));
    }
    CHECK_EQ(shapes.size(), 1u);
}

static void a_key_is_kept_once() {
    Tree tree;
    CHECK(tree.insert(2, 5));
    CHECK(!tree.insert(2, 9));
    CHECK(!tree.insert(2));
    CHECK_EQ(tree.size(), 1);
    CHECK_EQ(shape(tree.root()), "2:5");
}

static void removing_merges_the_two_sides() {
    Tree tree;
    tree.insert(1, 7);
    tree.insert(2, 3);
    tree.insert(3, 9);
    tree.insert(4, 1);
    tree.insert(5, 8);
    CHECK(tree.remove(3));
    CHECK_EQ(shape(tree.root()), "((- 1:7 (- 2:3 4:1)) 5:8 -)");
    CHECK(!tree.remove(3));
    CHECK_EQ(tree.size(), 4);
}

static void sorted_keys_make_a_low_tree() {
    Tree tree;
    for (int i = 0; i < 20000; i++) {
        tree.insert(i);
    }
    CHECK(check(tree.root()) < 50);
}

static void it_behaves_like_a_set_on_random_work() {
    std::mt19937 random(73);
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
        if (i % 50 == 0) {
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
    RUN(an_empty_treap_has_nothing);
    RUN(the_highest_draw_is_at_the_top);
    RUN(the_shape_depends_on_the_draws_and_not_on_the_order);
    RUN(a_key_is_kept_once);
    RUN(removing_merges_the_two_sides);
    RUN(sorted_keys_make_a_low_tree);
    RUN(it_behaves_like_a_set_on_random_work);
}

/** Every behaviour the interval tree must have, including its edge cases. */
#include <algorithm>
#include <random>
#include <stdexcept>
#include <string>

#include "check.hpp"
#include "interval_tree.hpp"

using Tree = IntervalTree<int>;

static const int HOURS = 12;

static void append(const int &start, const int &end, void *context) {
    std::string &text = *static_cast<std::string *>(context);
    text += std::to_string(start) + "-" + std::to_string(end) + " ";
}

static std::string clashes(const Tree &tree, int start, int end) {
    std::string text;
    tree.clashes(start, end, append, &text);
    return text;
}

/** Checks the latest ends and the order of the starts. Returns the number of nodes. */
static int check(const Tree::Node *node, int from, int to) {
    if (node == nullptr) {
        return 0;
    }
    CHECK(from <= node->start && node->start <= to);
    int latest = node->end;
    latest = node->left == nullptr ? latest : std::max(latest, node->left->latest);
    latest = node->right == nullptr ? latest : std::max(latest, node->right->latest);
    CHECK_EQ(node->latest, latest);
    return 1 + check(node->left, from, node->start) + check(node->right, node->start, to);
}

static void an_empty_calendar_is_free() {
    Tree tree;
    CHECK(tree.any_clash(1, 2) == nullptr);
    CHECK_EQ(clashes(tree, 1, 2), "");
    CHECK(!tree.remove(1, 2));
    CHECK_EQ(tree.size(), 0);
}

static void an_interval_must_start_before_it_ends() {
    Tree tree;
    CHECK_THROWS(tree.insert(2, 2), std::invalid_argument);
    CHECK_THROWS(tree.insert(3, 2), std::invalid_argument);
    CHECK_THROWS(tree.any_clash(2, 2), std::invalid_argument);
    CHECK_THROWS(clashes(tree, 3, 2), std::invalid_argument);
}

static void touching_is_not_clashing() {
    Tree tree;
    CHECK(tree.insert(5, 7));
    CHECK(tree.any_clash(3, 5) == nullptr);
    CHECK(tree.any_clash(7, 9) == nullptr);
    CHECK(tree.any_clash(6, 7) != nullptr);
    CHECK(tree.any_clash(1, 9) != nullptr);
}

static void the_same_start_may_have_several_ends() {
    Tree tree;
    CHECK(tree.insert(5, 7));
    CHECK(tree.insert(5, 6));
    CHECK(tree.insert(5, 9));
    CHECK(!tree.insert(5, 6));
    CHECK_EQ(clashes(tree, 5, 6), "5-6 5-7 5-9 ");
    CHECK_EQ(clashes(tree, 8, 10), "5-9 ");
    CHECK(tree.remove(5, 7));
    CHECK(!tree.remove(5, 7));
    CHECK_EQ(clashes(tree, 1, 10), "5-6 5-9 ");
}

static void it_agrees_with_a_plain_table_on_random_work() {
    std::mt19937 random(109);
    auto below = [&random](int n) { return static_cast<int>(random() % static_cast<unsigned>(n)); };
    static bool in[HOURS][HOURS + 1];
    Tree tree;
    int size = 0;
    for (int round = 0; round < 10000; round++) {
        int start = below(HOURS);
        int end = start + 1 + below(HOURS - start);
        bool was_in = in[start][end];
        if (below(3) == 0) {
            CHECK_EQ(tree.insert(start, end), !was_in);
            size += !was_in;
            in[start][end] = true;
        } else {
            CHECK_EQ(tree.remove(start, end), was_in);
            size -= was_in;
            in[start][end] = false;
        }
        CHECK_EQ(tree.size(), size);
        CHECK_EQ(check(tree.root(), 0, HOURS), size);
        int from = below(HOURS);
        int to = from + 1 + below(HOURS - from);
        std::string expected;
        for (int s = 0; s < to; s++) {
            for (int e = from + 1; e <= HOURS; e++) {
                if (in[s][e]) {
                    append(s, e, &expected);
                }
            }
        }
        CHECK_EQ(clashes(tree, from, to), expected);
        const Tree::Node *any = tree.any_clash(from, to);
        CHECK_EQ(any != nullptr, !expected.empty());
        CHECK(any == nullptr || (any->start < to && from < any->end));
    }
}

void run_tests() {
    RUN(an_empty_calendar_is_free);
    RUN(an_interval_must_start_before_it_ends);
    RUN(touching_is_not_clashing);
    RUN(the_same_start_may_have_several_ends);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}

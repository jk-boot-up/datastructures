/** Every behaviour the B+ tree must have, including its edge cases. */
#include <map>
#include <random>
#include <string>

#include "b_plus_tree.hpp"
#include "check.hpp"

using Tree = BPlusTree<int, std::string>;

static std::string shape(const Tree::Node *node) {
    std::string text;
    for (int i = 0; i <= node->count; i++) {
        text += node->leaf ? "" : shape(node->below[i]);
        text += i < node->count ? " " + std::to_string(node->keys[i]) + " " : "";
    }
    return "(" + text + ")";
}

static void append(const int &key, const std::string &value, void *text) {
    *static_cast<std::string *>(text) += std::to_string(key) + value + " ";
}

static std::string entries(const Tree &tree, int from, int to) {
    std::string text;
    tree.range(from, to, append, &text);
    return text;
}

/** Checks how full each page is and that the lowest pages are all in one row, and returns the number of rows. */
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
    CHECK(tree.get(1) == nullptr);
    CHECK(!tree.remove(1));
    CHECK_EQ(entries(tree, 0, 100), "");
    CHECK_EQ(tree.height(), 1);
}

static void a_page_holds_an_odd_number_of_keys() {
    CHECK_THROWS(Tree(1), std::invalid_argument);
    CHECK_THROWS(Tree(4), std::invalid_argument);
}

static void a_split_copies_a_key_up_and_keeps_the_entry_below() {
    Tree tree(3);
    for (int i = 1; i <= 4; i++) {
        CHECK(tree.put(i, "a"));
    }
    CHECK_EQ(shape(tree.root()), "(( 1 ) 2 ( 2  3  4 ))");
    CHECK(tree.get(2) != nullptr);
}

static void putting_a_key_again_replaces_its_value() {
    Tree tree(3);
    CHECK(tree.put(2, "old"));
    CHECK(!tree.put(2, "new"));
    CHECK_EQ(*tree.get(2), "new");
    CHECK_EQ(tree.size(), 1);
}

static void a_range_includes_both_ends_and_need_not_start_at_a_key() {
    Tree tree(3);
    for (int i = 10; i <= 50; i += 10) {
        tree.put(i, "v");
    }
    CHECK_EQ(entries(tree, 20, 40), "20v 30v 40v ");
    CHECK_EQ(entries(tree, 11, 39), "20v 30v ");
    CHECK_EQ(entries(tree, 51, 99), "");
    CHECK_EQ(entries(tree, 21, 29), "");
    CHECK_EQ(entries(tree, 40, 20), "");
}

static void it_behaves_like_a_map_for_pages_of_every_size() {
    for (int most = 3; most <= 11; most += 2) {
        std::mt19937 random(static_cast<unsigned>(most));
        std::map<int, std::string> expected;
        Tree tree(most);
        for (int i = 0; i < 4000; i++) {
            int key = static_cast<int>(random() % 300);
            if (random() % 100 < (i / 1000 % 2 == 0 ? 70u : 30u)) {
                std::string value = "v" + std::to_string(i);
                CHECK_EQ(tree.put(key, value), expected.count(key) == 0);
                expected[key] = value;
            } else {
                CHECK_EQ(tree.remove(key), expected.erase(key) == 1);
            }
            int probe = static_cast<int>(random() % 300);
            const std::string *found = tree.get(probe);
            CHECK_EQ(found == nullptr ? "" : *found, expected.count(probe) == 0 ? "" : expected[probe]);
            CHECK_EQ(tree.size(), static_cast<int>(expected.size()));
            if (i % 20 == 0) {
                CHECK_EQ(check(tree.root(), most / 2, true), tree.height());
                int to = probe + static_cast<int>(random() % 100);
                std::string text;
                for (auto it = expected.lower_bound(probe); it != expected.end() && it->first <= to; ++it) {
                    append(it->first, it->second, &text);
                }
                CHECK_EQ(entries(tree, probe, to), text);
            }
        }
    }
}

void run_tests() {
    RUN(an_empty_tree_has_nothing);
    RUN(a_page_holds_an_odd_number_of_keys);
    RUN(a_split_copies_a_key_up_and_keeps_the_entry_below);
    RUN(putting_a_key_again_replaces_its_value);
    RUN(a_range_includes_both_ends_and_need_not_start_at_a_key);
    RUN(it_behaves_like_a_map_for_pages_of_every_size);
}

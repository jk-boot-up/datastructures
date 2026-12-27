/** Every behaviour the binary tree must have, including its edge cases. */
#include "binary_tree.hpp"
#include "check.hpp"

using Tree = BinaryTree<std::string>;

static void append(const std::string &data, void *text) {
    *static_cast<std::string *>(text) += data;
}

static std::string walk(const Tree &tree, void (Tree::*order)(Tree::Visit, void *) const) {
    std::string text;
    (tree.*order)(append, &text);
    return text;
}

/** Builds the tree a full array describes: the nodes below place i are at 2i + 1 and 2i + 2. A dot is a gap. */
static void build(Tree &tree, const std::string &places) {
    Tree::Node *nodes[16] = {};
    for (size_t i = 0; i < places.size(); i++) {
        std::string data = places.substr(i, 1);
        if (data != ".") {
            nodes[i] = i == 0 ? tree.set_root(data)
                     : i % 2 == 1 ? tree.set_left(nodes[(i - 1) / 2], data) : tree.set_right(nodes[(i - 1) / 2], data);
        }
    }
}

static void an_empty_tree_has_nothing_to_walk() {
    Tree tree;
    CHECK_EQ(walk(tree, &Tree::pre_order) + walk(tree, &Tree::in_order) + walk(tree, &Tree::post_order)
             + walk(tree, &Tree::level_order), "");
    CHECK_EQ(tree.size(), 0);
    CHECK_EQ(tree.height(), 0);
    CHECK(tree.find("a") == nullptr);
}

static void the_four_walks_of_a_full_tree() {
    Tree tree;
    build(tree, "abcdefg");
    CHECK_EQ(walk(tree, &Tree::pre_order), "abdecfg");
    CHECK_EQ(walk(tree, &Tree::in_order), "dbeafcg");
    CHECK_EQ(walk(tree, &Tree::post_order), "debfgca");
    CHECK_EQ(walk(tree, &Tree::level_order), "abcdefg");
}

static void the_walks_of_a_tree_with_gaps() {
    Tree tree;
    build(tree, "abc.de...fg");
    CHECK_EQ(walk(tree, &Tree::pre_order), "abdfgce");
    CHECK_EQ(walk(tree, &Tree::in_order), "bfdgaec");
    CHECK_EQ(walk(tree, &Tree::post_order), "fgdbeca");
    CHECK_EQ(walk(tree, &Tree::level_order), "abcdefg");
    CHECK_EQ(tree.size(), 7);
    CHECK_EQ(tree.height(), 4);
}

static void hanging_a_node_replaces_what_was_there() {
    Tree tree;
    build(tree, "abcdefg");
    tree.set_left(tree.root(), "z");
    CHECK_EQ(walk(tree, &Tree::level_order), "azcfg");
    tree.set_root("y");
    CHECK_EQ(tree.size(), 1);
}

static void an_element_is_found_wherever_it_is() {
    Tree tree;
    build(tree, "abcdefg");
    for (const char *s : {"a", "d", "e", "g"}) {
        CHECK_EQ(tree.find(s)->data, s);
    }
    CHECK(tree.find("z") == nullptr);
    CHECK(tree.find("c") == tree.root()->right);
}

void run_tests() {
    RUN(an_empty_tree_has_nothing_to_walk);
    RUN(the_four_walks_of_a_full_tree);
    RUN(the_walks_of_a_tree_with_gaps);
    RUN(hanging_a_node_replaces_what_was_there);
    RUN(an_element_is_found_wherever_it_is);
}

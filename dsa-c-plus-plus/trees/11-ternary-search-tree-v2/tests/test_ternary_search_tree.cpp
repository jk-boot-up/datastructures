/** Every behaviour the ternary search tree must have, including its edge cases. */
#include <initializer_list>
#include <random>
#include <set>
#include <stdexcept>
#include <string>

#include "check.hpp"
#include "ternary_search_tree.hpp"

using Node = TernarySearchTree::Node;

static void fill(TernarySearchTree &tree, std::initializer_list<const char *> words) {
    for (const char *word : words) {
        CHECK(tree.insert(word));
    }
}

static int nodes(const Node *node) {
    return node == nullptr ? 0 : 1 + nodes(node->left) + nodes(node->middle) + nodes(node->right);
}

static void an_empty_tree_has_nothing() {
    TernarySearchTree tree;
    CHECK(!tree.contains("a"));
    CHECK(!tree.contains(""));
    CHECK(!tree.remove("a"));
    CHECK_EQ(tree.starting_with(""), "");
    CHECK_EQ(tree.matching("?"), "");
    CHECK_THROWS(tree.insert(""), std::invalid_argument);
    CHECK_THROWS(tree.insert("a?"), std::invalid_argument);
}

static void a_smaller_letter_goes_left_and_a_larger_right() {
    TernarySearchTree tree;
    fill(tree, {"b", "a", "c"});
    CHECK_EQ(tree.root()->letter, 'b');
    CHECK_EQ(tree.root()->left->letter, 'a');
    CHECK_EQ(tree.root()->right->letter, 'c');
    CHECK(tree.root()->middle == nullptr);
}

static void the_beginning_of_a_word_is_not_a_word() {
    TernarySearchTree tree;
    fill(tree, {"card"});
    CHECK(!tree.contains("car"));
    CHECK(tree.insert("car"));
    CHECK(!tree.insert("car"));
    CHECK_EQ(tree.size(), 2);
    CHECK_EQ(nodes(tree.root()), 4);
    CHECK_EQ(tree.starting_with("car"), "car, card");
    CHECK_EQ(tree.starting_with("cards"), "");
}

static void a_pattern_matches_words_of_its_own_length() {
    TernarySearchTree tree;
    fill(tree, {"cat", "cot", "cart", "dot", "do", "ca", "don't"});
    CHECK_EQ(tree.matching("c?t"), "cat, cot");
    CHECK_EQ(tree.matching("?ot"), "cot, dot");
    CHECK_EQ(tree.matching("??"), "ca, do");
    CHECK_EQ(tree.matching("cart"), "cart");
    CHECK_EQ(tree.matching("don?t"), "don't");
    CHECK_EQ(tree.matching("?"), "");
    CHECK_EQ(tree.matching(""), "");
}

static std::string random_word(std::mt19937 &random, const std::string &letters, unsigned shortest) {
    std::string word;
    for (unsigned i = shortest + random() % 4; i > 0; i--) {
        word.push_back(letters[random() % letters.size()]);
    }
    return word;
}

static bool fits(const std::string &word, const std::string &pattern) {
    bool same = word.size() == pattern.size();
    for (size_t i = 0; same && i < word.size(); i++) {
        same = pattern[i] == '?' || pattern[i] == word[i];
    }
    return same;
}

static void it_behaves_like_a_set_on_random_work() {
    std::mt19937 random(101);
    std::set<std::string> expected;
    TernarySearchTree tree;
    for (int i = 0; i < 10000; i++) {
        std::string word = random_word(random, "abcd", 1);
        if (random() % 2 == 0) {
            CHECK_EQ(tree.insert(word), expected.insert(word).second);
        } else {
            CHECK_EQ(tree.remove(word), expected.erase(word) == 1);
        }
        CHECK_EQ(tree.size(), static_cast<int>(expected.size()));
        if (i % 20 == 0) {
            std::string start = random_word(random, "abcd", 0), pattern = random_word(random, "abcd??", 1);
            std::string starting, matching;
            std::set<std::string> beginnings;
            for (const std::string &w : expected) {
                if (w.compare(0, start.size(), start) == 0) {
                    starting += (starting.empty() ? "" : ", ") + w;
                }
                if (fits(w, pattern)) {
                    matching += (matching.empty() ? "" : ", ") + w;
                }
                for (size_t j = 1; j <= w.size(); j++) {
                    beginnings.insert(w.substr(0, j));
                }
            }
            CHECK_EQ(tree.contains(start), expected.count(start) == 1);
            CHECK_EQ(tree.starting_with(start), starting);
            CHECK_EQ(tree.matching(pattern), matching);
            CHECK_EQ(nodes(tree.root()), static_cast<int>(beginnings.size()));
        }
    }
}

void run_tests() {
    RUN(an_empty_tree_has_nothing);
    RUN(a_smaller_letter_goes_left_and_a_larger_right);
    RUN(the_beginning_of_a_word_is_not_a_word);
    RUN(a_pattern_matches_words_of_its_own_length);
    RUN(it_behaves_like_a_set_on_random_work);
}

/** Every behaviour the radix tree must have, including its edge cases. */
#include <initializer_list>
#include <random>
#include <set>
#include <stdexcept>
#include <string>

#include "check.hpp"
#include "radix_tree.hpp"

using Node = RadixTree::Node;

static void fill(RadixTree &tree, std::initializer_list<const char *> words) {
    for (const char *word : words) {
        CHECK(tree.insert(word));
    }
}

static std::string shape(const Node *node) {
    std::string out = node->piece + (node->word ? "*" : "");
    for (const Node *below = node->below; below != nullptr; below = below->next) {
        out += (below == node->below ? "(" : " ") + shape(below);
    }
    return out + (node->below != nullptr ? ")" : "");
}

/** Checks that nodes side by side are in order, and that none could be joined with the one below. */
static void check(const Node *node, bool top) {
    CHECK(top || node->word || (node->below != nullptr && node->below->next != nullptr));
    for (const Node *below = node->below; below != nullptr; below = below->next) {
        CHECK(!below->piece.empty());
        CHECK(below->next == nullptr || below->piece[0] < below->next->piece[0]);
        check(below, false);
    }
}

static void an_empty_tree_has_nothing() {
    RadixTree tree;
    CHECK(!tree.contains("a"));
    CHECK(!tree.contains(""));
    CHECK(!tree.remove("a"));
    CHECK(!tree.remove(""));
    CHECK_EQ(tree.suggest("", 10), "");
    CHECK_THROWS(tree.insert(""), std::invalid_argument);
}

static void a_piece_is_cut_where_a_word_leaves_it() {
    RadixTree tree;
    fill(tree, {"card"});
    CHECK_EQ(shape(tree.root()), "(card*)");
    fill(tree, {"care"});
    CHECK_EQ(shape(tree.root()), "(car(d* e*))");
    CHECK(!tree.contains("car"));
    fill(tree, {"car"});
    CHECK_EQ(shape(tree.root()), "(car*(d* e*))");
    CHECK(!tree.insert("car"));
    fill(tree, {"cards"});
    CHECK_EQ(shape(tree.root()), "(car*(d*(s*) e*))");
    CHECK_EQ(tree.size(), 4);
}

static void pieces_are_joined_again() {
    RadixTree tree;
    fill(tree, {"car", "card", "care"});
    CHECK(tree.remove("car"));
    CHECK_EQ(shape(tree.root()), "(car(d* e*))");
    CHECK(tree.remove("card"));
    CHECK_EQ(shape(tree.root()), "(care*)");
    CHECK(tree.remove("care"));
    CHECK_EQ(shape(tree.root()), "");
}

static void suggestions_may_start_in_the_middle_of_a_piece() {
    RadixTree tree;
    fill(tree, {"tea", "ten", "to", "a", "tent", "inn"});
    CHECK_EQ(tree.suggest("", 100), "a, inn, tea, ten, tent, to");
    CHECK_EQ(tree.suggest("i", 5), "inn");
    CHECK_EQ(tree.suggest("te", 2), "tea, ten");
    CHECK_EQ(tree.suggest("tent", 5), "tent");
    CHECK_EQ(tree.suggest("tents", 5), "");
    CHECK_EQ(tree.suggest("ip", 5), "");
    CHECK_EQ(tree.suggest("te", 0), "");
}

static std::string random_word(std::mt19937 &random, unsigned shortest) {
    std::string word;
    for (unsigned i = shortest + random() % 5; i > 0; i--) {
        word.push_back(static_cast<char>('a' + random() % 3));
    }
    return word;
}

static void it_behaves_like_a_set_on_random_work() {
    std::mt19937 random(97);
    std::set<std::string> expected;
    RadixTree tree;
    for (int i = 0; i < 10000; i++) {
        std::string word = random_word(random, 1);
        if (random() % 2 == 0) {
            CHECK_EQ(tree.insert(word), expected.insert(word).second);
        } else {
            CHECK_EQ(tree.remove(word), expected.erase(word) == 1);
        }
        CHECK_EQ(tree.size(), static_cast<int>(expected.size()));
        if (i % 20 == 0) {
            std::string start = random_word(random, 0), words;
            CHECK_EQ(tree.contains(start), expected.count(start) == 1);
            int most = 5;
            for (const std::string &w : expected) {
                if (w.compare(0, start.size(), start) == 0 && most-- > 0) {
                    words += (words.empty() ? "" : ", ") + w;
                }
            }
            CHECK_EQ(tree.suggest(start, 5), words);
            check(tree.root(), true);
        }
    }
}

void run_tests() {
    RUN(an_empty_tree_has_nothing);
    RUN(a_piece_is_cut_where_a_word_leaves_it);
    RUN(pieces_are_joined_again);
    RUN(suggestions_may_start_in_the_middle_of_a_piece);
    RUN(it_behaves_like_a_set_on_random_work);
}

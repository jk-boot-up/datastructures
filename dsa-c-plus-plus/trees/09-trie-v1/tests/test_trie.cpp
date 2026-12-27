/** Every behaviour the trie must have, including its edge cases. */
#include <initializer_list>
#include <random>
#include <set>
#include <stdexcept>
#include <string>

#include "check.hpp"
#include "trie.hpp"

static void fill(Trie &trie, std::initializer_list<const char *> words) {
    for (const char *word : words) {
        CHECK(trie.insert(word));
    }
}

static int nodes(const Trie::Node *node) {
    int n = 1;
    for (const Trie::Node *below : node->below) {
        n += below == nullptr ? 0 : nodes(below);
    }
    return n;
}

static void an_empty_trie_has_nothing() {
    Trie trie;
    CHECK(!trie.contains("a"));
    CHECK(!trie.contains(""));
    CHECK(!trie.remove("a"));
    CHECK_EQ(trie.suggest("", 10), "");
}

static void the_beginning_of_a_word_is_not_a_word() {
    Trie trie;
    fill(trie, {"card"});
    CHECK(!trie.contains("car"));
    CHECK(!trie.contains("cards"));
    CHECK(trie.insert("car"));
    CHECK(trie.contains("car"));
    CHECK(!trie.insert("car"));
    CHECK_EQ(trie.size(), 2);
    CHECK_EQ(nodes(trie.root()), 5);
}

static void only_the_letters_a_to_z_are_allowed() {
    Trie trie;
    CHECK_THROWS(trie.insert(""), std::invalid_argument);
    CHECK_THROWS(trie.insert("Hello"), std::invalid_argument);
    CHECK_THROWS(trie.insert("no way"), std::invalid_argument);
    CHECK(!trie.contains("Hello"));
    CHECK_EQ(trie.suggest("H", 5), "");
    CHECK_EQ(nodes(trie.root()), 1);
}

static void suggestions_are_in_order_and_limited() {
    Trie trie;
    fill(trie, {"tea", "ten", "to", "a", "tent", "inn"});
    CHECK_EQ(trie.suggest("", 100), "a, inn, tea, ten, tent, to");
    CHECK_EQ(trie.suggest("te", 100), "tea, ten, tent");
    CHECK_EQ(trie.suggest("te", 2), "tea, ten");
    CHECK_EQ(trie.suggest("tent", 5), "tent");
    CHECK_EQ(trie.suggest("tents", 5), "");
    CHECK_EQ(trie.suggest("te", 0), "");
}

static void removing_a_word_keeps_what_others_need() {
    Trie trie;
    fill(trie, {"car", "card", "care", "dog"});
    CHECK(trie.remove("car"));
    CHECK(!trie.contains("car"));
    CHECK_EQ(trie.suggest("", 10), "card, care, dog");
    CHECK(trie.remove("card") && trie.remove("care"));
    CHECK_EQ(nodes(trie.root()), 4);
    CHECK(trie.remove("dog"));
    CHECK_EQ(nodes(trie.root()), 1);
    CHECK_EQ(trie.size(), 0);
}

static std::string random_word(std::mt19937 &random, unsigned shortest) {
    std::string word;
    for (unsigned i = shortest + random() % 4; i > 0; i--) {
        word.push_back(static_cast<char>('a' + random() % 4));
    }
    return word;
}

static void it_behaves_like_a_set_on_random_work() {
    std::mt19937 random(89);
    std::set<std::string> expected;
    Trie trie;
    for (int i = 0; i < 10000; i++) {
        std::string word = random_word(random, 1);
        if (random() % 2 == 0) {
            CHECK_EQ(trie.insert(word), expected.insert(word).second);
        } else {
            CHECK_EQ(trie.remove(word), expected.erase(word) == 1);
        }
        CHECK_EQ(trie.size(), static_cast<int>(expected.size()));
        if (i % 50 == 0) {
            std::string start = random_word(random, 0), words;
            CHECK_EQ(trie.contains(start), expected.count(start) == 1);
            int most = 5;
            std::set<std::string> beginnings;
            for (const std::string &w : expected) {
                if (w.compare(0, start.size(), start) == 0 && most-- > 0) {
                    words += (words.empty() ? "" : ", ") + w;
                }
                for (size_t j = 1; j <= w.size(); j++) {
                    beginnings.insert(w.substr(0, j));
                }
            }
            CHECK_EQ(trie.suggest(start, 5), words);
            CHECK_EQ(nodes(trie.root()), 1 + static_cast<int>(beginnings.size()));
        }
    }
}

void run_tests() {
    RUN(an_empty_trie_has_nothing);
    RUN(the_beginning_of_a_word_is_not_a_word);
    RUN(only_the_letters_a_to_z_are_allowed);
    RUN(suggestions_are_in_order_and_limited);
    RUN(removing_a_word_keeps_what_others_need);
    RUN(it_behaves_like_a_set_on_random_work);
}

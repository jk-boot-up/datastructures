/** Every behaviour the index must have, including its edge cases. */
#include <algorithm>
#include <iterator>
#include <map>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "check.hpp"
#include "inverted_index.hpp"

using Pages = std::vector<int>;

static Pages pages(const InvertedIndex &index, const std::string &word) {
    const InvertedIndex::Entry *e = index.find(word);
    return e == nullptr ? Pages() : Pages(e->pages, e->pages + e->count);
}

static Pages both(const InvertedIndex &index, const std::string &word, const std::string &other) {
    Pages found(static_cast<size_t>(index.pages()));
    found.resize(static_cast<size_t>(index.pages_with_both(word, other, found.data())));
    return found;
}

static void an_empty_index_knows_nothing() {
    InvertedIndex index;
    CHECK(index.find("a") == nullptr);
    CHECK(both(index, "a", "b").empty());
    CHECK_EQ(index.add_page(""), 1);
    CHECK_EQ(index.add_page(" ... "), 2);
    CHECK_EQ(index.words(), 0);
}

static void words_are_split_at_everything_else() {
    InvertedIndex index;
    index.add_page("Red, GREEN;blue--red!Green");
    CHECK_EQ(index.words(), 3);
    CHECK(pages(index, "red") == Pages({1}));
    CHECK(pages(index, "green") == Pages({1}));
    CHECK(index.find("Red") == nullptr);
}

static void the_lists_are_sorted_and_have_each_page_once() {
    InvertedIndex index;
    for (const char *page : {"sun sea", "sea sea", "sand", "sea sun sea"}) {
        index.add_page(page);
    }
    CHECK(pages(index, "sea") == Pages({1, 2, 4}));
    CHECK(both(index, "sun", "sea") == Pages({1, 4}));
    CHECK(both(index, "sea", "sea") == Pages({1, 2, 4}));
    CHECK(both(index, "sand", "sea").empty());
    const InvertedIndex::Entry *all[3];
    index.sorted(all);
    CHECK_EQ(all[0]->word, "sand");
    CHECK_EQ(all[2]->word, "sun");
}

static void it_agrees_with_a_map_on_random_books() {
    std::mt19937 random(86);
    InvertedIndex index;
    std::map<std::string, std::set<int>> expected;
    for (int page = 1; page <= 500; page++) {
        std::string text;
        for (auto k = random() % 20; k > 0; k--) {
            std::string word;
            for (auto n = random() % 600; n > 0; n /= 10) {
                word += static_cast<char>('a' + n % 10);
            }
            if (!word.empty()) {
                text += word + (k % 3 == 0 ? ", " : " ");
                expected[word].insert(page);
            }
        }
        CHECK_EQ(index.add_page(text), page);
    }
    CHECK_EQ(index.words(), static_cast<int>(expected.size()));
    std::vector<const InvertedIndex::Entry *> all(expected.size());
    index.sorted(all.data());
    size_t i = 0;
    for (const auto &[word, on] : expected) {
        CHECK_EQ(all[i++]->word, word);
        CHECK(pages(index, word) == Pages(on.begin(), on.end()));
        const auto &[other, other_on] = *std::next(expected.begin(), static_cast<long>(random() % expected.size()));
        Pages common;
        std::set_intersection(on.begin(), on.end(), other_on.begin(), other_on.end(), std::back_inserter(common));
        CHECK(both(index, word, other) == common);
    }
}

void run_tests() {
    RUN(an_empty_index_knows_nothing);
    RUN(words_are_split_at_everything_else);
    RUN(the_lists_are_sorted_and_have_each_page_once);
    RUN(it_agrees_with_a_map_on_random_books);
}

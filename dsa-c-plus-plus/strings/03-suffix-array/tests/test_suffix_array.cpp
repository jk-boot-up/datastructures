/** Every behaviour the sorted endings must have, including their edge cases. */
#include <algorithm>
#include <random>
#include <string>
#include <vector>

#include "check.hpp"
#include "suffix_array.hpp"

static std::vector<int> found(const SuffixArray &endings, const std::string &phrase) {
    std::vector<int> places;
    for (int i = 0; i < endings.count(phrase); i++) {
        places.push_back(endings.start(endings.first(phrase) + i));
    }
    std::sort(places.begin(), places.end());
    return places;
}

static void the_endings_of_banana_are_sorted() {
    SuffixArray endings("banana");
    const char *const expected[] = {"a", "ana", "anana", "banana", "na", "nana"};
    for (int i = 0; i < 6; i++) {
        CHECK_EQ(endings.ending(i), expected[i]);
    }
    CHECK(found(endings, "an") == std::vector<int>({1, 3}));
    CHECK_EQ(endings.longest_repeated(), "ana");
}

static void an_empty_text_has_no_endings() {
    SuffixArray endings("");
    CHECK_EQ(endings.size(), 0);
    CHECK_EQ(endings.count("a"), 0);
    CHECK_EQ(endings.longest_repeated(), "");
}

static void phrases_that_are_not_there_are_not_found() {
    SuffixArray endings("abc");
    CHECK_EQ(endings.count("abcd"), 0);
    CHECK_EQ(endings.count("ac"), 0);
    CHECK_EQ(endings.count("z"), 0);
    CHECK_EQ(endings.count("abc"), 1);
    CHECK_EQ(endings.count(""), 3);
    CHECK_EQ(endings.longest_repeated(), "");
}

static void a_text_of_one_letter_again_and_again() {
    SuffixArray endings(std::string(300, 'a'));
    CHECK_EQ(endings.start(0), 299);
    CHECK_EQ(endings.count("aaa"), 298);
    CHECK_EQ(endings.longest_repeated().size(), size_t{299});
}

static void it_finds_what_reading_the_text_finds() {
    std::mt19937 random(85);
    for (int round = 0; round < 300; round++) {
        std::string text;
        for (size_t i = 1 + random() % 80; i > 0; i--) {
            text += static_cast<char>('a' + random() % 3);
        }
        SuffixArray endings(text);
        for (int rank = 1; rank < endings.size(); rank++) {
            CHECK(endings.ending(rank - 1) < endings.ending(rank));
        }
        std::string phrase = text.substr(random() % text.size(), 1 + random() % 5) + (random() % 4 == 0 ? "b" : "");
        std::vector<int> expected;
        for (size_t i = text.find(phrase); i != std::string::npos; i = text.find(phrase, i + 1)) {
            expected.push_back(static_cast<int>(i));
        }
        CHECK(found(endings, phrase) == expected);
    }
}

void run_tests() {
    RUN(the_endings_of_banana_are_sorted);
    RUN(an_empty_text_has_no_endings);
    RUN(phrases_that_are_not_there_are_not_found);
    RUN(a_text_of_one_letter_again_and_again);
    RUN(it_finds_what_reading_the_text_finds);
}

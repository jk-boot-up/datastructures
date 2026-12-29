/** Every behaviour the sorted endings must have, including their edge cases. */
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "suffix_array.h"

static void the_endings_of_banana_are_sorted(void) {
    static const char *const EXPECTED[] = {"a", "ana", "anana", "banana", "na", "nana"};
    SuffixArray endings;
    int place;
    CHECK_INT(create(&endings, "banana"), STATUS_OK);
    for (int i = 0; i < 6; i++) {
        CHECK_STR(endings.text + endings.starts[i], EXPECTED[i]);
    }
    CHECK_INT(count_phrase(&endings, "an"), 2);
    CHECK_INT(endings.starts[first_with(&endings, "an")], 3);
    CHECK_INT(longest_repeated(&endings, &place), 3);
    CHECK(place == 1 || place == 3);
    destroy(&endings);
}

static void an_empty_text_has_no_endings(void) {
    SuffixArray endings;
    int place;
    CHECK_INT(create(&endings, ""), STATUS_OK);
    CHECK_INT(endings.size, 0);
    CHECK_INT(count_phrase(&endings, "a"), 0);
    CHECK_INT(longest_repeated(&endings, &place), 0);
    destroy(&endings);
}

static void phrases_that_are_not_there_are_not_found(void) {
    SuffixArray endings;
    CHECK_INT(create(&endings, "abc"), STATUS_OK);
    CHECK_INT(count_phrase(&endings, "abcd"), 0);
    CHECK_INT(count_phrase(&endings, "ac"), 0);
    CHECK_INT(count_phrase(&endings, "z"), 0);
    CHECK_INT(count_phrase(&endings, "abc"), 1);
    CHECK_INT(count_phrase(&endings, ""), 3);
    destroy(&endings);
}

static void a_text_of_one_letter_again_and_again(void) {
    char text[301];
    int place;
    SuffixArray endings;
    memset(text, 'a', 300);
    text[300] = '\0';
    CHECK_INT(create(&endings, text), STATUS_OK);
    CHECK_INT(endings.starts[0], 299);
    CHECK_INT(count_phrase(&endings, "aaa"), 298);
    CHECK_INT(longest_repeated(&endings, &place), 299);
    destroy(&endings);
}

static void it_finds_what_reading_the_text_finds(void) {
    srand(85);
    for (int round = 0; round < 300; round++) {
        char text[81], phrase[7];
        int n = 1 + rand() % 80, m = 1 + rand() % 5, seen[80] = {0};
        for (int i = 0; i < n; i++) {
            text[i] = (char) ('a' + rand() % 3);
        }
        text[n] = '\0';
        int at = rand() % n;
        m = at + m > n ? n - at : m;
        memcpy(phrase, text + at, (size_t) m);
        if (rand() % 4 == 0) {
            phrase[m++] = 'b';
        }
        phrase[m] = '\0';
        SuffixArray endings;
        CHECK_INT(create(&endings, text), STATUS_OK);
        for (int rank = 1; rank < n; rank++) {
            CHECK(strcmp(text + endings.starts[rank - 1], text + endings.starts[rank]) < 0);
        }
        int first = first_with(&endings, phrase), count = count_phrase(&endings, phrase);
        for (int i = 0; i < count; i++) {
            seen[endings.starts[first + i]]++;
        }
        for (int i = 0; i < n; i++) {
            CHECK_INT(seen[i], strncmp(text + i, phrase, (size_t) m) == 0);
        }
        destroy(&endings);
    }
}

void run_tests(void) {
    RUN(the_endings_of_banana_are_sorted);
    RUN(an_empty_text_has_no_endings);
    RUN(phrases_that_are_not_there_are_not_found);
    RUN(a_text_of_one_letter_again_and_again);
    RUN(it_finds_what_reading_the_text_finds);
}

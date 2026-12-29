/** Every behaviour the index must have, including its edge cases. */
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "inverted_index.h"

static void check_pages(const int *actual, int n, const int *expected, int m) {
    CHECK_INT(n, m);
    for (int i = 0; i < n && i < m; i++) {
        CHECK_INT(actual[i], expected[i]);
    }
}

static void check_word(const InvertedIndex *index, const char *word, const int *expected, int n) {
    const struct entry *e = find_word(index, word);
    CHECK(e != NULL);
    if (e != NULL) {
        check_pages(e->pages, e->count, expected, n);
    }
}

static void an_empty_index_knows_nothing(void) {
    InvertedIndex index;
    int found[1];
    CHECK_INT(create(&index), STATUS_OK);
    CHECK(find_word(&index, "a") == NULL);
    CHECK_INT(pages_with_both(&index, "a", "b", found), 0);
    CHECK_INT(add_page(&index, ""), STATUS_OK);
    CHECK_INT(add_page(&index, " ... "), STATUS_OK);
    CHECK_INT(index.pages, 2);
    CHECK_INT(index.words, 0);
    destroy(&index);
}

static void words_are_split_at_everything_else(void) {
    InvertedIndex index;
    CHECK_INT(create(&index), STATUS_OK);
    CHECK_INT(add_page(&index, "Red, GREEN;blue--red!Green"), STATUS_OK);
    CHECK_INT(index.words, 3);
    check_word(&index, "red", (int[]) {1}, 1);
    check_word(&index, "green", (int[]) {1}, 1);
    CHECK(find_word(&index, "Red") == NULL);
    destroy(&index);
}

static void the_lists_are_sorted_and_have_each_page_once(void) {
    static const char *const PAGES[] = {"sun sea", "sea sea", "sand", "sea sun sea"};
    InvertedIndex index;
    int found[4], n;
    CHECK_INT(create(&index), STATUS_OK);
    for (int i = 0; i < 4; i++) {
        CHECK_INT(add_page(&index, PAGES[i]), STATUS_OK);
    }
    check_word(&index, "sea", (int[]) {1, 2, 4}, 3);
    n = pages_with_both(&index, "sun", "sea", found);
    check_pages(found, n, (int[]) {1, 4}, 2);
    n = pages_with_both(&index, "sea", "sea", found);
    check_pages(found, n, (int[]) {1, 2, 4}, 3);
    CHECK_INT(pages_with_both(&index, "sand", "sea", found), 0);
    const struct entry *all[3];
    sort_words(&index, all);
    CHECK_STR(all[0]->word, "sand");
    CHECK_STR(all[2]->word, "sun");
    destroy(&index);
}

static void it_agrees_with_a_table_on_random_books(void) {
    static unsigned char on[676][501];
    InvertedIndex index;
    CHECK_INT(create(&index), STATUS_OK);
    srand(86);
    for (int page = 1; page <= 500; page++) {
        char text[61], *end = text;
        for (int k = rand() % 20; k > 0; k--) {
            int word = rand() % 676;
            *end++ = (char) ('a' + word / 26);
            *end++ = (char) ('a' + word % 26);
            *end++ = k % 3 == 0 ? ',' : ' ';
            on[word][page] = 1;
        }
        *end = '\0';
        CHECK_INT(add_page(&index, text), STATUS_OK);
    }
    const struct entry *all[676];
    sort_words(&index, all);
    int rank = 0;
    for (int word = 0; word < 676; word++) {
        int expected[500], both[500], found[500], n = 0, common = 0, other = rand() % 676;
        char letters[3] = {(char) ('a' + word / 26), (char) ('a' + word % 26), '\0'};
        char other_letters[3] = {(char) ('a' + other / 26), (char) ('a' + other % 26), '\0'};
        for (int page = 1; page <= 500; page++) {
            if (on[word][page]) {
                expected[n++] = page;
                if (on[other][page]) {
                    both[common++] = page;
                }
            }
        }
        if (n == 0) {
            CHECK(find_word(&index, letters) == NULL);
            continue;
        }
        check_word(&index, letters, expected, n);
        CHECK_STR(all[rank]->word, letters);
        rank++;
        n = pages_with_both(&index, letters, other_letters, found);
        check_pages(found, n, both, common);
    }
    CHECK_INT(index.words, rank);
    destroy(&index);
}

void run_tests(void) {
    RUN(an_empty_index_knows_nothing);
    RUN(words_are_split_at_everything_else);
    RUN(the_lists_are_sorted_and_have_each_page_once);
    RUN(it_agrees_with_a_table_on_random_books);
}

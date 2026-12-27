/** Every behaviour the trie must have, including its edge cases. */
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "trie.h"

static char text[8000];

static void append(const char *word, void *context) {
    (void) context;
    strcat(text, word);
    strcat(text, " ");
}

static const char *suggestions(const Trie *trie, const char *start, int most) {
    text[0] = '\0';
    CHECK_INT(suggest(trie, start, most, append, NULL), STATUS_OK);
    return text;
}

static int nodes(const struct node *node) {
    int n = 1;
    for (int i = 0; i < LETTERS; i++) {
        n += node->below[i] == NULL ? 0 : nodes(node->below[i]);
    }
    return n;
}

static void an_empty_trie_has_nothing(void) {
    Trie trie;
    create(&trie);
    CHECK(!contains(&trie, "a"));
    CHECK(!contains(&trie, ""));
    CHECK_INT(delete_word(&trie, "a"), STATUS_NOT_FOUND);
    CHECK_STR(suggestions(&trie, "", 10), "");
    destroy(&trie);
}

static void the_beginning_of_a_word_is_not_a_word(void) {
    Trie trie;
    create(&trie);
    CHECK_INT(insert(&trie, "card"), STATUS_OK);
    CHECK(!contains(&trie, "car"));
    CHECK(!contains(&trie, "cards"));
    CHECK_INT(insert(&trie, "car"), STATUS_OK);
    CHECK(contains(&trie, "car"));
    CHECK_INT(insert(&trie, "car"), STATUS_ALREADY_IN);
    CHECK_INT(trie.size, 2);
    CHECK_INT(nodes(&trie.root), 5);
    destroy(&trie);
}

static void only_the_letters_a_to_z_are_allowed(void) {
    Trie trie;
    create(&trie);
    CHECK_INT(insert(&trie, ""), STATUS_BAD_WORD);
    CHECK_INT(insert(&trie, "Hello"), STATUS_BAD_WORD);
    CHECK_INT(insert(&trie, "no way"), STATUS_BAD_WORD);
    CHECK(!contains(&trie, "Hello"));
    CHECK_STR(suggestions(&trie, "H", 5), "");
    CHECK_INT(nodes(&trie.root), 1);
    destroy(&trie);
}

static void suggestions_are_in_order_and_limited(void) {
    static const char *WORDS[] = {"tea", "ten", "to", "a", "tent", "inn"};
    Trie trie;
    create(&trie);
    for (int i = 0; i < 6; i++) {
        insert(&trie, WORDS[i]);
    }
    CHECK_STR(suggestions(&trie, "", 100), "a inn tea ten tent to ");
    CHECK_STR(suggestions(&trie, "te", 100), "tea ten tent ");
    CHECK_STR(suggestions(&trie, "te", 2), "tea ten ");
    CHECK_STR(suggestions(&trie, "tent", 5), "tent ");
    CHECK_STR(suggestions(&trie, "tents", 5), "");
    CHECK_STR(suggestions(&trie, "te", 0), "");
    destroy(&trie);
}

static void deleting_a_word_keeps_what_others_need(void) {
    Trie trie;
    create(&trie);
    insert(&trie, "car");
    insert(&trie, "card");
    insert(&trie, "care");
    insert(&trie, "dog");
    CHECK_INT(delete_word(&trie, "car"), STATUS_OK);
    CHECK(!contains(&trie, "car"));
    CHECK_STR(suggestions(&trie, "", 10), "card care dog ");
    CHECK_INT(delete_word(&trie, "card"), STATUS_OK);
    CHECK_INT(delete_word(&trie, "care"), STATUS_OK);
    CHECK_INT(nodes(&trie.root), 4);
    CHECK_INT(delete_word(&trie, "dog"), STATUS_OK);
    CHECK_INT(nodes(&trie.root), 1);
    CHECK_INT(trie.size, 0);
    destroy(&trie);
}

/** All words of one to three letters from a to d: number n in base 5, where digit 0 means no letter. */
static int word_of(int n, char *word) {
    int length = 0;
    for (int place = 25; place > 0; place /= 5) {
        int digit = n / place % 5;
        if (digit != 0) {
            word[length++] = (char) ('a' + digit - 1);
        } else if (length > 0 || n % place == 0) {
            break;
        }
    }
    word[length] = '\0';
    return length;
}

static void it_agrees_with_a_plain_table_on_random_work(void) {
    enum { N = 125 };
    int in[N] = {0}, size = 0;
    static char expected[8000];
    Trie trie;
    create(&trie);
    srand(89);
    for (int i = 0; i < 10000; i++) {
        char word[4];
        int k = 25 * (1 + rand() % 4);          /* a first letter, and then perhaps a second and a third */
        int second = rand() % 5;
        k += 5 * second + (second == 0 ? 0 : rand() % 5);
        word_of(k, word);
        if (rand() % 2 == 0) {
            CHECK_INT(insert(&trie, word), in[k] ? STATUS_ALREADY_IN : STATUS_OK);
            size += !in[k];
            in[k] = 1;
        } else {
            CHECK_INT(delete_word(&trie, word), in[k] ? STATUS_OK : STATUS_NOT_FOUND);
            size -= in[k];
            in[k] = 0;
        }
        CHECK_INT(trie.size, size);
        if (i % 50 == 0) {
            expected[0] = '\0';
            for (int j = 0; j < N; j++) {       /* in base 5 the numbers are in the order of the words */
                if (in[j]) {
                    word_of(j, word);
                    strcat(expected, word);
                    strcat(expected, " ");
                }
            }
            CHECK_STR(suggestions(&trie, "", N), expected);
        }
    }
    destroy(&trie);
}

void run_tests(void) {
    RUN(an_empty_trie_has_nothing);
    RUN(the_beginning_of_a_word_is_not_a_word);
    RUN(only_the_letters_a_to_z_are_allowed);
    RUN(suggestions_are_in_order_and_limited);
    RUN(deleting_a_word_keeps_what_others_need);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}

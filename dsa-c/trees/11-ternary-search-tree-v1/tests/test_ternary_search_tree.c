/** Every behaviour the ternary search tree must have, including its edge cases. */
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "ternary_search_tree.h"

static char text[8000];

static void append(const char *word, void *context) {
    (void) context;
    strcat(text, word);
    strcat(text, " ");
}

static const char *starting(const TernarySearchTree *tree, const char *start) {
    text[0] = '\0';
    CHECK_INT(starting_with(tree, start, append, NULL), STATUS_OK);
    return text;
}

static const char *fitting(const TernarySearchTree *tree, const char *pattern) {
    text[0] = '\0';
    CHECK_INT(matching(tree, pattern, append, NULL), STATUS_OK);
    return text;
}

static int nodes(const struct node *node) {
    return node == NULL ? 0 : 1 + nodes(node->left) + nodes(node->middle) + nodes(node->right);
}

static void an_empty_tree_has_nothing(void) {
    TernarySearchTree tree;
    create(&tree);
    CHECK(!contains(&tree, "a"));
    CHECK(!contains(&tree, ""));
    CHECK_INT(delete_word(&tree, "a"), STATUS_NOT_FOUND);
    CHECK_STR(starting(&tree, ""), "");
    CHECK_STR(fitting(&tree, "?"), "");
    CHECK_INT(insert(&tree, ""), STATUS_BAD_WORD);
    CHECK_INT(insert(&tree, "a?"), STATUS_BAD_WORD);
    destroy(&tree);
}

static void a_smaller_letter_goes_left_and_a_larger_right(void) {
    TernarySearchTree tree;
    create(&tree);
    insert(&tree, "b");
    insert(&tree, "a");
    insert(&tree, "c");
    CHECK_INT(tree.root->letter, 'b');
    CHECK_INT(tree.root->left->letter, 'a');
    CHECK_INT(tree.root->right->letter, 'c');
    CHECK(tree.root->middle == NULL);
    destroy(&tree);
}

static void the_beginning_of_a_word_is_not_a_word(void) {
    TernarySearchTree tree;
    create(&tree);
    insert(&tree, "card");
    CHECK(!contains(&tree, "car"));
    CHECK_INT(insert(&tree, "car"), STATUS_OK);
    CHECK_INT(insert(&tree, "car"), STATUS_ALREADY_IN);
    CHECK_INT(tree.size, 2);
    CHECK_INT(nodes(tree.root), 4);
    CHECK_STR(starting(&tree, "car"), "car card ");
    CHECK_STR(starting(&tree, "cards"), "");
    destroy(&tree);
}

static void a_pattern_matches_words_of_its_own_length(void) {
    static const char *WORDS[] = {"cat", "cot", "cart", "dot", "do", "ca", "don't"};
    TernarySearchTree tree;
    create(&tree);
    for (int i = 0; i < 7; i++) {
        insert(&tree, WORDS[i]);
    }
    CHECK_STR(fitting(&tree, "c?t"), "cat cot ");
    CHECK_STR(fitting(&tree, "?ot"), "cot dot ");
    CHECK_STR(fitting(&tree, "??"), "ca do ");
    CHECK_STR(fitting(&tree, "cart"), "cart ");
    CHECK_STR(fitting(&tree, "don?t"), "don't ");
    CHECK_STR(fitting(&tree, "?"), "");
    CHECK_STR(fitting(&tree, ""), "");
    destroy(&tree);
}

/** Words of one to five letters from a to c: number n in base 4, where digit 0 means no letter. */
static void word_of(int n, char *word) {
    int length = 0;
    for (int place = 256; place > 0 && n / place % 4 != 0; place /= 4) {
        word[length++] = (char) ('a' + n / place % 4 - 1);
    }
    word[length] = '\0';
}

static int fits(const char *word, const char *pattern) {
    while (*word != '\0' && (*pattern == ANY || *pattern == *word)) {
        word++;
        pattern++;
    }
    return *word == '\0' && *pattern == '\0';
}

static void it_agrees_with_a_plain_table_on_random_work(void) {
    enum { SPACE = 1024 };
    static int in[SPACE];
    static char all[8000], fit[8000];
    int size = 0;
    TernarySearchTree tree;
    create(&tree);
    srand(101);
    for (int i = 0; i < 10000; i++) {
        char word[6], pattern[6];
        int k = 0, letters = 1 + rand() % 5;
        for (int j = 0; j < 5; j++) {
            k = 4 * k + (j < letters ? 1 + rand() % 3 : 0);
        }
        word_of(k, word);
        if (rand() % 2 == 0) {
            CHECK_INT(insert(&tree, word), in[k] ? STATUS_ALREADY_IN : STATUS_OK);
            size += !in[k];
            in[k] = 1;
        } else {
            CHECK_INT(delete_word(&tree, word), in[k] ? STATUS_OK : STATUS_NOT_FOUND);
            size -= in[k];
            in[k] = 0;
        }
        CHECK_INT(tree.size, size);
        if (i % 20 == 0) {
            strcpy(pattern, word);
            for (int j = 0; j < letters; j++) {
                pattern[j] = rand() % 2 == 0 ? ANY : pattern[j];
            }
            all[0] = fit[0] = '\0';
            for (int j = 0; j < SPACE; j++) {   /* in base 4 the numbers are in the order of the words */
                if (in[j]) {
                    word_of(j, word);
                    strcat(strcat(all, word), " ");
                    if (fits(word, pattern)) {
                        strcat(strcat(fit, word), " ");
                    }
                }
            }
            CHECK_STR(starting(&tree, ""), all);
            CHECK_STR(fitting(&tree, pattern), fit);
        }
    }
    for (int j = 0; j < SPACE; j++) {
        char word[6];
        word_of(j, word);
        CHECK(!in[j] || delete_word(&tree, word) == STATUS_OK);
    }
    CHECK(tree.root == NULL);
    destroy(&tree);
}

void run_tests(void) {
    RUN(an_empty_tree_has_nothing);
    RUN(a_smaller_letter_goes_left_and_a_larger_right);
    RUN(the_beginning_of_a_word_is_not_a_word);
    RUN(a_pattern_matches_words_of_its_own_length);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}

/** Every behaviour the radix tree must have, including its edge cases. */
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "radix_tree.h"

static char text[8000];

static void append(const char *word, void *context) {
    (void) context;
    strcat(text, word);
    strcat(text, " ");
}

static const char *suggestions(const RadixTree *tree, const char *start, int most) {
    text[0] = '\0';
    CHECK_INT(suggest(tree, start, most, append, NULL), STATUS_OK);
    return text;
}

static void append_shape(const struct node *node) {
    strcat(text, node->piece == NULL ? "" : node->piece);
    strcat(text, node->word ? "*" : "");
    for (const struct node *below = node->below; below != NULL; below = below->next) {
        strcat(text, below == node->below ? "(" : " ");
        append_shape(below);
    }
    strcat(text, node->below != NULL ? ")" : "");
}

static const char *shape(const RadixTree *tree) {
    text[0] = '\0';
    append_shape(&tree->root);
    return text;
}

/** Checks that nodes side by side are in order, and that none could be joined with the one below. */
static void check(const struct node *node, int top) {
    CHECK(top || node->word || (node->below != NULL && node->below->next != NULL));
    for (const struct node *below = node->below; below != NULL; below = below->next) {
        CHECK(below->piece[0] != '\0');
        CHECK(below->next == NULL || below->piece[0] < below->next->piece[0]);
        check(below, 0);
    }
}

static void an_empty_tree_has_nothing(void) {
    RadixTree tree;
    create(&tree);
    CHECK(!contains(&tree, "a"));
    CHECK(!contains(&tree, ""));
    CHECK_INT(delete_word(&tree, "a"), STATUS_NOT_FOUND);
    CHECK_INT(delete_word(&tree, ""), STATUS_NOT_FOUND);
    CHECK_INT(insert(&tree, ""), STATUS_BAD_WORD);
    CHECK_STR(suggestions(&tree, "", 10), "");
    destroy(&tree);
}

static void a_piece_is_cut_where_a_word_leaves_it(void) {
    RadixTree tree;
    create(&tree);
    insert(&tree, "card");
    CHECK_STR(shape(&tree), "(card*)");
    insert(&tree, "care");
    CHECK_STR(shape(&tree), "(car(d* e*))");
    CHECK(!contains(&tree, "car"));
    CHECK_INT(insert(&tree, "car"), STATUS_OK);
    CHECK_STR(shape(&tree), "(car*(d* e*))");
    CHECK_INT(insert(&tree, "car"), STATUS_ALREADY_IN);
    insert(&tree, "cards");
    CHECK_STR(shape(&tree), "(car*(d*(s*) e*))");
    CHECK_INT(tree.size, 4);
    destroy(&tree);
}

static void pieces_are_joined_again(void) {
    RadixTree tree;
    create(&tree);
    insert(&tree, "car");
    insert(&tree, "card");
    insert(&tree, "care");
    CHECK_INT(delete_word(&tree, "car"), STATUS_OK);
    CHECK_STR(shape(&tree), "(car(d* e*))");
    CHECK_INT(delete_word(&tree, "card"), STATUS_OK);
    CHECK_STR(shape(&tree), "(care*)");
    CHECK_INT(delete_word(&tree, "care"), STATUS_OK);
    CHECK_STR(shape(&tree), "");
    destroy(&tree);
}

static void suggestions_may_start_in_the_middle_of_a_piece(void) {
    static const char *WORDS[] = {"tea", "ten", "to", "a", "tent", "inn"};
    RadixTree tree;
    create(&tree);
    for (int i = 0; i < 6; i++) {
        insert(&tree, WORDS[i]);
    }
    CHECK_STR(suggestions(&tree, "", 100), "a inn tea ten tent to ");
    CHECK_STR(suggestions(&tree, "i", 5), "inn ");
    CHECK_STR(suggestions(&tree, "te", 2), "tea ten ");
    CHECK_STR(suggestions(&tree, "tent", 5), "tent ");
    CHECK_STR(suggestions(&tree, "tents", 5), "");
    CHECK_STR(suggestions(&tree, "ip", 5), "");
    CHECK_STR(suggestions(&tree, "te", 0), "");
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

static void it_agrees_with_a_plain_table_on_random_work(void) {
    enum { N = 1024 };
    static int in[N];
    static char expected[8000];
    int size = 0;
    RadixTree tree;
    create(&tree);
    srand(97);
    for (int i = 0; i < 10000; i++) {
        char word[6];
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
            check(&tree.root, 1);
            expected[0] = '\0';
            for (int j = 0; j < N; j++) {       /* in base 4 the numbers are in the order of the words */
                if (in[j]) {
                    word_of(j, word);
                    strcat(expected, word);
                    strcat(expected, " ");
                }
            }
            CHECK_STR(suggestions(&tree, "", N), expected);
        }
    }
    destroy(&tree);
}

void run_tests(void) {
    RUN(an_empty_tree_has_nothing);
    RUN(a_piece_is_cut_where_a_word_leaves_it);
    RUN(pieces_are_joined_again);
    RUN(suggestions_may_start_in_the_middle_of_a_piece);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}

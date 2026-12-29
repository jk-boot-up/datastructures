/** Every behaviour the text must have, including its edge cases. */
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "rope.h"

/** Checks what every joint knows, and that no joint leans to one side. Returns the letters below the node. */
static int check_node(const struct node *node) {
    if (node->left == NULL) {
        CHECK(node->length > 0);
        CHECK_INT(node->pieces, 1);
        return node->length;
    }
    CHECK_INT(node->pieces, node->left->pieces + node->right->pieces);
    CHECK(!leans(node));
    CHECK(node->left->above == node && node->right->above == node);
    CHECK_INT(node->length, check_node(node->left) + check_node(node->right));
    return node->length;
}

static void check_text(const Rope *rope, const char *expected) {
    char *text = malloc((size_t) length(rope) + 1);
    CHECK(text != NULL);
    copy_text(rope, text);
    CHECK_STR(text, expected);
    free(text);
}

static void an_empty_text_can_grow(void) {
    Rope text;
    create(&text);
    check_text(&text, "");
    CHECK_INT(insert_text(&text, 0, ""), STATUS_OK);
    CHECK_INT(delete_text(&text, 0, 0), STATUS_OK);
    CHECK_INT(insert_text(&text, 0, "abc"), STATUS_OK);
    check_text(&text, "abc");
    CHECK_INT(length(&text), 3);
    CHECK_INT(delete_text(&text, 0, 3), STATUS_OK);
    check_text(&text, "");
    destroy(&text);
}

static void text_goes_in_at_every_place(void) {
    Rope text;
    create(&text);
    CHECK_INT(insert_text(&text, 0, "bf"), STATUS_OK);
    CHECK_INT(insert_text(&text, 0, "a"), STATUS_OK);
    CHECK_INT(insert_text(&text, 2, "cde"), STATUS_OK);
    CHECK_INT(insert_text(&text, 6, "g"), STATUS_OK);
    CHECK_INT(insert_text(&text, 4, "__"), STATUS_OK);
    check_text(&text, "abcd__efg");
    for (int i = 0; i < 9; i++) {
        CHECK_INT(letter_at(&text, i), "abcd__efg"[i]);
    }
    destroy(&text);
}

static void letters_are_deleted_across_pieces(void) {
    Rope text;
    create(&text);
    CHECK_INT(insert_text(&text, 0, "abc"), STATUS_OK);
    CHECK_INT(insert_text(&text, 3, "def"), STATUS_OK);
    CHECK_INT(insert_text(&text, 6, "ghi"), STATUS_OK);
    CHECK_INT(delete_text(&text, 2, 7), STATUS_OK);
    check_text(&text, "abhi");
    CHECK_INT(text.top->pieces, 2);
    CHECK_INT(delete_text(&text, 0, 1), STATUS_OK);
    CHECK_INT(delete_text(&text, 2, 3), STATUS_OK);
    check_text(&text, "bh");
    CHECK_INT(delete_text(&text, 0, 2), STATUS_OK);
    CHECK_INT(length(&text), 0);
    destroy(&text);
}

static void places_outside_the_text_are_refused(void) {
    Rope text;
    create(&text);
    CHECK_INT(insert_text(&text, 0, "abc"), STATUS_OK);
    CHECK_INT(letter_at(&text, 3), '\0');
    CHECK_INT(insert_text(&text, 4, "x"), STATUS_NO_SUCH_PLACE);
    CHECK_INT(delete_text(&text, -1, 2), STATUS_NO_SUCH_PLACE);
    CHECK_INT(delete_text(&text, 2, 1), STATUS_NO_SUCH_PLACE);
    CHECK_INT(delete_text(&text, 2, 4), STATUS_NO_SUCH_PLACE);
    check_text(&text, "abc");
    destroy(&text);
}

static void the_ways_stay_short_when_all_is_typed_at_the_end(void) {
    Rope text;
    int steps = 0;
    create(&text);
    for (int i = 0; i < 20000; i++) {
        CHECK_INT(insert_text(&text, i, "x"), STATUS_OK);
    }
    check_node(text.top);
    for (const struct node *node = text.top; node->left != NULL; node = node->right) {
        steps++;
    }
    CHECK(steps <= 26);
    destroy(&text);
}

static void it_agrees_with_a_plain_array_on_random_work(void) {
    static char expected[60001];
    size_t n = 0;
    Rope text;
    create(&text);
    srand(87);
    for (int i = 0; i < 6000; i++) {
        size_t place = (size_t) rand() % (n + 1);
        if (rand() % 5 < 3) {
            const char *typed = &"abcdefghij"[rand() % 10];
            size_t more = strlen(typed);
            CHECK_INT(insert_text(&text, (int) place, typed), STATUS_OK);
            memmove(expected + place + more, expected + place, n + 1 - place);
            memcpy(expected + place, typed, more);
            n += more;
        } else {
            size_t to = place + (size_t) (rand() % (i % 500 == 0 ? 2000 : 20));
            to = to > n ? n : to;
            CHECK_INT(delete_text(&text, (int) place, (int) to), STATUS_OK);
            memmove(expected + place, expected + to, n + 1 - to);
            n -= to - place;
        }
        CHECK_INT(length(&text), (int) n);
        if (i % 20 == 0) {
            check_text(&text, expected);
            if (text.top != NULL) {
                check_node(text.top);
            }
        }
    }
    destroy(&text);
}

void run_tests(void) {
    RUN(an_empty_text_can_grow);
    RUN(text_goes_in_at_every_place);
    RUN(letters_are_deleted_across_pieces);
    RUN(places_outside_the_text_are_refused);
    RUN(the_ways_stay_short_when_all_is_typed_at_the_end);
    RUN(it_agrees_with_a_plain_array_on_random_work);
}

/** Every behaviour the text must have, including its edge cases. */
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "gap_buffer.h"

static void check_text(const GapBuffer *page, const char *expected) {
    char *text = malloc((size_t) length(page) + 1);
    CHECK(text != NULL);
    copy_text(page, text);
    CHECK_STR(text, expected);
    free(text);
}

static void an_empty_text_can_be_typed_into(void) {
    GapBuffer page;
    CHECK_INT(create(&page, 0), STATUS_OK);
    check_text(&page, "");
    CHECK_INT(delete_before(&page), STATUS_NO_SUCH_PLACE);
    CHECK_INT(delete_after(&page), STATUS_NO_SUCH_PLACE);
    CHECK_INT(type_text(&page, "hello"), STATUS_OK);
    check_text(&page, "hello");
    CHECK_INT(length(&page), 5);
    CHECK_INT(page.gap_start, 5);
    destroy(&page);
}

static void letters_go_in_at_the_cursor(void) {
    GapBuffer page;
    CHECK_INT(create(&page, 4), STATUS_OK);
    type_text(&page, "ad");
    move_to(&page, 1);
    type_text(&page, "bc");
    check_text(&page, "abcd");
    move_to(&page, 0);
    type_letter(&page, '_');
    move_to(&page, 5);
    type_letter(&page, '!');
    check_text(&page, "_abcd!");
    destroy(&page);
}

static void deleting_works_on_both_sides(void) {
    GapBuffer page;
    CHECK_INT(create(&page, 8), STATUS_OK);
    type_text(&page, "abcdef");
    move_to(&page, 3);
    CHECK_INT(delete_before(&page), STATUS_OK);
    CHECK_INT(delete_after(&page), STATUS_OK);
    check_text(&page, "abef");
    CHECK_INT(letter_at(&page, 1), 'b');
    CHECK_INT(letter_at(&page, 2), 'e');
    destroy(&page);
}

static void places_outside_the_text_are_refused(void) {
    GapBuffer page;
    CHECK_INT(create(&page, 8), STATUS_OK);
    type_text(&page, "abc");
    CHECK_INT(move_to(&page, 4), STATUS_NO_SUCH_PLACE);
    CHECK_INT(move_to(&page, -1), STATUS_NO_SUCH_PLACE);
    CHECK_INT(letter_at(&page, 3), '\0');
    destroy(&page);
}

static void it_agrees_with_a_plain_array_on_random_work(void) {
    static char expected[20001];
    size_t n = 0, cursor = 0;
    GapBuffer page;
    CHECK_INT(create(&page, 2), STATUS_OK);
    srand(84);
    for (int i = 0; i < 20000; i++) {
        switch (rand() % 6) {
        case 0:
            cursor = (size_t) rand() % (n + 1);
            CHECK_INT(move_to(&page, (int) cursor), STATUS_OK);
            break;
        case 1:
            CHECK_INT(delete_before(&page), cursor > 0 ? STATUS_OK : STATUS_NO_SUCH_PLACE);
            if (cursor > 0) {
                cursor--;
                memmove(expected + cursor, expected + cursor + 1, n-- - cursor);
            }
            break;
        case 2:
            CHECK_INT(delete_after(&page), cursor < n ? STATUS_OK : STATUS_NO_SUCH_PLACE);
            if (cursor < n) {
                memmove(expected + cursor, expected + cursor + 1, n-- - cursor);
            }
            break;
        default: {
            char letter = (char) ('a' + rand() % 26);
            CHECK_INT(type_letter(&page, letter), STATUS_OK);
            memmove(expected + cursor + 1, expected + cursor, ++n - cursor);
            expected[cursor++] = letter;
        }
        }
        CHECK_INT(page.gap_start, (int) cursor);
        CHECK_INT(length(&page), (int) n);
        if (i % 50 == 0) {
            check_text(&page, expected);
        }
    }
    destroy(&page);
}

void run_tests(void) {
    RUN(an_empty_text_can_be_typed_into);
    RUN(letters_go_in_at_the_cursor);
    RUN(deleting_works_on_both_sides);
    RUN(places_outside_the_text_are_refused);
    RUN(it_agrees_with_a_plain_array_on_random_work);
}

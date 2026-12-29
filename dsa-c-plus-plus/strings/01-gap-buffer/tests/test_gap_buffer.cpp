/** Every behaviour the text must have, including its edge cases. */
#include <random>
#include <string>

#include "check.hpp"
#include "gap_buffer.hpp"

static void an_empty_text_can_be_typed_into() {
    GapBuffer page(0);
    CHECK_EQ(page.text(), "");
    CHECK(!page.delete_before());
    CHECK(!page.delete_after());
    page.type("hello");
    CHECK_EQ(page.text(), "hello");
    CHECK_EQ(page.length(), 5);
    CHECK_EQ(page.cursor(), 5);
}

static void letters_go_in_at_the_cursor() {
    GapBuffer page(4);
    page.type("ad");
    page.move_to(1);
    page.type("bc");
    CHECK_EQ(page.text(), "abcd");
    page.move_to(0);
    page.type('_');
    page.move_to(5);
    page.type('!');
    CHECK_EQ(page.text(), "_abcd!");
}

static void deleting_works_on_both_sides() {
    GapBuffer page(8);
    page.type("abcdef");
    page.move_to(3);
    CHECK(page.delete_before());
    CHECK(page.delete_after());
    CHECK_EQ(page.text(), "abef");
    CHECK_EQ(page.at(1), 'b');
    CHECK_EQ(page.at(2), 'e');
    CHECK_EQ(page.cursor(), 2);
}

static void places_outside_the_text_are_refused() {
    GapBuffer page(8);
    page.type("abc");
    CHECK_THROWS(page.move_to(4), std::out_of_range);
    CHECK_THROWS(page.move_to(-1), std::out_of_range);
    CHECK_THROWS(page.at(3), std::out_of_range);
}

static void it_agrees_with_a_string_on_random_work() {
    std::mt19937 random(84);
    GapBuffer page(2);
    std::string expected;
    size_t cursor = 0;
    for (int i = 0; i < 20000; i++) {
        switch (random() % 6) {
        case 0:
            cursor = random() % (expected.size() + 1);
            page.move_to(static_cast<int>(cursor));
            break;
        case 1:
            CHECK_EQ(page.delete_before(), cursor > 0);
            if (cursor > 0) {
                expected.erase(--cursor, 1);
            }
            break;
        case 2:
            CHECK_EQ(page.delete_after(), cursor < expected.size());
            if (cursor < expected.size()) {
                expected.erase(cursor, 1);
            }
            break;
        default:
            char letter = static_cast<char>('a' + random() % 26);
            page.type(letter);
            expected.insert(cursor++, 1, letter);
        }
        CHECK_EQ(page.cursor(), static_cast<int>(cursor));
        CHECK_EQ(page.length(), static_cast<int>(expected.size()));
        if (i % 50 == 0) {
            CHECK_EQ(page.text(), expected);
        }
    }
}

void run_tests() {
    RUN(an_empty_text_can_be_typed_into);
    RUN(letters_go_in_at_the_cursor);
    RUN(deleting_works_on_both_sides);
    RUN(places_outside_the_text_are_refused);
    RUN(it_agrees_with_a_string_on_random_work);
}

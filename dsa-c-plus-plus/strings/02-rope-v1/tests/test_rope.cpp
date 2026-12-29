/** Every behaviour the text must have, including its edge cases. */
#include <random>
#include <string>

#include "check.hpp"
#include "rope.hpp"

/** Checks what every joint knows, and that no joint leans to one side. Returns the letters below the node. */
static int check_node(const Rope::Node *node) {
    if (node->left == nullptr) {
        CHECK(node->length > 0);
        CHECK_EQ(node->pieces, 1);
        return node->length;
    }
    CHECK_EQ(node->pieces, node->left->pieces + node->right->pieces);
    CHECK(!node->leans());
    CHECK(node->left->above == node && node->right->above == node);
    CHECK_EQ(node->length, check_node(node->left) + check_node(node->right));
    return node->length;
}

static void an_empty_text_can_grow() {
    Rope text("");
    CHECK_EQ(text.text(), "");
    CHECK_EQ(text.pieces(), 0);
    text.insert(0, "");
    text.erase(0, 0);
    text.insert(0, "abc");
    CHECK_EQ(text.text(), "abc");
    CHECK_EQ(text.length(), 3);
    text.erase(0, 3);
    CHECK_EQ(text.text(), "");
}

static void text_goes_in_at_every_place() {
    Rope text("bf");
    text.insert(0, "a");
    text.insert(2, "cde");
    text.insert(6, "g");
    text.insert(4, "__");
    const std::string expected = "abcd__efg";
    CHECK_EQ(text.text(), expected);
    for (int i = 0; i < 9; i++) {
        CHECK_EQ(text.at(i), expected[static_cast<size_t>(i)]);
    }
}

static void letters_are_deleted_across_pieces() {
    Rope text("abc");
    text.insert(3, "def");
    text.insert(6, "ghi");
    text.erase(2, 7);
    CHECK_EQ(text.text(), "abhi");
    CHECK_EQ(text.pieces(), 2);
    text.erase(0, 1);
    text.erase(2, 3);
    CHECK_EQ(text.text(), "bh");
    text.erase(1, 1);
    text.erase(0, 2);
    CHECK_EQ(text.length(), 0);
}

static void places_outside_the_text_are_refused() {
    Rope text("abc");
    CHECK_THROWS(text.at(3), std::out_of_range);
    CHECK_THROWS(text.insert(4, "x"), std::out_of_range);
    CHECK_THROWS(text.erase(-1, 2), std::out_of_range);
    CHECK_THROWS(text.erase(2, 1), std::out_of_range);
    CHECK_THROWS(text.erase(2, 4), std::out_of_range);
    CHECK_EQ(text.text(), "abc");
}

static void the_ways_stay_short_when_all_is_typed_at_the_end() {
    Rope text("");
    for (int i = 0; i < 20000; i++) {
        text.insert(i, "x");
    }
    check_node(text.top());
    int steps = 0;
    for (const Rope::Node *node = text.top(); node->left != nullptr; node = node->right) {
        steps++;
    }
    CHECK(steps <= 26);
}

static void it_agrees_with_a_string_on_random_work() {
    std::mt19937 random(87);
    Rope text("");
    std::string expected;
    for (int i = 0; i < 6000; i++) {
        size_t place = random() % (expected.size() + 1);
        if (random() % 5 < 3) {
            std::string typed = std::string("abcdefghij").substr(random() % 10);
            text.insert(static_cast<int>(place), typed);
            expected.insert(place, typed);
        } else {
            size_t to = std::min(expected.size(), place + random() % (i % 500 == 0 ? 2000 : 20));
            text.erase(static_cast<int>(place), static_cast<int>(to));
            expected.erase(place, to - place);
        }
        CHECK_EQ(text.length(), static_cast<int>(expected.size()));
        if (i % 20 == 0) {
            CHECK_EQ(text.text(), expected);
            if (text.pieces() > 0) {
                check_node(text.top());
            }
        }
    }
}

void run_tests() {
    RUN(an_empty_text_can_grow);
    RUN(text_goes_in_at_every_place);
    RUN(letters_are_deleted_across_pieces);
    RUN(places_outside_the_text_are_refused);
    RUN(the_ways_stay_short_when_all_is_typed_at_the_end);
    RUN(it_agrees_with_a_string_on_random_work);
}

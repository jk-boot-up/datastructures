/** Every behaviour the singly linked list must have, including its edge cases. */
#include <algorithm>
#include <random>
#include <sstream>
#include <vector>

#include "check.hpp"
#include "singly_linked_list.hpp"

static std::string text(const SinglyLinkedList<std::string> &list) {
    std::ostringstream out;
    list.display(out);
    return out.str();
}

static void elements_join_at_both_ends_and_between() {
    SinglyLinkedList<std::string> list;
    CHECK_EQ(text(list), "null");
    list.insert_at_end("b");
    list.insert_at_beginning("a");
    list.insert_at_end("d");
    list.insert_at_position(2, "c");
    list.insert_at_position(4, "e");
    list.insert_at_position(0, "z");
    CHECK_EQ(text(list), "z -> a -> b -> c -> d -> e -> null");
    CHECK_EQ(list.count(), 6);
    CHECK_THROWS(list.insert_at_position(7, "x"), std::out_of_range);
    CHECK_THROWS(list.insert_at_position(-1, "x"), std::out_of_range);
}

static void elements_leave_from_both_ends() {
    SinglyLinkedList<std::string> list;
    for (const char *v : {"a", "b", "c"}) {
        list.insert_at_end(v);
    }
    CHECK_EQ(list.delete_at_end(), "c");
    CHECK_EQ(list.delete_at_beginning(), "a");
    CHECK_EQ(list.delete_at_end(), "b");
    CHECK(list.is_empty());
    CHECK_THROWS(list.delete_at_end(), std::underflow_error);
    CHECK_THROWS(list.delete_at_beginning(), std::underflow_error);
    CHECK_THROWS(list.first(), std::underflow_error);
}

static void reversing_works_for_every_small_length() {
    for (int n = 0; n < 5; n++) {
        SinglyLinkedList<std::string> list;
        std::string expected;
        for (int i = 0; i < n; i++) {
            list.insert_at_end(std::to_string(i));
            expected = std::to_string(i) + " -> " + expected;
        }
        list.reverse();
        CHECK_EQ(text(list), expected + "null");
    }
}

static void it_behaves_like_a_vector_on_random_work() {
    std::mt19937 random(13);
    std::vector<std::string> expected;
    SinglyLinkedList<std::string> list;
    for (int i = 0; i < 3000; i++) {
        std::string v = std::to_string(random() % 30);
        auto found = std::find(expected.begin(), expected.end(), v);
        switch (random() % 4) {
            case 0:
                list.insert_at_end(v);
                expected.push_back(v);
                break;
            case 1: {
                int pos = static_cast<int>(random() % (expected.size() + 1));
                list.insert_at_position(pos, v);
                expected.insert(expected.begin() + pos, v);
                break;
            }
            case 2:
                CHECK_EQ(list.search(v), found == expected.end() ? -1 : static_cast<int>(found - expected.begin()));
                break;
            default:
                CHECK_EQ(list.delete_by_key(v), found != expected.end());
                if (found != expected.end()) {
                    expected.erase(found);
                }
        }
        CHECK_EQ(list.count(), static_cast<int>(expected.size()));
    }
    std::string all;
    for (const auto &v : expected) {
        all += v + " -> ";
    }
    CHECK_EQ(text(list), all + "null");
}

void run_tests() {
    RUN(elements_join_at_both_ends_and_between);
    RUN(elements_leave_from_both_ends);
    RUN(reversing_works_for_every_small_length);
    RUN(it_behaves_like_a_vector_on_random_work);
}

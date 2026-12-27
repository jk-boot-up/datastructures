/** Every behaviour the doubly linked list must have, including its edge cases. */
#include <algorithm>
#include <random>
#include <sstream>
#include <vector>

#include "check.hpp"
#include "doubly_linked_list.hpp"

/** The list holds exactly these values, read forwards and read backwards. */
static bool holds(const DoublyLinkedList<std::string> &list, const std::vector<std::string> &expected) {
    std::vector<std::string> forwards, backwards;
    for (const auto *node = list.first(); node != nullptr; node = node->next) {
        forwards.push_back(node->data);
    }
    for (const auto *node = list.last(); node != nullptr; node = node->prev) {
        backwards.push_back(node->data);
    }
    std::reverse(backwards.begin(), backwards.end());
    return forwards == expected && backwards == expected && list.count() == static_cast<int>(expected.size());
}

static void elements_join_anywhere() {
    DoublyLinkedList<std::string> list;
    CHECK(holds(list, {}));
    list.insert_at_end("b");
    list.insert_at_beginning("a");
    list.insert_at_position(2, "d");
    list.insert_at_position(2, "c");
    CHECK(holds(list, {"a", "b", "c", "d"}));
    CHECK_THROWS(list.insert_at_position(5, "x"), std::out_of_range);
    CHECK_THROWS(list.insert_at_position(-1, "x"), std::out_of_range);
    std::ostringstream out;
    list.display(out);
    CHECK_EQ(out.str(), "null <- a <-> b <-> c <-> d -> null");
    std::ostringstream back;
    list.display_backward(back);
    CHECK_EQ(back.str(), "d, c, b, a");
}

static void elements_leave_from_both_ends() {
    DoublyLinkedList<std::string> list;
    for (const char *v : {"a", "b", "c"}) {
        list.insert_at_end(v);
    }
    CHECK_EQ(list.delete_at_end(), "c");
    CHECK_EQ(list.delete_at_beginning(), "a");
    CHECK(holds(list, {"b"}));
    CHECK_EQ(list.delete_at_end(), "b");
    CHECK(holds(list, {}));
    CHECK_THROWS(list.delete_at_end(), std::underflow_error);
    CHECK_THROWS(list.delete_at_beginning(), std::underflow_error);
}

static void both_directions_agree_on_random_work() {
    std::mt19937 random(17);
    std::vector<std::string> expected;
    DoublyLinkedList<std::string> list;
    for (int i = 0; i < 2000; i++) {
        std::string v = std::to_string(random() % 30);
        auto found = std::find(expected.begin(), expected.end(), v);
        switch (random() % 5) {
            case 0:
            case 1: {
                int pos = static_cast<int>(random() % (expected.size() + 1));
                list.insert_at_position(pos, v);
                expected.insert(expected.begin() + pos, v);
                break;
            }
            case 2:
                CHECK_EQ(list.search(v), found == expected.end() ? -1 : static_cast<int>(found - expected.begin()));
                break;
            case 3:
                list.reverse();
                std::reverse(expected.begin(), expected.end());
                break;
            default:
                CHECK_EQ(list.delete_by_key(v), found != expected.end());
                if (found != expected.end()) {
                    expected.erase(found);
                }
        }
        CHECK(holds(list, expected));
    }
}

void run_tests() {
    RUN(elements_join_anywhere);
    RUN(elements_leave_from_both_ends);
    RUN(both_directions_agree_on_random_work);
}

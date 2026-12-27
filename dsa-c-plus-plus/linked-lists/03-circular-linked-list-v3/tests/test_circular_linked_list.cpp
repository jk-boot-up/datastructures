/** Every behaviour the circular linked list must have, including its edge cases. */
#include <algorithm>
#include <deque>
#include <random>
#include <sstream>

#include "check.hpp"
#include "circular_linked_list.hpp"

static std::string text(const CircularLinkedList<std::string> &list) {
    std::ostringstream out;
    list.display(out);
    return out.str();
}

static void the_last_node_leads_back_to_the_first() {
    CircularLinkedList<std::string> list;
    CHECK_EQ(text(list), "(empty)");
    CHECK_EQ(list.count(), 0);
    CHECK_EQ(list.search("a"), -1);
    CHECK(!list.delete_by_key("a"));
    list.insert_at_end("b");
    CHECK_EQ(text(list), "b -> (back to b)");
    list.insert_at_end("c");
    list.insert_at_beginning("a");
    CHECK_EQ(text(list), "a -> b -> c -> (back to a)");
    list.rotate();
    CHECK_EQ(text(list), "b -> c -> a -> (back to b)");
}

static void elements_leave_from_both_ends() {
    CircularLinkedList<std::string> list;
    for (const char *v : {"a", "b", "c"}) {
        list.insert_at_end(v);
    }
    CHECK_EQ(list.delete_at_end(), "c");
    CHECK_EQ(list.delete_at_beginning(), "a");
    CHECK_EQ(list.delete_at_end(), "b");
    CHECK(list.is_empty());
    CHECK_THROWS(list.delete_at_end(), std::underflow_error);
    CHECK_THROWS(list.delete_at_beginning(), std::underflow_error);
    CHECK_THROWS(list.rotate(), std::underflow_error);
    CHECK_THROWS(list.first(), std::underflow_error);
}

static void it_behaves_like_a_deque_on_random_work() {
    std::mt19937 random(19);
    std::deque<std::string> expected;
    CircularLinkedList<std::string> list;
    for (int i = 0; i < 3000; i++) {
        std::string v = std::to_string(random() % 20);
        auto found = std::find(expected.begin(), expected.end(), v);
        switch (random() % 5) {
            case 0:
                list.insert_at_beginning(v);
                expected.push_front(v);
                break;
            case 1:
                list.insert_at_end(v);
                expected.push_back(v);
                break;
            case 2:
                if (!expected.empty()) {
                    list.rotate();
                    expected.push_back(expected.front());
                    expected.pop_front();
                    CHECK_EQ(list.first(), expected.front());
                }
                break;
            case 3:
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
    while (!expected.empty()) {
        CHECK_EQ(list.delete_at_end(), expected.back());
        expected.pop_back();
    }
    CHECK(list.is_empty());
}

void run_tests() {
    RUN(the_last_node_leads_back_to_the_first);
    RUN(elements_leave_from_both_ends);
    RUN(it_behaves_like_a_deque_on_random_work);
}

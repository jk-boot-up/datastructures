/** Every behaviour the deque must have, including its edge cases. */
#include <deque>
#include <random>
#include <sstream>

#include "check.hpp"
#include "deque.hpp"

static std::string text(const Deque<std::string> &d) {
    std::ostringstream out;
    d.display(out);
    return out.str();
}

static void elements_join_and_leave_at_both_ends() {
    Deque<std::string> d(4);
    d.insert_rear("b");
    d.insert_rear("c");
    d.insert_front("a");
    CHECK_EQ(text(d), "[a, b, c]");
    CHECK_EQ(d.front_index(), 3);
    CHECK_EQ(d.front(), "a");
    CHECK_EQ(d.rear(), "c");
    CHECK_EQ(d.delete_rear(), "c");
    CHECK_EQ(d.delete_front(), "a");
    CHECK_EQ(d.delete_front(), "b");
    CHECK(d.is_empty());
}

static void growing_keeps_the_order_of_a_wrapped_array() {
    Deque<std::string> d(3);
    d.insert_rear("b");
    d.insert_rear("c");
    d.insert_front("a");
    d.insert_rear("d");
    CHECK_EQ(text(d), "[a, b, c, d]");
    CHECK_EQ(d.capacity(), 6);
    CHECK_EQ(d.front_index(), 0);
}

static void an_empty_deque_underflows_at_both_ends() {
    Deque<std::string> d(2);
    CHECK_THROWS(d.delete_front(), std::underflow_error);
    CHECK_THROWS(d.delete_rear(), std::underflow_error);
    CHECK_THROWS(d.front(), std::underflow_error);
    CHECK_THROWS(d.rear(), std::underflow_error);
    CHECK_THROWS(Deque<std::string>(0), std::invalid_argument);
}

static void it_behaves_like_the_standard_deque_on_random_work() {
    std::mt19937 random(5);
    std::deque<std::string> expected;
    Deque<std::string> d(1);
    for (int i = 0; i < 5000; i++) {
        std::string v = std::to_string(i);
        switch (random() % 5) {
            case 0:
                d.insert_front(v);
                expected.push_front(v);
                break;
            case 1:
            case 2:
                d.insert_rear(v);
                expected.push_back(v);
                break;
            case 3:
                if (!expected.empty()) {
                    CHECK_EQ(d.delete_front(), expected.front());
                    expected.pop_front();
                }
                break;
            default:
                if (!expected.empty()) {
                    CHECK_EQ(d.delete_rear(), expected.back());
                    expected.pop_back();
                }
        }
        CHECK_EQ(d.size(), static_cast<int>(expected.size()));
    }
}

void run_tests() {
    RUN(elements_join_and_leave_at_both_ends);
    RUN(growing_keeps_the_order_of_a_wrapped_array);
    RUN(an_empty_deque_underflows_at_both_ends);
    RUN(it_behaves_like_the_standard_deque_on_random_work);
}

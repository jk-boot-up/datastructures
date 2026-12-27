/** Every behaviour the stack must have, including its edge cases. */
#include <random>
#include <sstream>
#include <vector>

#include "brackets.hpp"
#include "check.hpp"
#include "stack.hpp"

static std::string text(const Stack<std::string> &s) {
    std::ostringstream out;
    s.display(out);
    return out.str();
}

static void a_new_stack_is_empty() {
    Stack<std::string> s(3);
    CHECK(s.is_empty());
    CHECK(!s.is_full());
    CHECK_EQ(s.top_index(), -1);
    CHECK_EQ(text(s), "[]");
}

static void the_last_element_in_is_the_first_out() {
    Stack<std::string> s(3);
    s.push("a");
    s.push("b");
    s.push("c");
    CHECK_EQ(text(s), "[a, b, c <- top]");
    CHECK_EQ(s.pop(), "c");
    CHECK_EQ(s.peek(), "b");
    CHECK_EQ(s.pop(), "b");
    CHECK_EQ(s.pop(), "a");
    CHECK(s.is_empty());
}

static void overflow_and_underflow_are_refused() {
    Stack<std::string> s(1);
    CHECK_THROWS(s.pop(), std::underflow_error);
    CHECK_THROWS(s.peek(), std::underflow_error);
    s.push("a");
    CHECK_THROWS(s.push("b"), std::overflow_error);
    CHECK_EQ(text(s), "[a <- top]");
    CHECK_THROWS(Stack<std::string>(0), std::invalid_argument);
}

static void search_counts_down_from_the_top() {
    Stack<std::string> s(4);
    for (const char *v : {"a", "b", "a", "c"}) {
        s.push(v);
    }
    CHECK_EQ(s.search("c"), 0);
    CHECK_EQ(s.search("a"), 1);
    CHECK_EQ(s.search("b"), 2);
    CHECK_EQ(s.search("z"), -1);
}

static void it_behaves_like_a_vector_on_random_work() {
    std::mt19937 random(7);
    std::vector<std::string> expected;
    Stack<std::string> s(50);
    for (int i = 0; i < 5000; i++) {
        if (random() % 2 == 0 && !s.is_full()) {
            s.push(std::to_string(i));
            expected.push_back(std::to_string(i));
        } else if (!s.is_empty()) {
            CHECK_EQ(s.pop(), expected.back());
            expected.pop_back();
        }
        CHECK_EQ(s.size(), static_cast<int>(expected.size()));
    }
}

static void brackets_close_in_the_reverse_order_they_opened() {
    CHECK(balanced("({[]})"));
    CHECK(balanced(""));
    CHECK(!balanced("([)]"));
    CHECK(!balanced("(("));
    CHECK(!balanced("())"));
}

void run_tests() {
    RUN(a_new_stack_is_empty);
    RUN(the_last_element_in_is_the_first_out);
    RUN(overflow_and_underflow_are_refused);
    RUN(search_counts_down_from_the_top);
    RUN(it_behaves_like_a_vector_on_random_work);
    RUN(brackets_close_in_the_reverse_order_they_opened);
}

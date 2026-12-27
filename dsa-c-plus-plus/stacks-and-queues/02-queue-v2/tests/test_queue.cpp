/** Every behaviour the queue must have, including its edge cases. */
#include <deque>
#include <random>
#include <sstream>

#include "check.hpp"
#include "queue.hpp"

static std::string text(const Queue<std::string> &q) {
    std::ostringstream out;
    q.display(out);
    return out.str();
}

static void the_first_element_in_is_the_first_out() {
    Queue<std::string> q;
    CHECK_EQ(text(q), "front and rear: empty");
    q.enqueue("a");
    q.enqueue("b");
    q.enqueue("c");
    CHECK_EQ(text(q), "front -> a -> b -> c <- rear");
    CHECK_EQ(q.front(), "a");
    CHECK_EQ(q.rear(), "c");
    CHECK_EQ(q.dequeue(), "a");
    CHECK_EQ(q.dequeue(), "b");
    CHECK_EQ(q.size(), 1);
}

static void the_queue_works_again_after_becoming_empty() {
    Queue<std::string> q;
    q.enqueue("a");
    q.dequeue();
    CHECK(q.is_empty());
    q.enqueue("b");
    CHECK_EQ(q.front(), "b");
    CHECK_EQ(q.rear(), "b");
}

static void an_empty_queue_underflows() {
    Queue<std::string> q;
    CHECK_THROWS(q.dequeue(), std::underflow_error);
    CHECK_THROWS(q.front(), std::underflow_error);
    CHECK_THROWS(q.rear(), std::underflow_error);
}

static void search_counts_who_is_ahead() {
    Queue<std::string> q;
    for (const char *v : {"a", "b", "c", "b"}) {
        q.enqueue(v);
    }
    CHECK_EQ(q.search("a"), 0);
    CHECK_EQ(q.search("b"), 1);
    CHECK_EQ(q.search("z"), -1);
}

static void it_behaves_like_a_deque_on_random_work() {
    std::mt19937 random(11);
    std::deque<std::string> expected;
    Queue<std::string> q;
    for (int i = 0; i < 5000; i++) {
        if (random() % 5 < 3) {
            q.enqueue(std::to_string(i));
            expected.push_back(std::to_string(i));
        } else if (!q.is_empty()) {
            CHECK_EQ(q.dequeue(), expected.front());
            expected.pop_front();
        }
        CHECK_EQ(q.size(), static_cast<int>(expected.size()));
    }
}

void run_tests() {
    RUN(the_first_element_in_is_the_first_out);
    RUN(the_queue_works_again_after_becoming_empty);
    RUN(an_empty_queue_underflows);
    RUN(search_counts_who_is_ahead);
    RUN(it_behaves_like_a_deque_on_random_work);
}

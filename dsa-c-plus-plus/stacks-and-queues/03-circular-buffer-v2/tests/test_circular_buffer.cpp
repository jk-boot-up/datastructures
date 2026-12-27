/** Every behaviour the circular buffer must have, including its edge cases. */
#include <deque>
#include <random>
#include <sstream>

#include "check.hpp"
#include "circular_buffer.hpp"

static std::string text(const CircularBuffer<std::string> &b) {
    std::ostringstream out;
    b.display(out);
    return out.str();
}

static void a_new_buffer_is_empty() {
    CircularBuffer<std::string> b(3);
    CHECK(b.is_empty());
    CHECK_EQ(text(b), "[]");
    CHECK_THROWS(b.read(), std::underflow_error);
    CHECK_THROWS(b.get(0), std::out_of_range);
    CHECK_THROWS(CircularBuffer<std::string>(0), std::invalid_argument);
}

static void a_full_buffer_replaces_its_oldest_element() {
    CircularBuffer<std::string> b(3);
    CHECK(!b.write("a"));
    b.write("b");
    b.write("c");
    CHECK(b.is_full());
    CHECK(b.write("d"));
    CHECK_EQ(text(b), "[b, c, d]");
    std::ostringstream places;
    b.display_places(places);
    CHECK_EQ(places.str(), "| d | b | c |");
    CHECK_EQ(b.get(2), "d");
    CHECK_EQ(b.read(), "b");
}

static void a_buffer_of_one_place_keeps_the_newest() {
    CircularBuffer<std::string> b(1);
    b.write("a");
    b.write("b");
    CHECK_EQ(text(b), "[b]");
    CHECK_EQ(b.read(), "b");
    CHECK(b.is_empty());
}

static void it_always_holds_the_newest_elements_on_random_work() {
    std::mt19937 random(3);
    std::deque<std::string> expected;
    CircularBuffer<std::string> b(7);
    for (int i = 0; i < 5000; i++) {
        if (random() % 3 > 0) {
            CHECK_EQ(b.write(std::to_string(i)), expected.size() == 7);
            expected.push_back(std::to_string(i));
            if (expected.size() > 7) {
                expected.pop_front();
            }
        } else if (!b.is_empty()) {
            CHECK_EQ(b.read(), expected.front());
            expected.pop_front();
        }
        CHECK_EQ(b.size(), static_cast<int>(expected.size()));
        for (int k = 0; k < b.size(); k++) {
            CHECK_EQ(b.get(k), expected[static_cast<size_t>(k)]);
        }
    }
}

void run_tests() {
    RUN(a_new_buffer_is_empty);
    RUN(a_full_buffer_replaces_its_oldest_element);
    RUN(a_buffer_of_one_place_keeps_the_newest);
    RUN(it_always_holds_the_newest_elements_on_random_work);
}

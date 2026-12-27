/** Every behaviour the dynamic array must have, including its edge cases. */
#include <algorithm>
#include <random>
#include <sstream>
#include <vector>

#include "check.hpp"
#include "dynamic_array.hpp"

static std::string text(const DynamicArray<std::string> &a) {
    std::ostringstream out;
    a.traverse(out);
    return out.str();
}

static void it_doubles_when_full_and_keeps_every_element() {
    DynamicArray<std::string> a;
    CHECK_EQ(text(a), "[]");
    CHECK_EQ(a.capacity(), 4);
    for (int i = 0; i < 9; i++) {
        a.append(std::to_string(i));
    }
    CHECK_EQ(a.capacity(), 16);
    CHECK_EQ(text(a), "[0, 1, 2, 3, 4, 5, 6, 7, 8]");
}

static void it_halves_when_a_quarter_full() {
    DynamicArray<std::string> a;
    for (int i = 0; i < 9; i++) {
        a.append(std::to_string(i));
    }
    while (a.size() > 4) {
        a.delete_at_end();
    }
    CHECK_EQ(a.capacity(), 8);
    CHECK_EQ(text(a), "[0, 1, 2, 3]");
    a.append("x");
    CHECK_EQ(a.capacity(), 8);
}

static void positions_outside_the_elements_are_refused() {
    DynamicArray<std::string> a;
    CHECK_THROWS(a.delete_at_end(), std::underflow_error);
    CHECK_THROWS(a.delete_at(0), std::underflow_error);
    a.append("a");
    CHECK_THROWS(a.get(1), std::out_of_range);
    CHECK_THROWS(a.update(1, "x"), std::out_of_range);
    CHECK_THROWS(a.insert_at(2, "x"), std::out_of_range);
    CHECK_THROWS(a.insert_at(-1, "x"), std::out_of_range);
    CHECK_THROWS(a.delete_at(1), std::out_of_range);
}

static void an_element_can_be_inserted_into_its_own_array() {
    DynamicArray<std::string> a;
    for (const char *v : {"a", "b", "c", "d"}) {
        a.append(v);
    }
    a.insert_at(0, a.get(3));
    CHECK_EQ(text(a), "[d, a, b, c, d]");
}

static void it_behaves_like_a_vector_on_random_work() {
    std::mt19937 random(29);
    std::vector<std::string> expected;
    DynamicArray<std::string> a;
    for (int i = 0; i < 4000; i++) {
        std::string v = std::to_string(random() % 40);
        bool growing = i / 500 % 2 == 0;
        if (random() % 4 < (growing ? 3u : 1u)) {
            int pos = static_cast<int>(random() % (expected.size() + 1));
            a.insert_at(pos, v);
            expected.insert(expected.begin() + pos, v);
        } else if (!expected.empty()) {
            int pos = static_cast<int>(random() % expected.size());
            CHECK_EQ(a.delete_at(pos), expected[static_cast<size_t>(pos)]);
            expected.erase(expected.begin() + pos);
        }
        auto it = std::find(expected.begin(), expected.end(), v);
        CHECK_EQ(a.linear_search(v), it == expected.end() ? -1 : static_cast<int>(it - expected.begin()));
        CHECK_EQ(a.size(), static_cast<int>(expected.size()));
        CHECK(a.capacity() == 4 || a.size() > a.capacity() / 4);
    }
}

void run_tests() {
    RUN(it_doubles_when_full_and_keeps_every_element);
    RUN(it_halves_when_a_quarter_full);
    RUN(positions_outside_the_elements_are_refused);
    RUN(an_element_can_be_inserted_into_its_own_array);
    RUN(it_behaves_like_a_vector_on_random_work);
}

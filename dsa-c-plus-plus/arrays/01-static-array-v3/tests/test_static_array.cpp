/** Every behaviour the static array must have, including its edge cases. */
#include <algorithm>
#include <random>
#include <sstream>
#include <vector>

#include "check.hpp"
#include "static_array.hpp"

using Array = StaticArray<int>;

static std::string text(const Array &a) {
    std::ostringstream out;
    a.traverse(out);
    return out.str();
}

static void elements_are_inserted_and_deleted_anywhere() {
    Array a(4);
    CHECK_EQ(text(a), "[]");
    a.insert_at(0, 2);
    a.insert_at(0, 1);
    a.insert_at(2, 4);
    a.insert_at(2, 3);
    CHECK_EQ(text(a), "[1, 2, 3, 4]");
    CHECK_THROWS(a.insert_at(0, 5), std::overflow_error);
    CHECK_EQ(a.delete_at(1), 2);
    CHECK_EQ(a.delete_at(2), 4);
    CHECK_EQ(text(a), "[1, 3]");
}

static void positions_outside_the_elements_are_refused() {
    Array a(5);
    CHECK_THROWS(a.delete_at(0), std::underflow_error);
    a.insert_at(0, 1);
    CHECK_THROWS(a.get(1), std::out_of_range);
    CHECK_THROWS(a.update(-1, 0), std::out_of_range);
    CHECK_THROWS(a.insert_at(2, 9), std::out_of_range);
    CHECK_THROWS(a.delete_at(1), std::out_of_range);
    CHECK_THROWS(Array(-1), std::invalid_argument);
    a.update(0, 7);
    CHECK_EQ(a.get(0), 7);
}

static void searches_agree_with_the_standard_library() {
    std::mt19937 random(23);
    for (int n = 0; n < 40; n++) {
        std::vector<int> v;
        Array a(40);
        for (int i = 0; i < n; i++) {
            v.push_back(static_cast<int>(random() % 50));
        }
        std::sort(v.begin(), v.end());
        for (int x : v) {
            a.insert_at(a.size(), x);
        }
        for (int key = -1; key <= 50; key++) {
            auto it = std::find(v.begin(), v.end(), key);
            CHECK_EQ(a.linear_search(key), it == v.end() ? -1 : static_cast<int>(it - v.begin()));
            int at = a.binary_search(key);
            CHECK_EQ(at == -1, it == v.end());
            CHECK(at == -1 || a.get(at) == key);
        }
        CHECK_EQ(a.find_max(), n == 0 ? -1 : static_cast<int>(std::max_element(v.begin(), v.end()) - v.begin()));
        a.reverse();
        std::reverse(v.begin(), v.end());
        for (int i = 0; i < n; i++) {
            CHECK_EQ(a.get(i), v[static_cast<size_t>(i)]);
        }
    }
}

static void it_holds_strings_too() {
    StaticArray<std::string> a(3);
    a.insert_at(0, "b");
    a.insert_at(0, "a");
    CHECK_EQ(a.binary_search("b"), 1);
    CHECK_EQ(a.find_max(), 1);
}

void run_tests() {
    RUN(elements_are_inserted_and_deleted_anywhere);
    RUN(positions_outside_the_elements_are_refused);
    RUN(searches_agree_with_the_standard_library);
    RUN(it_holds_strings_too);
}

/** Every behaviour the heap must have, including its edge cases. */
#include <algorithm>
#include <functional>
#include <queue>
#include <random>
#include <vector>

#include "d_ary_heap.hpp"
#include "check.hpp"

using Heap = DAryHeap<int>;

/** Checks that nobody is smaller than the one above. */
static void check(const Heap &heap) {
    for (int i = 1; i < heap.size(); i++) {
        CHECK(heap.at((i - 1) / heap.ways()) <= heap.at(i));
    }
}

static void an_empty_heap_has_no_first() {
    Heap heap(3);
    CHECK_EQ(heap.size(), 0);
    CHECK_THROWS(heap.first(), std::underflow_error);
    CHECK_THROWS(heap.remove_first(), std::underflow_error);
    CHECK_THROWS(heap.at(0), std::out_of_range);
}

static void the_smallest_is_always_at_the_front() {
    Heap heap(3);
    heap.insert(5);
    CHECK_EQ(heap.first(), 5);
    heap.insert(7);
    CHECK_EQ(heap.first(), 5);
    heap.insert(2);
    CHECK_EQ(heap.first(), 2);
    CHECK_EQ(heap.at(1), 7);
    CHECK_EQ(heap.at(2), 5);
    CHECK_THROWS(Heap(1), std::invalid_argument);
}

static void the_same_value_may_be_in_twice() {
    Heap heap(3);
    for (int value : {3, 1, 3, 1}) {
        heap.insert(value);
    }
    for (int expected : {1, 1, 3, 3}) {
        CHECK_EQ(heap.remove_first(), expected);
    }
    CHECK_EQ(heap.size(), 0);
}

static void the_last_one_sinks_below_the_smallest_of_all() {
    Heap heap(3);
    for (int value : {1, 5, 4, 2, 9, 8, 7, 6}) {
        heap.insert(value);
    }
    CHECK_EQ(heap.remove_first(), 1);
    const int expected[] = {2, 5, 4, 6, 9, 8, 7};
    for (int i = 0; i < 7; i++) {
        CHECK_EQ(heap.at(i), expected[i]);
    }
}

static void a_value_of_the_heap_itself_can_be_put_in_again() {
    Heap heap(3);
    for (int i = 0; i < 8; i++) {
        heap.insert(i);
    }
    heap.insert(heap.first());                  /* the array grows here, and the old one is deleted */
    CHECK_EQ(heap.remove_first(), 0);
    CHECK_EQ(heap.remove_first(), 0);
    CHECK_EQ(heap.remove_first(), 1);
}

static void all_at_once_gives_a_heap_of_any_length() {
    std::mt19937 random(5);
    for (int n = 0; n < 60; n++) {
        std::vector<int> values;
        for (int i = 0; i < n; i++) {
            values.push_back(static_cast<int>(random() % 40));
        }
        Heap heap(2 + n % 7, values.data(), n);
        check(heap);
        CHECK_EQ(heap.size(), n);
        std::sort(values.begin(), values.end());
        for (int expected : values) {
            CHECK_EQ(heap.remove_first(), expected);
        }
    }
}

static void it_behaves_like_a_priority_queue_on_random_work() {
    std::mt19937 random(74);
    std::priority_queue<int, std::vector<int>, std::greater<int>> expected;
    Heap heap(3);
    for (int i = 0; i < 20000; i++) {
        if (random() % 5 < 3 || expected.empty()) {
            int value = static_cast<int>(random() % 500);
            expected.push(value);
            heap.insert(value);
        } else {
            CHECK_EQ(heap.remove_first(), expected.top());
            expected.pop();
        }
        CHECK_EQ(heap.size(), static_cast<int>(expected.size()));
        if (!expected.empty()) {
            CHECK_EQ(heap.first(), expected.top());
        }
        if (i % 50 == 0) {
            check(heap);
        }
    }
}

void run_tests() {
    RUN(an_empty_heap_has_no_first);
    RUN(the_smallest_is_always_at_the_front);
    RUN(the_same_value_may_be_in_twice);
    RUN(the_last_one_sinks_below_the_smallest_of_all);
    RUN(a_value_of_the_heap_itself_can_be_put_in_again);
    RUN(all_at_once_gives_a_heap_of_any_length);
    RUN(it_behaves_like_a_priority_queue_on_random_work);
}

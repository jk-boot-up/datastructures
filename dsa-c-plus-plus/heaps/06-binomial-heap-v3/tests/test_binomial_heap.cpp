/** Every behaviour the heap must have, including its edge cases. */
#include <functional>
#include <queue>
#include <random>
#include <vector>

#include "check.hpp"
#include "binomial_heap.hpp"

using Heap = BinomialHeap<int>;

/** Checks one tree: its size, its order, and that the trees below it are 1/2, 1/4, ... of its size. */
static void check(const Heap::Node *node) {
    int nodes = 1, half = node->size / 2;
    for (const Heap::Node *below = node->below; below != nullptr; below = below->next) {
        CHECK(below->value >= node->value);
        CHECK_EQ(below->size, half);
        check(below);
        nodes += below->size;
        half /= 2;
    }
    CHECK_EQ(nodes, node->size);
}

static void check(const Heap &heap) {
    int nodes = 0, before = 0;
    for (const Heap::Node *top = heap.root(); top != nullptr; top = top->next) {
        CHECK(top->size > before);
        before = top->size;
        nodes += top->size;
        check(top);
    }
    CHECK_EQ(nodes, heap.size());
}

static void fill(Heap &heap, std::initializer_list<int> values) {
    for (int value : values) {
        heap.insert(value);
    }
    check(heap);
}

static void takes_out(Heap &heap, std::initializer_list<int> expected) {
    for (int value : expected) {
        CHECK_EQ(heap.first(), value);
        CHECK_EQ(heap.remove_first(), value);
        check(heap);
    }
}

static void an_empty_heap_has_no_first() {
    Heap heap;
    CHECK_THROWS(heap.first(), std::underflow_error);
    CHECK_THROWS(heap.remove_first(), std::underflow_error);
    CHECK_EQ(heap.size(), 0);
}

static void the_smallest_comes_out_first_and_equal_ones_both() {
    Heap heap;
    fill(heap, {5, 3, 8, 3, 1, 9, 1});
    takes_out(heap, {1, 1, 3, 3, 5, 8, 9});
}

static void merging_takes_everything_and_leaves_the_other_empty() {
    Heap heap, other;
    fill(heap, {4, 1, 7});
    fill(other, {5, 2});
    heap.merge(other);
    CHECK_EQ(heap.size(), 5);
    CHECK_EQ(other.size(), 0);
    CHECK_THROWS(other.first(), std::underflow_error);
    other.insert(6);
    takes_out(heap, {1, 2, 4, 5, 7});
    takes_out(other, {6});
}

static void merging_with_an_empty_heap_or_with_itself_changes_nothing() {
    Heap heap, empty;
    fill(heap, {4, 1, 7});
    heap.merge(empty);
    heap.merge(heap);
    CHECK_EQ(heap.size(), 3);
    empty.merge(heap);
    takes_out(empty, {1, 4, 7});
}

static void many_come_out_in_order_however_they_came_in() {
    const int n = 5000;
    Heap rising, falling;
    for (int i = 0; i < n; i++) {
        rising.insert(i);
        falling.insert(n - 1 - i);
    }
    for (int i = 0; i < n; i++) {
        CHECK_EQ(rising.remove_first(), i);
        CHECK_EQ(falling.remove_first(), i);
    }
}

static void two_heaps_agree_with_priority_queues_on_random_work() {
    std::mt19937 random(77);
    std::priority_queue<int, std::vector<int>, std::greater<int>> expected[2];
    Heap heaps[2];
    for (int i = 0; i < 20000; i++) {
        int k = static_cast<int>(random() % 2), what = static_cast<int>(random() % 100);
        if (what < 55) {
            int value = static_cast<int>(random() % 400);
            expected[k].push(value);
            heaps[k].insert(value);
        } else if (what == 99) {
            for (; !expected[1 - k].empty(); expected[1 - k].pop()) {
                expected[k].push(expected[1 - k].top());
            }
            heaps[k].merge(heaps[1 - k]);
        } else if (!expected[k].empty()) {
            CHECK_EQ(heaps[k].remove_first(), expected[k].top());
            expected[k].pop();
        }
        CHECK_EQ(heaps[k].size(), static_cast<int>(expected[k].size()));
        CHECK_EQ(heaps[1 - k].size(), static_cast<int>(expected[1 - k].size()));
        if (i % 50 == 0) {
            check(heaps[k]);
        }
    }
}

void run_tests() {
    RUN(an_empty_heap_has_no_first);
    RUN(the_smallest_comes_out_first_and_equal_ones_both);
    RUN(merging_takes_everything_and_leaves_the_other_empty);
    RUN(merging_with_an_empty_heap_or_with_itself_changes_nothing);
    RUN(many_come_out_in_order_however_they_came_in);
    RUN(two_heaps_agree_with_priority_queues_on_random_work);
}

/** Every behaviour the heap must have, including its edge cases. */
#include <initializer_list>
#include <random>
#include <vector>

#include "check.hpp"
#include "fibonacci_heap.hpp"

using Heap = FibonacciHeap<int>;

/** Checks a ring and all that is below it, and returns the number of nodes. */
static int check(const Heap::Node *ring, const Heap::Node *above) {
    int nodes = 0, in_ring = 0;
    const Heap::Node *node = ring;
    do {
        in_ring++;
        CHECK(node->right->left == node);
        CHECK(node->above == above);
        CHECK(above == nullptr || above->value <= node->value);
        CHECK(above != nullptr || !node->lost_one);
        CHECK_EQ(node->below == nullptr, node->children == 0);
        int below = node->below == nullptr ? 0 : check(node->below, node);
        int least = 1, next = 2;                /* with 0, 1, 2, 3, ... children at least 1, 2, 3, 5, ... nodes */
        for (int i = 0; i < node->children; i++) {
            int sum = least + next;
            least = next;
            next = sum;
        }
        CHECK(below + 1 >= least);
        nodes += below + 1;
        node = node->right;
    } while (node != ring);
    CHECK(above == nullptr || above->children == in_ring);
    return nodes;
}

static void check(const Heap &heap) {
    CHECK_EQ(heap.size() == 0 ? 0 : check(heap.first(), nullptr), heap.size());
}

static void fill(Heap &heap, std::initializer_list<int> values) {
    for (int value : values) {
        heap.insert(value);
    }
    check(heap);
}

static void takes_out(Heap &heap, std::initializer_list<int> expected) {
    for (int value : expected) {
        CHECK_EQ(heap.first()->value, value);
        CHECK_EQ(heap.remove_first(), value);
        check(heap);
    }
    CHECK_EQ(heap.size(), 0);
}

static void an_empty_heap_has_no_first() {
    Heap heap;
    CHECK_THROWS(heap.first(), std::underflow_error);
    CHECK_THROWS(heap.remove_first(), std::underflow_error);
}

static void the_smallest_comes_out_first_and_equal_ones_both() {
    Heap heap;
    fill(heap, {5, 3, 8, 3, 1, 9, 1});
    takes_out(heap, {1, 1, 3, 3, 5, 8, 9});
}

static void merging_takes_everything_and_leaves_the_other_empty() {
    Heap heap, other;
    fill(heap, {4, 1, 7});
    fill(other, {5, 0});
    heap.merge(other);
    heap.merge(other);
    heap.merge(heap);
    check(heap);
    CHECK_EQ(other.size(), 0);
    CHECK_THROWS(other.first(), std::underflow_error);
    other.merge(heap);
    takes_out(other, {0, 1, 4, 5, 7});
}

static void a_value_can_only_become_smaller() {
    Heap heap;
    heap.insert(5);
    Heap::Node *node = heap.insert(8);
    CHECK_THROWS(heap.decrease(node, 9), std::invalid_argument);
    heap.decrease(node, 8);
    CHECK_EQ(heap.first()->value, 5);
    heap.decrease(node, 2);
    CHECK(heap.first() == node);
    takes_out(heap, {2, 5});
}

static void a_node_that_loses_two_is_taken_off_too() {
    Heap heap;
    fill(heap, {3, 12, 7, 15, 9});
    Heap::Node *twenty = heap.insert(20), *eleven = heap.insert(11);
    heap.insert(18);
    Heap::Node *fourteen = heap.insert(14);
    heap.remove_first();
    CHECK(twenty->above == eleven);
    CHECK(fourteen->above == eleven);
    heap.decrease(twenty, 6);
    CHECK(eleven->lost_one);
    CHECK(eleven->above != nullptr);
    heap.decrease(fourteen, 5);
    CHECK(eleven->above == nullptr);
    CHECK(!eleven->lost_one);
    takes_out(heap, {5, 6, 7, 9, 11, 12, 15, 18});
}

static void it_agrees_with_a_plain_list_on_random_work() {
    std::mt19937 random(78);
    std::vector<Heap::Node *> in;
    Heap heap;
    for (int i = 0; i < 20000; i++) {
        int what = static_cast<int>(random() % 10);
        if (what < 4 || in.empty()) {
            in.push_back(heap.insert(static_cast<int>(random() % 100000)));
        } else if (what < 8) {
            Heap::Node *node = in[random() % in.size()];
            heap.decrease(node, node->value - static_cast<int>(random() % 20000));
        } else {
            const Heap::Node *first = heap.first();
            size_t place = in.size();
            for (size_t k = 0; k < in.size(); k++) {
                CHECK(first->value <= in[k]->value);
                place = in[k] == first ? k : place;
            }
            CHECK(place < in.size());
            in.erase(in.begin() + static_cast<long>(place));
            int value = first->value;
            CHECK_EQ(heap.remove_first(), value);
        }
        CHECK_EQ(heap.size(), static_cast<int>(in.size()));
        if (i % 50 == 0) {
            check(heap);
        }
    }
}

void run_tests() {
    RUN(an_empty_heap_has_no_first);
    RUN(the_smallest_comes_out_first_and_equal_ones_both);
    RUN(merging_takes_everything_and_leaves_the_other_empty);
    RUN(a_value_can_only_become_smaller);
    RUN(a_node_that_loses_two_is_taken_off_too);
    RUN(it_agrees_with_a_plain_list_on_random_work);
}

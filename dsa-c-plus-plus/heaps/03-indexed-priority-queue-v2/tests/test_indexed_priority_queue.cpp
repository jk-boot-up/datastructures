/** Every behaviour the queue must have, including its edge cases. */
#include <random>
#include <set>
#include <utility>

#include "check.hpp"
#include "indexed_priority_queue.hpp"

using Queue = IndexedPriorityQueue<int>;

/** Checks the order of the heap, and that the two arrays agree with each other. */
static void check(const Queue &queue, int items) {
    for (int place = 0; place < queue.size(); place++) {
        int item = queue.item_at(place);
        CHECK_EQ(queue.place_of(item), place);
        CHECK(place == 0 || queue.priority_of(queue.item_at((place - 1) / 2)) <= queue.priority_of(item));
    }
    int in = 0;
    for (int item = 0; item < items; item++) {
        in += queue.contains(item);
    }
    CHECK_EQ(in, queue.size());
}

static void an_empty_queue_has_no_first() {
    Queue queue(3);
    CHECK_THROWS(queue.first(), std::underflow_error);
    CHECK_THROWS(queue.remove_first(), std::underflow_error);
    CHECK(!queue.contains(0));
    CHECK_THROWS(queue.priority_of(1), std::out_of_range);
    CHECK_THROWS(queue.contains(3), std::out_of_range);
    CHECK_THROWS(queue.item_at(0), std::out_of_range);
}

static void an_item_is_in_only_once() {
    Queue queue(3);
    CHECK(queue.insert(1, 50));
    CHECK(!queue.insert(1, 20));
    CHECK_EQ(queue.priority_of(1), 50);
    CHECK_EQ(queue.size(), 1);
}

static void a_change_moves_an_item_both_ways() {
    Queue queue(4);
    for (int item = 0; item < 4; item++) {
        queue.insert(item, 10 * item);
    }
    CHECK_EQ(queue.first(), 0);
    CHECK(queue.change(3, -5));
    CHECK_EQ(queue.first(), 3);
    CHECK(queue.change(3, 99));
    CHECK_EQ(queue.first(), 0);
    check(queue, 4);
    queue.remove(2);
    CHECK(!queue.change(2, 1));
}

static void any_item_can_be_taken_out_and_put_in_again() {
    for (int gone = 0; gone < 7; gone++) {
        Queue queue(7);
        for (int item = 0; item < 7; item++) {
            queue.insert(item, item * 3 % 7);
        }
        CHECK(queue.remove(gone));
        CHECK(!queue.remove(gone));
        check(queue, 7);
        CHECK(queue.insert(gone, -1));
        CHECK_EQ(queue.first(), gone);
        check(queue, 7);
    }
}

static void the_replacement_can_also_climb() {
    Queue queue(7);
    const int priorities[] = {1, 10, 2, 11, 12, 3, 4};      /* taking out item 3 brings a 4 below the 10 */
    for (int item = 0; item < 7; item++) {
        queue.insert(item, priorities[item]);
    }
    queue.remove(3);
    CHECK_EQ(queue.place_of(6), 1);
    check(queue, 7);
}

static void it_agrees_with_a_sorted_set_on_random_work() {
    const int items = 200;
    std::mt19937 random(76);
    std::set<std::pair<int, int>> expected;     /* priority and item */
    int now[items];
    for (int &priority : now) {
        priority = -1;
    }
    Queue queue(items);
    for (int i = 0; i < 20000; i++) {
        int item = static_cast<int>(random() % items), priority = static_cast<int>(random() % 1000);
        bool in = now[item] != -1;
        switch (random() % 4) {
        case 0:
            CHECK_EQ(queue.insert(item, priority), !in);
            priority = in ? now[item] : priority;
            break;
        case 1:
            CHECK_EQ(queue.change(item, priority), in);
            priority = in ? priority : -1;
            break;
        case 2:
            CHECK_EQ(queue.remove(item), in);
            priority = -1;
            break;
        default:
            if (expected.empty()) {
                continue;
            }
            CHECK_EQ(queue.priority_of(queue.first()), expected.begin()->first);
            item = queue.remove_first();
            priority = -1;
        }
        expected.erase({now[item], item});
        now[item] = priority;
        if (priority != -1) {
            expected.insert({priority, item});
        }
        CHECK_EQ(queue.size(), static_cast<int>(expected.size()));
        if (i % 50 == 0) {
            check(queue, items);
        }
    }
}

void run_tests() {
    RUN(an_empty_queue_has_no_first);
    RUN(an_item_is_in_only_once);
    RUN(a_change_moves_an_item_both_ways);
    RUN(any_item_can_be_taken_out_and_put_in_again);
    RUN(the_replacement_can_also_climb);
    RUN(it_agrees_with_a_sorted_set_on_random_work);
}

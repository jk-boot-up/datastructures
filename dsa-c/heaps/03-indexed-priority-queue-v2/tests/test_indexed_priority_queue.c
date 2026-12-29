/** Every behaviour the queue must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "indexed_priority_queue.h"

enum { ITEMS = 200, MOST = 1000 };
static int NUMBER[MOST];
#define PRIORITY(n) (&NUMBER[n])

static int priority_of(const IndexedPriorityQueue *queue, int item) {
    return *(const int *) queue->priorities[item];
}

static int compare_int(const void *a, const void *b) {
    return *(const int *) a - *(const int *) b;
}

static void make(IndexedPriorityQueue *queue, int items) {
    CHECK_INT(create(queue, items, compare_int), STATUS_OK);
}

static int first(const IndexedPriorityQueue *queue) {
    int item;
    return get_first(queue, &item) == STATUS_OK ? item : -1;
}

/** Checks the order of the heap, and that the two arrays agree with each other. */
static void check(const IndexedPriorityQueue *queue) {
    int in = 0;
    for (int place = 0; place < queue->size; place++) {
        int item = queue->heap[place];
        CHECK_INT(queue->places[item], place);
        CHECK(place == 0 || priority_of(queue, queue->heap[(place - 1) / 2]) <= priority_of(queue, item));
    }
    for (int item = 0; item < queue->items; item++) {
        in += contains(queue, item);
    }
    CHECK_INT(in, queue->size);
}

static void an_empty_queue_has_no_first(void) {
    IndexedPriorityQueue queue;
    int item;
    make(&queue, 3);
    CHECK_INT(get_first(&queue, &item), STATUS_UNDERFLOW);
    CHECK_INT(remove_first(&queue, &item), STATUS_UNDERFLOW);
    CHECK(!contains(&queue, 0));
    CHECK(!contains(&queue, 3));
    CHECK(!contains(&queue, -1));
    CHECK_INT(insert(&queue, 3, PRIORITY(1)), STATUS_NO_SUCH_ITEM);
    CHECK_INT(remove_item(&queue, 1), STATUS_NOT_FOUND);
    destroy(&queue);
}

static void an_item_is_in_only_once(void) {
    IndexedPriorityQueue queue;
    make(&queue, 3);
    CHECK_INT(insert(&queue, 1, PRIORITY(50)), STATUS_OK);
    CHECK_INT(insert(&queue, 1, PRIORITY(20)), STATUS_ALREADY_IN);
    CHECK_INT(priority_of(&queue, 1), 50);
    CHECK_INT(queue.size, 1);
    destroy(&queue);
}

static void a_change_moves_an_item_both_ways(void) {
    IndexedPriorityQueue queue;
    make(&queue, 4);
    for (int item = 0; item < 4; item++) {
        insert(&queue, item, PRIORITY(10 + 10 * item));
    }
    CHECK_INT(first(&queue), 0);
    CHECK_INT(change(&queue, 3, PRIORITY(5)), STATUS_OK);
    CHECK_INT(first(&queue), 3);
    CHECK_INT(change(&queue, 3, PRIORITY(99)), STATUS_OK);
    CHECK_INT(first(&queue), 0);
    check(&queue);
    remove_item(&queue, 2);
    CHECK_INT(change(&queue, 2, PRIORITY(1)), STATUS_NOT_FOUND);
    destroy(&queue);
}

static void any_item_can_be_taken_out_and_put_in_again(void) {
    for (int gone = 0; gone < 7; gone++) {
        IndexedPriorityQueue queue;
        make(&queue, 7);
        for (int item = 0; item < 7; item++) {
            insert(&queue, item, PRIORITY(1 + item * 3 % 7));
        }
        CHECK_INT(remove_item(&queue, gone), STATUS_OK);
        CHECK_INT(remove_item(&queue, gone), STATUS_NOT_FOUND);
        check(&queue);
        CHECK_INT(insert(&queue, gone, PRIORITY(0)), STATUS_OK);
        CHECK_INT(first(&queue), gone);
        check(&queue);
        destroy(&queue);
    }
}

static void the_replacement_can_also_climb(void) {
    static const int PRIORITIES[] = {1, 10, 2, 11, 12, 3, 4};       /* taking out item 3 brings a 4 below the 10 */
    IndexedPriorityQueue queue;
    make(&queue, 7);
    for (int item = 0; item < 7; item++) {
        insert(&queue, item, PRIORITY(PRIORITIES[item]));
    }
    remove_item(&queue, 3);
    CHECK_INT(queue.places[6], 1);
    check(&queue);
    destroy(&queue);
}

static void it_agrees_with_a_plain_table_on_random_work(void) {
    int now[ITEMS], size = 0;
    IndexedPriorityQueue queue;
    make(&queue, ITEMS);
    for (int item = 0; item < ITEMS; item++) {
        now[item] = -1;
    }
    srand(76);
    for (int i = 0; i < 20000; i++) {
        int item = rand() % ITEMS, priority = rand() % MOST, in = now[item] != -1;
        switch (rand() % 4) {
        case 0:
            CHECK_INT(insert(&queue, item, PRIORITY(priority)), in ? STATUS_ALREADY_IN : STATUS_OK);
            size += !in;
            now[item] = in ? now[item] : priority;
            break;
        case 1:
            CHECK_INT(change(&queue, item, PRIORITY(priority)), in ? STATUS_OK : STATUS_NOT_FOUND);
            now[item] = in ? priority : -1;
            break;
        case 2:
            CHECK_INT(remove_item(&queue, item), in ? STATUS_OK : STATUS_NOT_FOUND);
            size -= in;
            now[item] = -1;
            break;
        default:
            if (remove_first(&queue, &item) == STATUS_OK) {
                for (int other = 0; other < ITEMS; other++) {
                    CHECK(now[other] == -1 || now[item] <= now[other]);
                }
                now[item] = -1;
                size--;
            } else {
                CHECK_INT(size, 0);
            }
        }
        CHECK_INT(queue.size, size);
        if (i % 50 == 0) {
            check(&queue);
        }
    }
    destroy(&queue);
}

void run_tests(void) {
    for (int i = 0; i < MOST; i++) {
        NUMBER[i] = i;
    }
    RUN(an_empty_queue_has_no_first);
    RUN(an_item_is_in_only_once);
    RUN(a_change_moves_an_item_both_ways);
    RUN(any_item_can_be_taken_out_and_put_in_again);
    RUN(the_replacement_can_also_climb);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}

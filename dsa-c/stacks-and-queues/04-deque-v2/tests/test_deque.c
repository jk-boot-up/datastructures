/** Every behaviour the deque must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "deque.h"

static void elements_join_and_leave_at_both_ends(void) {
    Deque d;
    const void *v;
    create(&d, 4);
    insert_rear(&d, "b");
    insert_rear(&d, "c");
    insert_front(&d, "a");
    CHECK_INT(d.front, 3);
    get_front(&d, &v);
    CHECK_STR(v, "a");
    get_rear(&d, &v);
    CHECK_STR(v, "c");
    delete_rear(&d, &v);
    CHECK_STR(v, "c");
    delete_front(&d, &v);
    CHECK_STR(v, "a");
    delete_front(&d, &v);
    CHECK_STR(v, "b");
    CHECK(is_empty(&d));
    destroy(&d);
}

static void growing_keeps_the_order_of_a_wrapped_array(void) {
    Deque d;
    const void *v;
    const char *order[] = {"a", "b", "c", "d"};
    create(&d, 3);
    insert_rear(&d, "b");
    insert_rear(&d, "c");
    insert_front(&d, "a");
    insert_rear(&d, "d");
    CHECK_INT(d.capacity, 6);
    CHECK_INT(d.front, 0);
    for (int i = 0; i < 4; i++) {
        delete_front(&d, &v);
        CHECK_STR(v, order[i]);
    }
    destroy(&d);
}

static void an_empty_deque_underflows_at_both_ends(void) {
    Deque d;
    const void *v;
    create(&d, 2);
    CHECK_INT(delete_front(&d, &v), STATUS_UNDERFLOW);
    CHECK_INT(delete_rear(&d, &v), STATUS_UNDERFLOW);
    CHECK_INT(get_front(&d, &v), STATUS_UNDERFLOW);
    CHECK_INT(get_rear(&d, &v), STATUS_UNDERFLOW);
    destroy(&d);
}

/* The expected contents are line[low] to line[high - 1], in an array too long to run out of either way. */
static void it_behaves_like_a_long_array_on_random_work(void) {
    static const char text[5000] = {0};
    static const void *line[10000];
    int low = 5000, high = 5000;
    Deque d;
    create(&d, 1);
    srand(5);
    for (int i = 0; i < 5000; i++) {
        const void *v;
        int choice = rand() % 5;
        if (choice == 0) {
            line[--low] = &text[i];
            insert_front(&d, &text[i]);
        } else if (choice <= 2) {
            line[high++] = &text[i];
            insert_rear(&d, &text[i]);
        } else if (low < high && choice == 3) {
            delete_front(&d, &v);
            CHECK(v == line[low++]);
        } else if (low < high) {
            delete_rear(&d, &v);
            CHECK(v == line[--high]);
        }
        CHECK_INT(d.size, high - low);
    }
    destroy(&d);
}

void run_tests(void) {
    RUN(elements_join_and_leave_at_both_ends);
    RUN(growing_keeps_the_order_of_a_wrapped_array);
    RUN(an_empty_deque_underflows_at_both_ends);
    RUN(it_behaves_like_a_long_array_on_random_work);
}

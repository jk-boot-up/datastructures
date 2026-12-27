/** Every behaviour the queue must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "queue.h"

static int equal_text(const void *a, const void *b) {
    return strcmp(a, b) == 0;
}

static void the_first_element_in_is_the_first_out(void) {
    Queue q;
    const void *v;
    create(&q);
    enqueue(&q, "a");
    enqueue(&q, "b");
    enqueue(&q, "c");
    CHECK_INT(q.size, 3);
    front(&q, &v);
    CHECK_STR(v, "a");
    rear(&q, &v);
    CHECK_STR(v, "c");
    dequeue(&q, &v);
    CHECK_STR(v, "a");
    dequeue(&q, &v);
    CHECK_STR(v, "b");
    dequeue(&q, &v);
    CHECK_STR(v, "c");
    CHECK(is_empty(&q));
    destroy(&q);
}

static void the_queue_works_again_after_becoming_empty(void) {
    Queue q;
    const void *v;
    create(&q);
    enqueue(&q, "a");
    dequeue(&q, &v);
    CHECK(q.rear == NULL);
    enqueue(&q, "b");
    CHECK(q.front == q.rear);
    front(&q, &v);
    CHECK_STR(v, "b");
    destroy(&q);
}

static void an_empty_queue_underflows(void) {
    Queue q;
    const void *v;
    create(&q);
    CHECK_INT(dequeue(&q, &v), STATUS_UNDERFLOW);
    CHECK_INT(front(&q, &v), STATUS_UNDERFLOW);
    CHECK_INT(rear(&q, &v), STATUS_UNDERFLOW);
}

static void search_counts_who_is_ahead(void) {
    Queue q;
    create(&q);
    enqueue(&q, "a");
    enqueue(&q, "b");
    enqueue(&q, "b");
    CHECK_INT(search(&q, "a", equal_text), 0);
    CHECK_INT(search(&q, "b", equal_text), 1);
    CHECK_INT(search(&q, "z", equal_text), -1);
    destroy(&q);
}

static void it_behaves_like_a_numbered_line_on_random_work(void) {
    static const char text[5000] = {0};     /* 5000 different addresses to queue */
    int in = 0, gone = 0;
    Queue q;
    create(&q);
    srand(11);
    for (int i = 0; i < 5000; i++) {
        if (rand() % 5 < 3) {
            CHECK_INT(enqueue(&q, &text[in]), STATUS_OK);
            in++;
        } else if (gone < in) {
            const void *v;
            CHECK_INT(dequeue(&q, &v), STATUS_OK);
            CHECK(v == &text[gone]);
            gone++;
        }
        CHECK_INT(q.size, in - gone);
    }
    destroy(&q);
}

void run_tests(void) {
    RUN(the_first_element_in_is_the_first_out);
    RUN(the_queue_works_again_after_becoming_empty);
    RUN(an_empty_queue_underflows);
    RUN(search_counts_who_is_ahead);
    RUN(it_behaves_like_a_numbered_line_on_random_work);
}

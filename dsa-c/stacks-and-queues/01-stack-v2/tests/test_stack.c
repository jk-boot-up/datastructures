/** Every behaviour the stack must have, including its edge cases. */
#include <stdlib.h>

#include "brackets.h"
#include "check.h"
#include "stack.h"

typedef const void *Element;

static int equal_text(const void *a, const void *b) {
    return strcmp(a, b) == 0;
}

static void a_new_stack_is_empty(void) {
    Stack s;
    Element v;
    CHECK(create(&s, 3));
    CHECK(is_empty(&s));
    CHECK(!is_full(&s));
    CHECK_INT(s.top, -1);
    CHECK_INT(pop(&s, &v), STATUS_UNDERFLOW);
    CHECK_INT(peek(&s, &v), STATUS_UNDERFLOW);
    destroy(&s);
}

static void the_last_element_in_is_the_first_out(void) {
    Stack s;
    Element v;
    create(&s, 3);
    push(&s, "a");
    push(&s, "b");
    push(&s, "c");
    pop(&s, &v);
    CHECK_STR(v, "c");
    peek(&s, &v);
    CHECK_STR(v, "b");
    pop(&s, &v);
    CHECK_STR(v, "b");
    pop(&s, &v);
    CHECK_STR(v, "a");
    CHECK(is_empty(&s));
    destroy(&s);
}

static void a_full_stack_overflows_and_is_unchanged(void) {
    Stack s;
    Element v;
    create(&s, 1);
    CHECK_INT(push(&s, "a"), STATUS_OK);
    CHECK(is_full(&s));
    CHECK_INT(push(&s, "b"), STATUS_OVERFLOW);
    peek(&s, &v);
    CHECK_STR(v, "a");
    destroy(&s);
}

static void search_counts_down_from_the_top(void) {
    Stack s;
    create(&s, 4);
    push(&s, "a");
    push(&s, "b");
    push(&s, "a");
    push(&s, "c");
    CHECK_INT(search(&s, "c", equal_text), 0);
    CHECK_INT(search(&s, "a", equal_text), 1);
    CHECK_INT(search(&s, "b", equal_text), 2);
    CHECK_INT(search(&s, "z", equal_text), -1);
    destroy(&s);
}

static void it_behaves_like_a_plain_array_on_random_work(void) {
    static const char text[256] = {0};      /* 256 different addresses to push */
    const char *expected[50];
    int n = 0;
    Stack s;
    create(&s, 50);
    srand(7);
    for (int i = 0; i < 5000; i++) {
        if (rand() % 2 == 0 && n < 50) {
            expected[n] = &text[i % 256];
            CHECK_INT(push(&s, expected[n]), STATUS_OK);
            n++;
        } else if (n > 0) {
            Element v;
            n--;
            CHECK_INT(pop(&s, &v), STATUS_OK);
            CHECK(v == expected[n]);
        }
        CHECK_INT(s.top, n - 1);
    }
    destroy(&s);
}

static void brackets_close_in_the_reverse_order_they_opened(void) {
    CHECK(balanced("({[]})"));
    CHECK(balanced(""));
    CHECK(!balanced("([)]"));
    CHECK(!balanced("(("));
    CHECK(!balanced("())"));
}

void run_tests(void) {
    RUN(a_new_stack_is_empty);
    RUN(the_last_element_in_is_the_first_out);
    RUN(a_full_stack_overflows_and_is_unchanged);
    RUN(search_counts_down_from_the_top);
    RUN(it_behaves_like_a_plain_array_on_random_work);
    RUN(brackets_close_in_the_reverse_order_they_opened);
}

/** Every behaviour the heap must have, including its edge cases. */
#include <stdlib.h>
#include <string.h>

#include "d_ary_heap.h"
#include "check.h"

enum { VALUES = 500, MANY = 20000 };
static int NUMBER[MANY + 1];
#define ELEMENT(n) (&NUMBER[n])

static int number_of(const void *element) {
    return *(const int *) element;
}

static int compare_int(const void *a, const void *b) {
    return number_of(a) - number_of(b);
}

static void make(DAryHeap *heap) {
    create(heap, 3, compare_int);
}

/** Takes the first one out and returns its number, or -1 when the heap is empty. */
static int take(DAryHeap *heap) {
    const void *value;
    return remove_first(heap, &value) == STATUS_OK ? number_of(value) : -1;
}

/** Checks that nobody is smaller than the one above. */
static void check(const DAryHeap *heap) {
    for (int i = 1; i < heap->size; i++) {
        CHECK(number_of(heap->arr[(i - 1) / heap->ways]) <= number_of(heap->arr[i]));
    }
}

static void an_empty_heap_has_no_first(void) {
    DAryHeap heap;
    const void *value;
    make(&heap);
    CHECK_INT(get_first(&heap, &value), STATUS_UNDERFLOW);
    CHECK_INT(remove_first(&heap, &value), STATUS_UNDERFLOW);
    CHECK_INT(heap.size, 0);
    destroy(&heap);
}

static void the_smallest_is_always_at_the_front(void) {
    DAryHeap heap;
    const void *value;
    make(&heap);
    insert(&heap, ELEMENT(5));
    insert(&heap, ELEMENT(7));
    CHECK_INT(get_first(&heap, &value), STATUS_OK);
    CHECK_INT(number_of(value), 5);
    insert(&heap, ELEMENT(2));
    get_first(&heap, &value);
    CHECK_INT(number_of(value), 2);
    CHECK_INT(heap.size, 3);
    destroy(&heap);
}

static void the_same_value_may_be_in_twice(void) {
    static const int IN[] = {3, 1, 3, 1}, OUT[] = {1, 1, 3, 3};
    DAryHeap heap;
    make(&heap);
    for (int i = 0; i < 4; i++) {
        insert(&heap, ELEMENT(IN[i]));
    }
    for (int i = 0; i < 4; i++) {
        CHECK_INT(take(&heap), OUT[i]);
    }
    CHECK_INT(take(&heap), -1);
    destroy(&heap);
}

static void the_last_one_sinks_below_the_smallest_of_all(void) {
    static const int IN[] = {1, 5, 4, 2, 9, 8, 7, 6}, LEFT[] = {2, 5, 4, 6, 9, 8, 7};
    DAryHeap heap;
    make(&heap);
    for (int i = 0; i < 8; i++) {
        insert(&heap, ELEMENT(IN[i]));
    }
    CHECK_INT(take(&heap), 1);
    for (int i = 0; i < 7; i++) {
        CHECK_INT(number_of(heap.arr[i]), LEFT[i]);
    }
    destroy(&heap);
}

static void all_at_once_gives_a_heap_of_any_length(void) {
    srand(5);
    for (int n = 0; n < 60; n++) {
        const void *values[60];
        int count[40] = {0};
        for (int i = 0; i < n; i++) {
            int k = rand() % 40;
            values[i] = ELEMENT(k);
            count[k]++;
        }
        DAryHeap heap;
        CHECK_INT(create_from(&heap, 2 + n % 7, values, n, compare_int), STATUS_OK);
        check(&heap);
        CHECK_INT(heap.size, n);
        for (int k = 0; k < 40; k++) {
            while (count[k]-- > 0) {
                CHECK_INT(take(&heap), k);
            }
        }
        insert(&heap, ELEMENT(3));              /* it can still grow */
        CHECK_INT(take(&heap), 3);
        destroy(&heap);
    }
}

static void many_come_out_in_order(void) {
    DAryHeap heap;
    make(&heap);
    for (int i = MANY; i > 0; i--) {
        insert(&heap, ELEMENT(i));
    }
    for (int i = 1; i <= MANY; i++) {
        CHECK_INT(take(&heap), i);
    }
    destroy(&heap);
}

static void it_agrees_with_a_plain_table_on_random_work(void) {
    int count[VALUES] = {0}, size = 0;
    DAryHeap heap;
    make(&heap);
    srand(74);
    for (int i = 0; i < MANY; i++) {
        if (rand() % 5 < 3 || size == 0) {
            int k = rand() % VALUES;
            CHECK_INT(insert(&heap, ELEMENT(k)), STATUS_OK);
            count[k]++;
            size++;
        } else {
            int k = 0;
            while (count[k] == 0) {
                k++;
            }
            CHECK_INT(take(&heap), k);
            count[k]--;
            size--;
        }
        CHECK_INT(heap.size, size);
        if (i % 50 == 0) {
            check(&heap);
        }
    }
    destroy(&heap);
}

void run_tests(void) {
    for (int i = 0; i <= MANY; i++) {
        NUMBER[i] = i;
    }
    RUN(an_empty_heap_has_no_first);
    RUN(the_smallest_is_always_at_the_front);
    RUN(the_same_value_may_be_in_twice);
    RUN(the_last_one_sinks_below_the_smallest_of_all);
    RUN(all_at_once_gives_a_heap_of_any_length);
    RUN(many_come_out_in_order);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}

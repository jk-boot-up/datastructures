/** Every behaviour the heap must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "leftist_heap.h"

enum { VALUES = 400, MANY = 5000 };
static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

/* The heap keeps addresses, so the numbers live here: the address of NUMBER[n] stands for n. */
static int NUMBER[MANY];
#define ELEMENT(n) (&NUMBER[n])

static int number_of(const void *element) {
    return *(const int *) element;
}

/** Checks both rules, and returns the number of nodes on the way that always goes right. */
static int check_part(const struct node *node) {
    if (node == NULL) {
        return 0;
    }
    CHECK(node->left == NULL || number_of(node->left->value) >= number_of(node->value));
    CHECK(node->right == NULL || number_of(node->right->value) >= number_of(node->value));
    int left = check_part(node->left), right = check_part(node->right);
    CHECK(left >= right);
    CHECK_INT(node->way, right + 1);
    return right + 1;
}

static void check(const LeftistHeap *heap) {
    CHECK((1L << check_part(heap->root)) - 1 <= heap->size);
}

static void make(LeftistHeap *heap, const int *values, int n) {
    create(heap, compare_int);
    for (int i = 0; i < n; i++) {
        CHECK_INT(insert(heap, ELEMENT(values[i])), STATUS_OK);
    }
    check(heap);
}

/** Takes the first one out and returns its number, or -1 when the heap is empty. */
static int take(LeftistHeap *heap) {
    const void *first;
    const void *value;
    if (get_first(heap, &first) != STATUS_OK) {
        CHECK_INT(remove_first(heap, &value), STATUS_UNDERFLOW);
        return -1;
    }
    CHECK_INT(remove_first(heap, &value), STATUS_OK);
    CHECK_INT(number_of(first), number_of(value));
    return number_of(value);
}

static void takes_out(LeftistHeap *heap, const int *expected, int n) {
    for (int i = 0; i < n; i++) {
        CHECK_INT(take(heap), expected[i]);
        check(heap);
    }
    CHECK_INT(take(heap), -1);
    CHECK_INT(heap->size, 0);
}

static void the_smallest_comes_out_first_and_equal_ones_both(void) {
    LeftistHeap heap;
    make(&heap, (int[]) {5, 3, 8, 3, 1, 9, 1}, 7);
    takes_out(&heap, (int[]) {1, 1, 3, 3, 5, 8, 9}, 7);
    destroy(&heap);
}

static void merging_takes_everything_and_leaves_the_other_empty(void) {
    LeftistHeap heap, other;
    make(&heap, (int[]) {4, 1, 7}, 3);
    make(&other, (int[]) {5, 2}, 2);
    merge(&heap, &other);
    CHECK_INT(heap.size, 5);
    CHECK_INT(other.size, 0);
    CHECK_INT(take(&other), -1);
    insert(&other, ELEMENT(6));
    takes_out(&heap, (int[]) {1, 2, 4, 5, 7}, 5);
    CHECK_INT(take(&other), 6);
    destroy(&heap);
    destroy(&other);
}

static void merging_with_an_empty_heap_or_with_itself_changes_nothing(void) {
    LeftistHeap heap, empty;
    make(&heap, (int[]) {4, 1, 7}, 3);
    make(&empty, NULL, 0);
    merge(&heap, &empty);
    merge(&heap, &heap);
    CHECK_INT(heap.size, 3);
    merge(&empty, &heap);
    takes_out(&empty, (int[]) {1, 4, 7}, 3);
    destroy(&heap);
    destroy(&empty);
}

static void many_come_out_in_order_however_they_came_in(void) {
    LeftistHeap rising, falling;
    make(&rising, NULL, 0);
    make(&falling, NULL, 0);
    for (int i = 0; i < MANY; i++) {
        insert(&rising, ELEMENT(i));
        insert(&falling, ELEMENT(MANY - 1 - i));
    }
    for (int i = 0; i < MANY; i++) {
        CHECK_INT(take(&rising), i);
        CHECK_INT(take(&falling), i);
    }
    destroy(&rising);
    destroy(&falling);
}

static void two_heaps_agree_with_plain_tables_on_random_work(void) {
    static int count[2][VALUES];
    int size[2] = {0, 0};
    LeftistHeap heaps[2];
    make(&heaps[0], NULL, 0);
    make(&heaps[1], NULL, 0);
    srand(77);
    for (int i = 0; i < 20000; i++) {
        int k = rand() / 7 % 2, what = rand() % 100;
        if (what < 55) {
            int value = rand() % VALUES;
            CHECK_INT(insert(&heaps[k], ELEMENT(value)), STATUS_OK);
            count[k][value]++;
            size[k]++;
        } else if (what == 99) {
            merge(&heaps[k], &heaps[1 - k]);
            for (int value = 0; value < VALUES; value++) {
                count[k][value] += count[1 - k][value];
                count[1 - k][value] = 0;
            }
            size[k] += size[1 - k];
            size[1 - k] = 0;
        } else if (size[k] > 0) {
            int value = 0;
            while (count[k][value] == 0) {
                value++;
            }
            CHECK_INT(take(&heaps[k]), value);
            count[k][value]--;
            size[k]--;
        }
        CHECK_INT(heaps[0].size, size[0]);
        CHECK_INT(heaps[1].size, size[1]);
        if (i % 50 == 0) {
            check(&heaps[k]);
        }
    }
    destroy(&heaps[0]);
    destroy(&heaps[1]);
}

void run_tests(void) {
    for (int i = 0; i < MANY; i++) {
        NUMBER[i] = i;
    }
    RUN(the_smallest_comes_out_first_and_equal_ones_both);
    RUN(merging_takes_everything_and_leaves_the_other_empty);
    RUN(merging_with_an_empty_heap_or_with_itself_changes_nothing);
    RUN(many_come_out_in_order_however_they_came_in);
    RUN(two_heaps_agree_with_plain_tables_on_random_work);
}

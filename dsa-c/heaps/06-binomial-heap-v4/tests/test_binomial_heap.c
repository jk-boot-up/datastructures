/** Every behaviour the heap must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "binomial_heap.h"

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

/** Checks one tree: its size, its order, and that the trees below it are 1/2, 1/4, ... of its size. */
static void check_tree(const struct node *node) {
    int nodes = 1, half = node->size / 2;
    for (const struct node *below = node->below; below != NULL; below = below->next) {
        CHECK(number_of(below->value) >= number_of(node->value));
        CHECK_INT(below->size, half);
        check_tree(below);
        nodes += below->size;
        half /= 2;
    }
    CHECK_INT(nodes, node->size);
}

static void check(const BinomialHeap *heap) {
    int nodes = 0, before = 0;
    for (const struct node *top = heap->root; top != NULL; top = top->next) {
        CHECK(top->size > before);
        before = top->size;
        nodes += top->size;
        check_tree(top);
    }
    CHECK_INT(nodes, heap->size);
}

static void make(BinomialHeap *heap, const int *values, int n) {
    create(heap, compare_int);
    for (int i = 0; i < n; i++) {
        CHECK_INT(insert(heap, ELEMENT(values[i])), STATUS_OK);
    }
    check(heap);
}

/** Takes the first one out and returns its number, or -1 when the heap is empty. */
static int take(BinomialHeap *heap) {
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

static void takes_out(BinomialHeap *heap, const int *expected, int n) {
    for (int i = 0; i < n; i++) {
        CHECK_INT(take(heap), expected[i]);
        check(heap);
    }
    CHECK_INT(take(heap), -1);
    CHECK_INT(heap->size, 0);
}

static void the_smallest_comes_out_first_and_equal_ones_both(void) {
    BinomialHeap heap;
    make(&heap, (int[]) {5, 3, 8, 3, 1, 9, 1}, 7);
    takes_out(&heap, (int[]) {1, 1, 3, 3, 5, 8, 9}, 7);
    destroy(&heap);
}

static void merging_takes_everything_and_leaves_the_other_empty(void) {
    BinomialHeap heap, other;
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
    BinomialHeap heap, empty;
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
    BinomialHeap rising, falling;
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
    BinomialHeap heaps[2];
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

/** Every behaviour the heap must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "fibonacci_heap.h"

enum { MOST = 100000, STEPS = 20000 };
static int NUMBER[MOST];
#define ELEMENT(n) (&NUMBER[n])

static int number_of(const void *element) {
    return *(const int *) element;
}

static int compare_int(const void *a, const void *b) {
    return *(const int *) a - *(const int *) b;
}

/** Checks a ring and all that is below it, and returns the number of nodes. */
static int check_ring(const struct node *ring, const struct node *above) {
    int nodes = 0, in_ring = 0;
    const struct node *node = ring;
    do {
        in_ring++;
        CHECK(node->right->left == node);
        CHECK(node->above == above);
        CHECK(above == NULL || number_of(above->value) <= number_of(node->value));
        CHECK(above != NULL || !node->lost_one);
        CHECK((node->below == NULL) == (node->children == 0));
        int below = node->below == NULL ? 0 : check_ring(node->below, node);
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
    CHECK(above == NULL || above->children == in_ring);
    return nodes;
}

static void check(const FibonacciHeap *heap) {
    CHECK_INT(heap->first == NULL ? 0 : check_ring(heap->first, NULL), heap->size);
}

static struct node *put(FibonacciHeap *heap, int value) {
    struct node *node = NULL;
    CHECK_INT(insert(heap, ELEMENT(value), &node), STATUS_OK);
    return node;
}

static void make(FibonacciHeap *heap, const int *values, int n) {
    create(heap, compare_int);
    for (int i = 0; i < n; i++) {
        put(heap, values[i]);
    }
    check(heap);
}

/** Takes the first one out and returns its number, or -1 when the heap is empty. */
static int take(FibonacciHeap *heap) {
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

static void takes_out(FibonacciHeap *heap, const int *expected, int n) {
    for (int i = 0; i < n; i++) {
        CHECK_INT(take(heap), expected[i]);
        check(heap);
    }
    CHECK_INT(take(heap), -1);
    CHECK_INT(heap->size, 0);
}

static void the_smallest_comes_out_first_and_equal_ones_both(void) {
    FibonacciHeap heap;
    make(&heap, (int[]) {5, 3, 8, 3, 1, 9, 1}, 7);
    takes_out(&heap, (int[]) {1, 1, 3, 3, 5, 8, 9}, 7);
    destroy(&heap);
}

static void merging_takes_everything_and_leaves_the_other_empty(void) {
    FibonacciHeap heap, other;
    make(&heap, (int[]) {4, 1, 7}, 3);
    make(&other, (int[]) {5, 0}, 2);
    merge(&heap, &other);
    merge(&heap, &other);
    merge(&heap, &heap);
    check(&heap);
    CHECK_INT(take(&other), -1);
    merge(&other, &heap);
    takes_out(&other, (int[]) {0, 1, 4, 5, 7}, 5);
    destroy(&heap);
    destroy(&other);
}

static void a_value_can_only_become_smaller(void) {
    FibonacciHeap heap;
    make(&heap, (int[]) {5}, 1);
    struct node *node = put(&heap, 8);
    CHECK_INT(decrease(&heap, node, ELEMENT(9)), STATUS_NOT_SMALLER);
    CHECK_INT(decrease(&heap, node, ELEMENT(8)), STATUS_OK);
    CHECK_INT(number_of(heap.first->value), 5);
    CHECK_INT(decrease(&heap, node, ELEMENT(2)), STATUS_OK);
    CHECK(heap.first == node);
    takes_out(&heap, (int[]) {2, 5}, 2);
    destroy(&heap);
}

static void a_node_that_loses_two_is_taken_off_too(void) {
    FibonacciHeap heap;
    make(&heap, (int[]) {3, 12, 7, 15, 9}, 5);
    struct node *twenty = put(&heap, 20), *eleven = put(&heap, 11);
    put(&heap, 18);
    struct node *fourteen = put(&heap, 14);
    take(&heap);
    CHECK(twenty->above == eleven);
    CHECK(fourteen->above == eleven);
    decrease(&heap, twenty, ELEMENT(6));
    CHECK(eleven->lost_one);
    CHECK(eleven->above != NULL);
    decrease(&heap, fourteen, ELEMENT(5));
    CHECK(eleven->above == NULL);
    CHECK(!eleven->lost_one);
    takes_out(&heap, (int[]) {5, 6, 7, 9, 11, 12, 15, 18}, 8);
    destroy(&heap);
}

static void it_agrees_with_a_plain_list_on_random_work(void) {
    static struct node *in[STEPS];
    int size = 0;
    FibonacciHeap heap;
    make(&heap, NULL, 0);
    srand(78);
    for (int i = 0; i < STEPS; i++) {
        int what = rand() % 10;
        if (what < 4 || size == 0) {
            in[size++] = put(&heap, rand() % MOST);
        } else if (what < 8) {
            struct node *node = in[rand() % size];
            int now = number_of(node->value) - rand() % 20000;
            CHECK_INT(decrease(&heap, node, ELEMENT(now < 0 ? 0 : now)), STATUS_OK);
        } else {
            int place = -1, value = number_of(heap.first->value);
            for (int k = 0; k < size; k++) {
                CHECK(value <= number_of(in[k]->value));
                place = in[k] == heap.first ? k : place;
            }
            CHECK(place >= 0);
            in[place] = in[--size];
            CHECK_INT(take(&heap), value);
        }
        CHECK_INT(heap.size, size);
        if (i % 50 == 0) {
            check(&heap);
        }
    }
    destroy(&heap);
}

void run_tests(void) {
    for (int i = 0; i < MOST; i++) {
        NUMBER[i] = i;
    }
    RUN(the_smallest_comes_out_first_and_equal_ones_both);
    RUN(merging_takes_everything_and_leaves_the_other_empty);
    RUN(a_value_can_only_become_smaller);
    RUN(a_node_that_loses_two_is_taken_off_too);
    RUN(it_agrees_with_a_plain_list_on_random_work);
}

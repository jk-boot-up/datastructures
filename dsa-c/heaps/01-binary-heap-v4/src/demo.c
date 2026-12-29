/** Follows a hospital's emergency department, where the most urgent patient is always seen first. */
#include <stdio.h>

#include "binary_heap.h"
#include "costs.h"
#include "mixed.h"

/** A patient and how urgent the case is: a type of our own, ordered by the urgency, where 1 is the most urgent. */
typedef struct {
    const char *name;
    int urgency;
} Patient;

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

static int compare_patients(const void *a, const void *b) {
    return compare_int(&((const Patient *) a)->urgency, &((const Patient *) b)->urgency);
}

/* The heap keeps addresses, so the demo's numbers live here: the address of NUMBER[n] stands for n. */
static int NUMBER[1001];
#define ELEMENT(n) (&NUMBER[n])

static int number_of(const void *element) {
    return *(const int *) element;
}

static void open_department(BinaryHeap *heap) {
    create(heap, compare_int);
}

/** The rows of the tree, with a stroke between two rows. */
static void show(const BinaryHeap *heap) {
    for (int i = 0; i < heap->size; i++) {
        int new_row = (i & (i + 1)) == 0;       /* places 1, 3, 7, 15 ... begin a row */
        printf("%s%d", i == 0 ? "" : new_row ? " / " : " ", number_of(heap->arr[i]));
    }
    printf("\n");
}

/** The row of a place, counted from 0 at the front: so many moves lead from there to the front. */
static int row(int place) {
    int rows = 0;
    while (place > 0) {
        place = (place - 1) / 2;
        rows++;
    }
    return rows;
}

static int place_of(const BinaryHeap *heap, int urgency) {
    int place = 0;
    while (number_of(heap->arr[place]) != urgency) {
        place++;
    }
    return place;
}

/** Puts a patient in who has a number of their own. The moves are the rows between the end and where they are now. */
static int moves_to_insert(BinaryHeap *heap, int urgency) {
    insert(heap, ELEMENT(urgency));
    return row(heap->size - 1) - row(place_of(heap, urgency));
}

/** Calls the first one in. The moves are the rows that the last one has sunk from the front. */
static int moves_to_remove(BinaryHeap *heap) {
    int last = number_of(heap->arr[heap->size - 1]);
    const void *first;
    remove_first(heap, &first);
    return heap->size == 0 ? 0 : row(place_of(heap, last));
}

int main(void) {
    enum { N = 1000 };
    for (int i = 0; i <= N; i++) {
        NUMBER[i] = i;
    }
    printf("Who is seen next?\n");
    printf("  in an emergency department, every patient gets a number: 1 is the most urgent, 9 can wait\n");
    printf("  in order of arrival, somebody with a 1 might sit behind ten with a 9\n");
    printf("  in a list kept in order, every new patient pushes others along, and in a big one that is slow\n");

    printf("\nOnly the front has to be right\n");
    static const int ARRIVED[] = {5, 3, 8, 6, 4, 7};
    BinaryHeap heap;
    open_department(&heap);
    for (int i = 0; i < 6; i++) {
        insert(&heap, ELEMENT(ARRIVED[i]));
    }
    printf("  nobody asks who is fifth; only who is first has to be known, so a little order is enough\n");
    printf("  the rule: nobody is more urgent than the one just above\n");
    printf("  5, 3, 8, 6, 4, 7 have arrived, row by row: ");
    show(&heap);

    printf("\nA tree without pointers\n");
    printf("  every row is full before the next begins, so the rows fit in an array without gaps: ");
    for (int i = 0; i < heap.size; i++) {
        printf("%s%d", i == 0 ? "[" : ", ", number_of(heap.arr[i]));
    }
    printf("]\n");
    printf("  above place i is place (i - 1) / 2, and below it are places 2i + 1 and 2i + 2\n");
    printf("  the %d is at place 4, so above it is place 1, the %d\n", number_of(heap.arr[4]), number_of(heap.arr[1]));

    printf("\nSomebody very urgent\n");
    int moves = moves_to_insert(&heap, 1);
    printf("  a 1 comes in at the end, below the 7, and climbs while it is more urgent than the one above\n");
    printf("  after %d moves it is at the front: ", moves);
    show(&heap);

    printf("\nThe first is called in\n");
    const void *first;
    get_first(&heap, &first);
    printf("  %d leaves, and the last one, 7, takes the empty place at the front\n", number_of(first));
    moves = moves_to_remove(&heap);
    printf("  there it sinks, always changing places with the more urgent of the two below: %d move\n", moves);
    printf("  ");
    show(&heap);
    printf("  called in one after another: ");
    const char *comma = "";
    while (remove_first(&heap, &first) == STATUS_OK) {
        printf("%s%d", comma, number_of(first));
        comma = ", ";
    }
    printf("\n  and once more: %s\n", remove_first(&heap, &first) == STATUS_UNDERFLOW ? "underflow" : "ok");
    destroy(&heap);

    printf("\nA whole bus at once\n");
    const void *const bus[] = {ELEMENT(9), ELEMENT(5), ELEMENT(7), ELEMENT(2), ELEMENT(6), ELEMENT(1), ELEMENT(4)};
    create_from(&heap, bus, 7, compare_int);
    printf("  seven people from one accident, as they come: 9 / 5 7 / 2 6 1 4\n");
    printf("  the lowest row is left as it is, and everybody above it sinks to the right place, from the last to the first\n");
    printf("  ");
    show(&heap);
    destroy(&heap);

    printf("\nAny element with an order\n");
    static const Patient PATIENTS[] = {{"Ann", 6}, {"Ben", 2}, {"Cat", 4}};
    BinaryHeap patients;
    create(&patients, compare_patients);
    for (int i = 0; i < 3; i++) {
        insert(&patients, &PATIENTS[i]);
    }
    printf("  a heap of structs, ordered by urgency: ");
    comma = "";
    while (remove_first(&patients, &first) == STATUS_OK) {
        const Patient *patient = first;
        printf("%s%s %d", comma, patient->name, patient->urgency);
        comma = ", then ";
    }
    printf("\n");
    destroy(&patients);

    printf("\nGood days and bad days\n");
    static int order[N];
    static long moved[N];
    mixed_order(order, N);
    BinaryHeap mixed, falling;
    open_department(&mixed);
    open_department(&falling);
    for (int i = 0; i < N; i++) {
        moved[i] = moves_to_insert(&mixed, order[i]);
    }
    print_costs("1,000 patients in a mixed order, each put in", moved, N, "moves");
    for (int i = 0; i < N; i++) {
        moved[i] = moves_to_remove(&mixed);
    }
    print_costs("and each called in", moved, N, "moves");
    long one_by_one = 0, together = 0;
    for (int i = 0; i < N; i++) {
        one_by_one += moves_to_insert(&falling, N - i);
        for (int below = 2 * i + 1; below < N; below = 2 * below + 1) {
            together++;                         /* the rows below this place, so the most it can sink */
        }
    }
    printf("  1,000 who each are more urgent than all before: %ld,%03ld moves one by one, and never more than %ld all at once\n",
           one_by_one / 1000, one_by_one % 1000, together);
    printf("  first: O(1); insert: O(1) on average, O(log n) at worst; remove_first: O(log n); all at once: O(n)\n");
    printf("  finding any other patient: O(n), because only the front is in order\n");
    printf("  call stack: one call for each row, 10 deep at most for 1,000 patients\n");
    printf("  space: O(n), one array and no pointers\n");
    printf("  already in C: nothing in the standard library\n");
    destroy(&mixed);
    destroy(&falling);
    return 0;
}

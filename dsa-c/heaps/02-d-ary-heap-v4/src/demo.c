/** Follows a big emergency department, where a heap with more ways down has fewer rows to climb. */
#include <stdio.h>

#include "costs.h"
#include "d_ary_heap.h"
#include "mixed.h"

/** What one patient costs who comes in or is called in. */
typedef struct {
    int moves;
    int comparisons;
} Work;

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

static void open_department(DAryHeap *heap, int ways) {
    create(heap, ways, compare_int);
}

/** The rows of the tree, with a stroke between two rows. */
static void show(const DAryHeap *heap) {
    int new_row = 1;                            /* with 4 ways down, the places 1, 5, 21 ... begin a row */
    for (int i = 0; i < heap->size; i++) {
        printf("%s%d", i == 0 ? "" : i == new_row ? " / " : " ", number_of(heap->arr[i]));
        new_row = i == new_row ? heap->ways * i + 1 : new_row;
    }
    printf("\n");
}

static int place_of(const DAryHeap *heap, int urgency) {
    int place = 0;
    while (number_of(heap->arr[place]) != urgency) {
        place++;
    }
    return place;
}

/** Puts a patient in who has a number of their own. The work is seen from where they are now. */
static Work put_in(DAryHeap *heap, int urgency) {
    insert(heap, ELEMENT(urgency));
    int now = place_of(heap, urgency), moves = 0;
    for (int place = heap->size - 1; place != now; place = (place - 1) / heap->ways) {
        moves++;
    }
    return (Work) {moves, moves + (now > 0)};   /* one comparison for each move, and one more that ends the way */
}

/** Calls the first one in. The work is seen from where the last one is now: in each row, all those below are compared. */
static Work call_in(DAryHeap *heap) {
    int last = number_of(heap->arr[heap->size - 1]);
    const void *first;
    remove_first(heap, &first);
    Work work = {0, 0};
    if (heap->size == 0) {
        return work;
    }
    for (int place = place_of(heap, last);; place = (place - 1) / heap->ways) {
        int below = heap->size - (heap->ways * place + 1);
        work.comparisons += below < 0 ? 0 : below < heap->ways ? below : heap->ways;
        if (place == 0) {
            return work;
        }
        work.moves++;
    }
}

static int rows(int ways, int n) {
    int rows = 0;
    for (long full = 0, row = 1; full < n; row *= ways) {
        full += row;
        rows++;
    }
    return rows;
}

static void print_number(long number) {
    if (number >= 1000) {
        printf("%ld,%03ld", number / 1000, number % 1000);
    } else {
        printf("%ld", number);
    }
}

int main(void) {
    enum { N = 1000 };
    for (int i = 0; i <= N; i++) {
        NUMBER[i] = i;
    }
    printf("A long way up\n");
    printf("  in a binary heap two patients are below each one, so a million patients make %d rows\n", rows(2, 1000000));
    printf("  somebody very urgent, who comes in at the end, has to climb them all\n");

    printf("\nFour below each, instead of two\n");
    static const int ARRIVED[] = {5, 3, 8, 6, 4, 7, 9, 2, 6};
    DAryHeap heap;
    open_department(&heap, 4);
    for (int i = 0; i < 9; i++) {
        insert(&heap, ELEMENT(ARRIVED[i]));
    }
    printf("  nobody is more urgent than the one above, as before, but now four are below each\n");
    printf("  5, 3, 8, 6, 4, 7, 9, 2, 6 have arrived, row by row: ");
    show(&heap);
    printf("  a million patients make %d rows\n", rows(4, 1000000));
    printf("  above place i is place (i - 1) / 4, and below it are places 4i + 1 to 4i + 4\n");

    printf("\nSomebody very urgent\n");
    Work work = put_in(&heap, 1);
    printf("  a 1 comes in at the end and climbs: %d moves, %d comparisons\n  ", work.moves, work.comparisons);
    show(&heap);
    printf("  only the one above is asked, so more ways down make climbing cheaper\n");

    printf("\nThe first is called in\n");
    const void *first;
    get_first(&heap, &first);
    printf("  %d leaves, and the last one takes the empty place and sinks\n", number_of(first));
    work = call_in(&heap);
    printf("  in each row, the most urgent of the four below has to be found first: %d move, %d comparisons\n  ", work.moves, work.comparisons);
    show(&heap);
    destroy(&heap);

    printf("\nHow many ways are best?\n");
    static const int WAYS[] = {2, 3, 4, 8, 16};
    static int order[N];
    static long moved[N];
    mixed_order(order, N);
    printf("  1,000 patients in a mixed order:\n");
    for (int w = 0; w < 5; w++) {
        DAryHeap trial;
        long in = 0, out = 0;
        open_department(&trial, WAYS[w]);
        for (int i = 0; i < N; i++) {
            in += put_in(&trial, order[i]).comparisons;
        }
        while (trial.size > 0) {
            out += call_in(&trial).comparisons;
        }
        printf("  %d ways down: %d rows, ", WAYS[w], rows(WAYS[w], N));
        print_number(in);
        printf(" comparisons to put all in, ");
        print_number(out);
        printf(" to call all in\n");
        destroy(&trial);
    }
    printf("  many more come in than are called: take more ways; as many: three or four are a good choice\n");

    printf("\nAny element with an order\n");
    static const Patient PATIENTS[] = {{"Ann", 6}, {"Ben", 2}, {"Cat", 4}};
    DAryHeap patients;
    create(&patients, 4, compare_patients);
    for (int i = 0; i < 3; i++) {
        insert(&patients, &PATIENTS[i]);
    }
    printf("  a heap of structs, ordered by urgency: ");
    const char *comma = "";
    while (remove_first(&patients, &first) == STATUS_OK) {
        const Patient *patient = first;
        printf("%s%s %d", comma, patient->name, patient->urgency);
        comma = ", then ";
    }
    printf("\n");
    destroy(&patients);

    printf("\nGood days and bad days\n");
    DAryHeap four;
    open_department(&four, 4);
    for (int i = 0; i < N; i++) {
        moved[i] = put_in(&four, order[i]).moves;
    }
    print_costs("four ways, 1,000 patients in a mixed order, each put in", moved, N, "moves");
    for (int i = 0; i < N; i++) {
        moved[i] = call_in(&four).moves;
    }
    print_costs("and each called in", moved, N, "moves");
    printf("  first: O(1); insert, with d ways: O(1) on average, O(log n / log d) at worst\n");
    printf("  remove_first: O(d x log n / log d), since d patients are compared in each row\n");
    printf("  call stack: one call for each row, %d deep at most for 1,000 patients\n", rows(4, N));
    printf("  space: O(n), one array and no pointers\n");
    printf("  the four below a place lie side by side in memory, which a real computer reads quickly\n");
    printf("  already in C: nothing in the standard library\n");
    destroy(&four);
    return 0;
}

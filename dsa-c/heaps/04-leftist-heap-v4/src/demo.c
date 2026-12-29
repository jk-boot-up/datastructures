/** Follows two hospitals whose waiting lists become one. */
#include <stdio.h>

#include "costs.h"
#include "leftist_heap.h"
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

/* The heap keeps addresses, so the numbers live here: the address of NUMBER[n] stands for n. */
static int NUMBER[2000];
#define ELEMENT(n) (&NUMBER[n])

static int number_of(const void *element) {
    return *(const int *) element;
}

static void fill(LeftistHeap *heap, const int *urgencies, int n) {
    create(heap, compare_int);
    for (int i = 0; i < n; i++) {
        insert(heap, ELEMENT(urgencies[i]));
    }
}

/** Writes each part of the tree in brackets, (left urgency right). */
static void shape(const struct node *node) {
    if (node == NULL) {
        printf("-");
    } else if (node->left == NULL && node->right == NULL) {
        printf("%d", number_of(node->value));
    } else {
        printf("(");
        shape(node->left);
        printf(" %d ", number_of(node->value));
        shape(node->right);
        printf(")");
    }
}

/** The comparisons it takes to merge two parts: one for each step along their right sides, until one side ends. */
static int comparisons(const struct node *one, const struct node *two) {
    int n = 0;
    for (; one != NULL && two != NULL; n++) {
        if (number_of(two->value) < number_of(one->value)) {
            two = two->right;
        } else {
            one = one->right;
        }
    }
    return n;
}

static int put_in(LeftistHeap *heap, int urgency) {
    struct node fresh = {ELEMENT(urgency), 1, NULL, NULL};
    int n = comparisons(heap->root, &fresh);
    insert(heap, ELEMENT(urgency));
    return n;
}

int main(void) {
    enum { N = 1000 };
    for (int i = 0; i < 2 * N; i++) {
        NUMBER[i] = i;
    }
    printf("One of two hospitals closes\n");
    printf("  two hospitals call in the most urgent patient first, 1 before 9, and tonight one of them closes\n");
    printf("  all its patients move to the other one, and there must be one waiting list\n");
    printf("  a heap in an array would let them in one by one, and for 1,000 patients that is 1,000 insertions\n");

    printf("\nA heap with pointers\n");
    LeftistHeap north, south;
    fill(&north, (int[]) {4, 7, 5, 9}, 4);
    fill(&south, (int[]) {3, 8, 6}, 3);
    printf("  North, as (left urgency right): ");
    shape(north.root);
    printf("\n  South: ");
    shape(south.root);
    printf("\n  nobody is more urgent than the one above, as in every heap\n");

    printf("\nOne side is always short\n");
    printf("  the rule: an empty place is never nearer on the left than on the right\n");
    printf("  so whoever always goes right is soon at the end: with 1,000,000 patients, after 19 at most\n");

    printf("\nThe two lists are merged\n");
    printf("  only the two right sides are walked, and the more urgent one goes above: %d comparisons\n  ", comparisons(north.root, south.root));
    merge(&north, &south);
    shape(north.root);
    printf("\n  on the way back, where the right side has become the longer one, the two sides change places\n");

    printf("\nEverything is a merge\n");
    const void *first;
    printf("  a new patient with a 2 is a heap of one, and is merged: %d comparison, ", put_in(&north, 2));
    shape(north.root);
    int needed = comparisons(north.root->left, north.root->right);
    remove_first(&north, &first);
    printf("\n  %d is called in, and the two parts below are merged: %d comparisons, ", number_of(first), needed);
    shape(north.root);
    printf("\n  called in one after another: ");
    for (const char *comma = ""; remove_first(&north, &first) == STATUS_OK; comma = ", ") {
        printf("%s%d", comma, number_of(first));
    }
    printf("\n");
    destroy(&north);
    destroy(&south);

    printf("\nAny element with an order\n");
    static const Patient ANN = {"Ann", 6}, BEN = {"Ben", 4}, CAT = {"Cat", 2};
    LeftistHeap one, two;
    create(&one, compare_patients);
    create(&two, compare_patients);
    insert(&one, &ANN);
    insert(&one, &BEN);
    insert(&two, &CAT);
    merge(&one, &two);
    printf("  a heap of structs, merged from two: ");
    for (const char *comma = ""; remove_first(&one, &first) == STATUS_OK; comma = ", then ") {
        const Patient *patient = first;
        printf("%s%s %d", comma, patient->name, patient->urgency);
    }
    printf("\n");
    destroy(&one);
    destroy(&two);

    printf("\nGood days and bad days\n");
    static int order[2 * N];
    static long costs[2 * N];
    mixed_order(order, 2 * N);
    LeftistHeap a, b;
    fill(&a, NULL, 0);
    fill(&b, order + N, N);
    for (int i = 0; i < N; i++) {
        costs[i] = put_in(&a, order[i]);
    }
    print_costs("1,000 patients in a mixed order, each put in", costs, N, "comparisons");
    printf("  two lists of 1,000 merged: %d comparisons, instead of 1,000 insertions\n", comparisons(a.root, b.root));
    merge(&a, &b);
    long deepest = 0;
    for (int i = 0; i < 2 * N; i++) {
        costs[i] = comparisons(a.root->left, a.root->right);
        deepest = costs[i] + 1 > deepest ? costs[i] + 1 : deepest;
        remove_first(&a, &first);
    }
    print_costs("the 2,000 called in, one after another", costs, 2 * N, "comparisons");
    printf("  first: O(1); merge, insert and remove_first: O(log n) at worst, whatever the order of arrival\n");
    printf("  call stack: one call for each step along the right sides, %ld deep at most here, so it cannot overflow\n", deepest);
    printf("  space: O(n), two pointers and one number for each patient, where a heap in an array needs neither\n");
    printf("  already in C: nothing\n");
    destroy(&a);
    destroy(&b);
    return 0;
}

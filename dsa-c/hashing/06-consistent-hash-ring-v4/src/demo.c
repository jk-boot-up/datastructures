/** Follows a library that shares its books among its branches, on the day a new branch opens. */
#include <stdio.h>
#include <string.h>

#include "costs.h"
#include "hash_ring.h"

enum { BOOKS = 1000 };
static char book[BOOKS][12];

/** A library branch: a node type of our own. Its hash and comparison use only the name, which never changes. */
typedef struct {
    const char *name;
    int shelves;
} Branch;

static const Branch NORTH = {"North", 50}, EAST = {"East", 80}, WEST = {"West", 40}, SOUTH = {"South", 60};
#define BRANCH(b) (&(b))

static uint32_t hash_branch(const void *branch) {
    return hash_string(((const Branch *) branch)->name);
}

static int equal_branches(const void *a, const void *b) {
    return strcmp(((const Branch *) a)->name, ((const Branch *) b)->name) == 0;
}

static uint32_t hash_int(const void *n) {
    return (uint32_t) *(const int *) n;
}

static int equal_ints(const void *a, const void *b) {
    return *(const int *) a == *(const int *) b;
}

static const char *name_of(const void *branch) {
    return ((const Branch *) branch)->name;
}

static void open_branches(HashRing *ring, int points_per_node) {
    create(ring, points_per_node, hash_branch, equal_branches, hash_string);
    add_node(ring, BRANCH(NORTH));
    add_node(ring, BRANCH(EAST));
    add_node(ring, BRANCH(WEST));
}

static const char *branch_for(const HashRing *ring, const char *title) {
    const void *branch;
    return node_for(ring, title, &branch) == STATUS_OK ? name_of(branch) : "nowhere";
}

/** Notes which branch has each of the 1,000 books. */
static void owners(const HashRing *ring, const char *owner[]) {
    for (int i = 0; i < BOOKS; i++) {
        owner[i] = branch_for(ring, book[i]);
    }
}

static void shares(const char *owner[], const char *names[], int n) {
    for (int b = 0; b < n; b++) {
        int books = 0;
        for (int i = 0; i < BOOKS; i++) {
            books += strcmp(owner[i], names[b]) == 0;
        }
        printf("%s%s %d", b > 0 ? ", " : "", names[b], books);
    }
}

static int moved(const char *before[], const char *after[]) {
    int n = 0;
    for (int i = 0; i < BOOKS; i++) {
        n += strcmp(before[i], after[i]) != 0;
    }
    return n;
}

static int degrees(uint32_t position) {
    return (int) (((uint64_t) position * 360) >> 32);
}

/** Repeats the binary search from outside, and counts the points it is compared with. */
static int comparisons(const HashRing *ring, uint32_t position) {
    int low = 0, high = ring->size, n = 0;
    while (low < high) {
        int mid = low + (high - low) / 2;
        n++;
        if (ring->points[mid].position < position) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return n;
}

int main(void) {
    static const char *before[BOOKS], *after[BOOKS], *last[BOOKS];
    const char *three[] = {"North", "East", "West"}, *four[] = {"North", "East", "West", "South"};
    const char *left[] = {"North", "West", "South"}, *titles[] = {"Emma", "Persuasion", "Dubliners"};
    int by_remainder = 0;
    for (int i = 0; i < BOOKS; i++) {
        snprintf(book[i], sizeof book[i], "book %d", i);
        uint32_t position = position_of(hash_string(book[i]));
        by_remainder += position % 3 != position % 4;
    }
    printf("One branch more, and every book moves\n");
    printf("  1,000 books among 3 branches: the title's hash, divided by 3, and the remainder names the branch\n");
    printf("  a fourth branch opens, so now it is divided by 4, and %d of the 1,000 books have to move\n", by_remainder);

    printf("\nBranches and books on one circle\n");
    HashRing small, ring;
    open_branches(&small, 1);
    open_branches(&ring, 100);
    for (int i = 0; i < small.size; i++) {
        printf("  %s is at %d degrees\n", name_of(small.points[i].node), degrees(small.points[i].position));
    }
    for (int i = 0; i < 3; i++) {
        printf("  %s is at %d degrees, and goes round to %s\n", titles[i], degrees(position_of(hash_string(titles[i]))),
               branch_for(&small, titles[i]));
    }

    printf("\nFair shares\n");
    owners(&small, before);
    printf("  with 1 point each: ");
    shares(before, three, 3);
    printf(" books, because the gaps are not equal\n");
    owners(&ring, before);
    printf("  with 100 points each: ");
    shares(before, three, 3);
    printf(", because many gaps even out\n");
    destroy(&small);

    printf("\nThe fourth branch opens\n");
    add_node(&ring, BRANCH(SOUTH));
    owners(&ring, after);
    printf("  ");
    shares(after, four, 4);
    printf("\n  %d books move, all of them to South; every other book stays where it was\n", moved(before, after));

    printf("\nA branch closes\n");
    remove_node(&ring, BRANCH(EAST));
    owners(&ring, last);
    printf("  ");
    shares(last, left, 3);
    printf("\n  %d books move: exactly the ones East had\n", moved(after, last));

    printf("\nAny node, any key\n");
    static const int MACHINE[] = {1, 2};
    const int customer = 5001;
    const void *machine = NULL;
    HashRing machines;
    create(&machines, 100, hash_int, equal_ints, hash_int);
    add_node(&machines, &MACHINE[0]);
    add_node(&machines, &MACHINE[1]);
    node_for(&machines, &customer, &machine);
    printf("  whole numbers for both, from a customer to a machine: customer 5001 is on machine %d\n", *(const int *) machine);
    printf("  a branch is found by its name alone, so changing its shelves does not move its books\n");
    destroy(&machines);

    printf("\nGood days and bad days\n");
    static long costs[BOOKS];
    for (int i = 0; i < BOOKS; i++) {
        costs[i] = comparisons(&ring, position_of(hash_string(book[i])));
    }
    printf("  the ring has %d points\n", ring.size);
    print_costs("finding a book's branch", costs, BOOKS, "comparisons");
    printf("  that is O(log p) for p points, in the best, average and worst case alike\n");
    printf("  call stack: one call for each comparison and one more to stop, because every call halves what is left\n");
    printf("  opening or closing one of n branches moves about 1 book in n; with remainders it moves nearly all\n");
    printf("  space: O(p); more points mean fairer shares and a bigger array\n");
    printf("  already in C: nothing\n");
    destroy(&ring);
    return 0;
}

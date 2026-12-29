/** Follows eight islands that get more and more bridges. */
#include <stdio.h>

#include "costs.h"
#include "disjoint_set.h"

enum { ASH, BAY, COVE, DALE, ELM, FERN, GLEN, HILL, ISLANDS };

/** An island: a type of our own. */
typedef struct {
    const char *name;
    int beaches;
} Island;

/** Writes an island with the ones right below it in brackets. */
static void shape(const DisjointSet *sea, int top) {
    const char *name = sea->elements[top];
    printf("%s", name);
    int open = 0;
    for (int i = 0; i < sea->size; i++) {
        if (i != top && sea->above[i] == top) {
            printf("%c", open ? ' ' : '(');
            open = 1;
            shape(sea, i);
        }
    }
    printf("%s", open ? ")" : "");
}

static void show(const char *label, const DisjointSet *sea) {
    printf("  %s", label);
    const char *stroke = "";
    for (int i = 0; i < sea->size; i++) {
        if (sea->above[i] == i) {
            printf("%s", stroke);
            shape(sea, i);
            stroke = " | ";
        }
    }
    printf("\n");
}

/** The steps from an element to its top, before a search makes the way shorter. */
static int steps_up(const DisjointSet *sea, int number) {
    int steps = 0;
    for (; sea->above[number] != number; number = sea->above[number]) {
        steps++;
    }
    return steps;
}

static int open_sea(DisjointSet *sea) {
    static const char *const NAMES[ISLANDS] = {"Ash", "Bay", "Cove", "Dale", "Elm", "Fern", "Glen", "Hill"};
    if (create(sea, ISLANDS) != STATUS_OK) {
        return 0;
    }
    for (int i = 0; i < ISLANDS; i++) {
        add(sea, NAMES[i]);
    }
    return 1;
}

int main(void) {
    printf("Eight islands without a bridge\n");
    DisjointSet sea, other;
    if (!open_sea(&sea) || !open_sea(&other)) {
        return 1;
    }
    show("each island is a group of its own: ", &sea);

    printf("\nBridges are built\n");
    join(&sea, ASH, BAY);
    show("Ash and Bay get a bridge, and Bay goes below Ash, as top(those below): ", &sea);
    join(&sea, COVE, DALE);
    join(&sea, ASH, COVE);
    show("Cove and Dale, then Ash and Cove: ", &sea);
    printf("  only the tops are connected, so for two large groups it is still one step\n");

    printf("\nCan I walk there\n");
    printf("  from Bay to Dale? go up from both: Ash and Ash, so %s\n", connected(&sea, BAY, DALE) ? "yes" : "no");
    show("Dale stood below Cove, and now it points straight at Ash: ", &sea);
    printf("  from Bay to Elm? go up from both: Ash and Elm, so %s\n", connected(&sea, BAY, ELM) ? "yes" : "no");

    printf("\nThe smaller group goes below\n");
    printf("  a bridge from Elm to Bay: Elm is alone, and the other group has %d, so Elm goes below Ash\n", members_of(&sea, BAY));
    join(&sea, ELM, BAY);
    show("", &sea);
    printf("  so nobody gets further from the top, except those in the smaller group\n");
    destroy(&sea);

    printf("\nThe way gets shorter\n");
    static const int BRIDGES[7][2] = {{ASH, BAY}, {COVE, DALE}, {ASH, COVE}, {ELM, FERN}, {GLEN, HILL}, {ELM, GLEN}, {ASH, ELM}};
    for (int i = 0; i < 7; i++) {
        join(&other, BRIDGES[i][0], BRIDGES[i][1]);
    }
    show("the same islands, but all bridges were built between groups of the same size: ", &other);
    printf("  from Hill to the top it is %d steps, over Glen and Elm to Ash\n", steps_up(&other, HILL));
    find_top(&other, HILL);
    show("and now all three point straight at the top: ", &other);
    printf("  the next time, it is %d step\n", steps_up(&other, HILL));
    destroy(&other);

    printf("\nAny type of element\n");
    static const Island SMALL_ASH = {"Ash", 3}, SMALL_BAY = {"Bay", 7};
    DisjointSet islands;
    if (create(&islands, 2) != STATUS_OK) {
        return 1;
    }
    add(&islands, &SMALL_ASH);
    add(&islands, &SMALL_BAY);
    join(&islands, 0, 1);
    const Island *one = islands.elements[1], *top = islands.elements[find_top(&islands, 1)];
    printf("  a set of structs: the top of %s (%d beaches) is %s (%d beaches)\n", one->name, one->beaches, top->name, top->beaches);
    destroy(&islands);

    printf("\nGood days and bad days\n");
    enum { N = 1024 };
    static long costs[N];
    DisjointSet many;
    if (create(&many, N) != STATUS_OK) {
        return 1;
    }
    for (int i = 0; i < N; i++) {
        add(&many, "island");
    }
    for (int half = 1; half < N; half *= 2) {
        for (int i = 0; i < N; i += 2 * half) {
            join(&many, i, i + half);
        }
    }
    printf("  1,024 islands, always joined in groups of the same size, which is the worst that can happen\n");
    for (int round = 1; round <= 2; round++) {
        long deepest = 0;
        for (int i = 0; i < N; i++) {
            costs[i] = steps_up(&many, N - 1 - i);
            find_top(&many, N - 1 - i);
            deepest = costs[i] + 1 > deepest ? costs[i] + 1 : deepest;
        }
        print_costs(round == 1 ? "each island looks for its top" : "and once more", costs, N, "steps up");
        if (round == 1) {
            printf("  call stack: one call for each step and one for the top, %ld deep at most, so it cannot overflow\n", deepest);
        }
    }
    destroy(&many);
    printf("  find_top, connected and join: average almost O(1) over many, worst O(log n) for a single one\n");
    printf("  without the two rules, the islands could stand in one long line, and then it would be O(n)\n");
    printf("  space: O(n), two numbers for each island\n");
    printf("  what it cannot do: take a bridge away again\n");
    printf("  already in C: nothing\n");
    return 0;
}

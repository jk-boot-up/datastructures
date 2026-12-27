/** Follows a train line whose express trains skip most stations, and what that does for a search. */
#include <stdio.h>
#include <string.h>

#include "child.h"
#include "costs.h"
#include "skip_list.h"

static const int KM[] = {3, 8, 12, 17, 21, 26, 30, 35, 39, 44, 48, 53, 57, 62, 66, 71};
/** A station on the line: a type of our own, to show that the values can be any type. */
typedef struct {
    const char *name;
    int platforms;
} Station;

static const Station STATIONS[] = {{"Ashford", 2}, {"Bexley", 2}, {"Carlton", 4}, {"Denby", 2}, {"Elstow", 1},
    {"Farley", 2}, {"Garston", 2}, {"Hailey", 6}, {"Ickford", 1}, {"Jarrow", 2}, {"Kelby", 2}, {"Lydd", 4},
    {"Marden", 2}, {"Norley", 2}, {"Oakley", 1}, {"Pinner", 8}};
static const Station QUARRY = {"Quarry", 1};

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

static int compare_name(const void *a, const void *b) {
    return strcmp(a, b);
}

static const char *name_of(const void *station) {
    return ((const Station *) station)->name;
}

static int km_of(const struct node *node) {
    return *(const int *) node->key;
}

/** Fills the line with a regular pattern: every 2nd station on level 2, every 4th on 3, every 8th on 4; or none. */
static void open_stations(SkipList *line, int express) {
    create(line, 2026, compare_int);
    for (int i = 0; i < 16; i++) {
        int levels = 1;
        for (int every = 2; express && every <= 8 && (i + 1) % every == 0; every *= 2) {
            levels++;
        }
        insert(line, &KM[i], &STATIONS[i], levels);
    }
}

/** Follows the same path as find, from outside, and counts the stations stepped on. */
static int steps_to(const SkipList *line, int km) {
    const struct node *x = line->head;
    int steps = 1;                          /* the last look, on the bottom level */
    for (int i = line->level - 1; i >= 0; i--) {
        for (; x->forward[i] != NULL && km_of(x->forward[i]) < km; x = x->forward[i]) {
            steps++;
        }
    }
    return steps;
}

static int pointers(const SkipList *line) {
    int n = 0;
    for (const struct node *x = line->head->forward[0]; x != NULL; x = x->forward[0]) {
        n += x->levels;
    }
    return n;
}

/** With an unlucky coin every station is on one level, and the search needs one call for each. */
static void search_a_million(void) {
    enum { MILLION = 1000000 };
    static int km[MILLION + 1];
    SkipList line;
    const void *value;
    create(&line, 0, compare_int);
    for (int i = MILLION; i > 0; i--) {
        km[i] = i;
        insert(&line, &km[i], &STATIONS[0], 1);
    }
    find(&line, &km[MILLION], &value);
    destroy(&line);
}

int main(void) {
    const void *found;
    const int marden = 57, nowhere = 60, hailey = 35, quarry = 50;

    printf("A train that stops everywhere\n");
    SkipList stopping;
    open_stations(&stopping, 0);
    find(&stopping, &marden, &found);
    printf("  %d stations in order of kilometre, in one sorted linked list\n", stopping.size);
    printf("  find Marden, km 57: %s after %d steps, one station at a time\n", name_of(found), steps_to(&stopping, marden));
    printf("  binary search cannot help: a linked list has no middle to jump to\n");
    destroy(&stopping);

    printf("\nExpress lines above it\n");
    SkipList line;
    open_stations(&line, 1);
    for (int i = line.level - 1; i >= 0; i--) {
        printf("  level %d:", i + 1);
        for (const struct node *x = line.head->forward[i]; x != NULL; x = x->forward[i]) {
            printf(" %s", name_of(x->value));
        }
        printf("\n");
    }
    printf("  %d forward pointers for %d stations, instead of 16\n", pointers(&line), line.size);

    printf("\nRide the express, then change\n");
    find(&line, &marden, &found);
    printf("  find km 57: %s after %d steps, %d calls deep: each call is one move, forward or down\n",
           name_of(found), steps_to(&line, marden), steps_to(&line, marden) - 1 + line.level);
    printf("  find km 60: %s after %d steps, because Norley at km 62 is already too far\n",
           find(&line, &nowhere, &found) == STATUS_NOT_FOUND ? "not found" : "found", steps_to(&line, nowhere));

    printf("\nA station opens, and one closes\n");
    int levels = toss_for_levels(&line);
    insert(&line, &quarry, &QUARRY, levels);
    printf("  insert Quarry at km 50: the coin puts it on %d level%s, %d pointers set\n", levels, levels == 1 ? "" : "s", 2 * levels);
    delete_key(&line, &hailey);
    printf("  delete Hailey, which was on 4 levels: 4 pointers changed, one on each, and the node is freed\n");
    printf("  nothing is shifted, and no other station changes its levels\n");
    printf("  insert at km 50 again: %s\n",
           insert(&line, &quarry, &QUARRY, 1) == STATUS_DUPLICATE ? "duplicate, refused" : "taken");
    destroy(&line);

    printf("\nAny key that has an order\n");
    SkipList by_name;
    create(&by_name, 7, compare_name);
    for (int i = 15; i >= 0; i--) {
        insert(&by_name, STATIONS[i].name, &KM[i], toss_for_levels(&by_name));
    }
    find(&by_name, "Marden", &found);
    printf("  from a name to its kilometre, with a comparison that calls strcmp: Marden is at %d\n", *(const int *) found);
    printf("  void * is never checked, so the keys and the comparison have to agree on the type\n");
    destroy(&by_name);

    printf("\nAn unlucky coin\n");
    SkipList unlucky;
    create(&unlucky, 0, compare_int);
    for (int i = 15; i >= 0; i--) {
        insert(&unlucky, &KM[i], &STATIONS[i], toss_for_levels(&unlucky));
    }
    printf("  every toss is tails, so there is %d level and no express: %d steps to Marden again\n",
           unlucky.level, steps_to(&unlucky, marden));
    printf("  the shape depends on the coin and never on the order the stations are added\n");
    destroy(&unlucky);
    printf("  the recursive search of 1,000,000 stations with that coin: %s\n", run_in_child(search_a_million));

    printf("\nGood days and bad days\n");
    enum { N = 1000 };
    static int km[N];
    long fair[N];
    int longest = 0;
    SkipList big;
    create(&big, 2026, compare_int);
    for (int i = 0; i < N; i++) {
        km[i] = i * 2;
        insert(&big, &km[i], &STATIONS[0], toss_for_levels(&big));
    }
    for (int i = 0; i < N; i++) {
        fair[i] = steps_to(&big, km[i]);
        longest = fair[i] > longest ? (int) fair[i] : longest;
    }
    print_costs("find among 1,000", fair, N, "steps");
    printf("  one sorted linked list: best 1, average 500.5, worst 1000 steps\n");
    printf("  find, insert and delete: O(log n) on average, O(n) if every toss is tails, which hardly ever happens\n");
    printf("  call stack: at most %d calls deep, one for each move; the loop needs O(1)\n", longest - 1 + big.level);
    printf("  space: %d forward pointers for 1,000 stations, about 2 each: O(n)\n", pointers(&big));
    destroy(&big);
    printf("  already in C: nothing; the standard library has no sorted structure that grows\n");
    return 0;
}

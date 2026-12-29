/** Follows a car through a city where every street is a one-way street. */
#include <stdio.h>
#include <stdlib.h>

#include "adjacency_list.h"
#include "child.h"
#include "costs.h"

enum { STATION, MARKET, MUSEUM, PARK, HARBOUR, CASTLE, PLACES };

/** A place in the city: a type of our own. */
typedef struct {
    const char *name;
    int visitors;
} Place;

static const char *name_of(const AdjacencyList *city, int number) {
    return city->vertices[number];
}

static void print_drive(const AdjacencyList *city) {
    int order[PLACES], n;
    reachable_from(city, STATION, order, &n);
    for (int i = 0; i < n; i++) {
        printf("%s%s", i == 0 ? "" : ", ", name_of(city, order[i]));
    }
    printf("\n");
}

/** Looking for a street, the list is read from the front up to it. */
static int looks_to_find(const AdjacencyList *city, int from, int to) {
    int looks = 0;
    for (const struct edge *e = city->first[from]; e != NULL; e = e->next) {
        looks++;
        if (e->to == to) {
            break;
        }
    }
    return looks;
}

/** On a drive, the list of each place that is reached is read once. */
static int looks_to_drive(const AdjacencyList *city, int *order) {
    int looks = 0, n;
    reachable_from(city, 0, order, &n);
    for (int i = 0; i < n; i++) {
        looks += looks_to_find(city, order[i], -1);
    }
    return looks;
}

static void drive_down_a_long_road(void) {
    enum { LONG = 1000000 };
    AdjacencyList road;
    int n, *order = malloc(LONG * sizeof *order);
    create(&road);
    add_vertex(&road, "a long road");
    for (int i = 1; i < LONG; i++) {
        add_vertex(&road, "");
        add_edge(&road, i - 1, i);
    }
    reachable_from(&road, 0, order, &n);
    free(order);
    destroy(&road);
}

int main(void) {
    static const char *const NAMES[PLACES] = {"Station", "Market", "Museum", "Park", "Harbour", "Castle"};
    static const int STREETS[7][2] = {{STATION, MARKET}, {STATION, MUSEUM}, {MARKET, PARK}, {MUSEUM, PARK}, {PARK, STATION}, {PARK, HARBOUR},
                                      {CASTLE, STATION}};
    printf("One-way streets\n");
    AdjacencyList city;
    create(&city);
    for (int i = 0; i < PLACES; i++) {
        if (add_vertex(&city, NAMES[i]) != STATUS_OK) {
            return 1;
        }
    }
    for (int i = 0; i < 7; i++) {
        add_edge(&city, STREETS[i][0], STREETS[i][1]);
    }
    printf("  each place has a list of the streets that begin there\n");
    for (int i = 0; i < city.size; i++) {
        printf("    %s:", name_of(&city, i));
        for (const struct edge *e = city.first[i]; e != NULL; e = e->next) {
            printf(" -> %s", name_of(&city, e->to));
        }
        printf("\n");
    }
    printf("  %d streets, and %d entries; a table would have 36 cells\n", city.edges, city.edges);

    printf("\nIs there a street\n");
    printf("  from the Station to the Museum? %s, after %d looks into the list of the Station\n",
           has_edge(&city, STATION, MUSEUM) ? "yes" : "no", looks_to_find(&city, STATION, MUSEUM));
    printf("  and back? %s, because these are one-way streets\n", has_edge(&city, MUSEUM, STATION) ? "yes" : "no");

    printf("\nWhere can I drive\n");
    int numbers[PLACES];
    printf("  from the Station, always straight on, and back only at a dead end: ");
    print_drive(&city);
    printf("  each street is looked at once: %d looks\n", looks_to_drive(&city, numbers));
    printf("  the Castle is not there: a street begins at it, but none leads to it\n");

    printf("\nHow far is it\n");
    distances_from(&city, STATION, numbers);
    printf("  first all places one street away, then two, then three: ");
    for (int i = 0; i < city.size; i++) {
        printf("%s%s ", i > 0 ? ", " : "", name_of(&city, i));
        if (numbers[i] == -1) {
            printf("never");
        } else {
            printf("%d", numbers[i]);
        }
    }

    printf("\n\nA street is closed\n");
    remove_edge(&city, MARKET, PARK);
    printf("  no way from the Market to the Park now, so the drive is ");
    print_drive(&city);
    destroy(&city);

    printf("\nAny type of vertex\n");
    static const Place OLD_CASTLE = {"Castle", 900}, OLD_HARBOUR = {"Harbour", 400};
    AdjacencyList places;
    create(&places);
    if (add_vertex(&places, &OLD_CASTLE) != STATUS_OK || add_vertex(&places, &OLD_HARBOUR) != STATUS_OK
        || add_edge(&places, 0, 1) != STATUS_OK) {
        return 1;
    }
    const Place *from = places.vertices[0], *to = places.vertices[places.first[0]->to];
    printf("  a graph of structs: %s (%d visitors) -> %s (%d visitors)\n", from->name, from->visitors, to->name, to->visitors);
    destroy(&places);

    printf("\nGood days and bad days\n");
    enum { N = 1000 };
    static int all[N];
    static long costs[3 * N];
    AdjacencyList big;
    create(&big);
    for (int i = 0; i < N; i++) {
        if (add_vertex(&big, "crossing") != STATUS_OK) {
            return 1;
        }
    }
    int k = 0;
    for (int i = 0; i < N; i++) {
        for (int step = 1; step <= 100; step *= 10) {
            add_edge(&big, i, (i + step) % N);
            costs[k++] = looks_to_find(&big, i, (i + step) % N);
        }
    }
    print_costs("1,000 crossings with 3 streets each: is there a street?", costs, 3 * N, "looks");
    printf("  a drive to all of them: %d,000 looks, where a table needs 1,000,000\n", looks_to_drive(&big, all) / 1000);
    printf("  call stack: one call for each crossing on the way, 1,000 deep here\n");
    for (int i = 1; i < N; i++) {
        add_edge(&big, 500, i);
    }
    printf("  a square where a street begins to every other crossing: %d looks for the last one\n", looks_to_find(&big, 500, N - 1));
    destroy(&big);
    printf("  add_vertex: O(1) on average; add_edge, has_edge and remove_edge: best O(1), worst O(d) for d streets that begin there\n");
    printf("  reachable_from and distances_from: O(n + e), for n places and e streets\n");
    printf("  one road through 1,000,000 crossings: %s\n", run_in_child(drive_down_a_long_road));
    printf("  space: O(n + e), only for streets that exist\n");
    printf("  already in C: nothing\n");
    return 0;
}

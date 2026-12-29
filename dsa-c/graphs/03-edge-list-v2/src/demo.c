/** Follows the planning of a cable that runs along the roads and reaches five villages. */
#include <stdio.h>

#include "costs.h"
#include "edge_list.h"
#include "mixed.h"

enum { ASH, BAY, COVE, DALE, ELM, VILLAGES, ROADS = 7 };

/** A village: a type of our own. */
typedef struct {
    const char *name;
    int people;
} Village;

static void print_road(const EdgeList *map, Edge e) {
    const char *a = map->vertices[e.a], *b = map->vertices[e.b];
    printf("%s-%s %d", a, b, e.length);
}

static void print_roads(const EdgeList *map) {
    for (int i = 0; i < map->edge_count; i++) {
        printf("%s", i > 0 ? ", " : "");
        print_road(map, map->edges[i]);
    }
    printf("\n");
}

int main(void) {
    static const char *const NAMES[VILLAGES] = {"Ash", "Bay", "Cove", "Dale", "Elm"};
    static const Edge ALL[ROADS] = {{ASH, BAY, 5}, {COVE, ELM, 9}, {BAY, COVE, 4}, {COVE, DALE, 8}, {DALE, ELM, 6}, {ASH, COVE, 3}, {BAY, DALE, 7}};
    printf("Every road with its length\n");
    EdgeList map;
    create(&map);
    for (int i = 0; i < VILLAGES; i++) {
        if (add_vertex(&map, NAMES[i]) != STATUS_OK) {
            return 1;
        }
    }
    for (int i = 0; i < ROADS; i++) {
        if (add_edge(&map, ALL[i].a, ALL[i].b, ALL[i].length) != STATUS_OK) {
            return 1;
        }
    }
    printf("  five villages and %d roads, each with its length in kilometres, just one after another:\n  ", map.edge_count);
    print_roads(&map);

    printf("\nIs there a road\n");
    int place = find_edge(&map, ELM, DALE);
    printf("  from Elm to Dale? yes, at place %d, after %d looks from the front\n", place, place + 1);
    printf("  from Ash to Elm? %s, and to be sure, all %d have to be looked at\n", find_edge(&map, ASH, ELM) == -1 ? "no" : "yes", map.edge_count);

    printf("\nThe shortest road first\n");
    sort_by_length(&map);
    printf("  now the list is sorted by the length: ");
    print_roads(&map);

    printf("\nThe cable gets planned\n");
    printf("  each village needs the cable, and it should be as short as possible\n");
    printf("  so take the shortest road first, and leave out each road between two that are connected already\n");
    Edge network[VILLAGES - 1];
    int n, total = 0, next = 0;
    if (shortest_network(&map, network, &n) != STATUS_OK) {
        return 1;
    }
    for (int i = 0; i < map.edge_count; i++) {
        int taken = next < n && network[next].a == map.edges[i].a && network[next].b == map.edges[i].b;
        if (taken) {
            total += network[next++].length;
        }
        printf("    ");
        print_road(&map, map.edges[i]);
        printf(": %s\n", taken ? "take it" : "leave it out");
    }
    printf("  %d roads connect five villages, with %d km of cable\n", n, total);

    printf("\nA road is closed\n");
    remove_edge(&map, ASH, COVE);
    printf("  the road from Ash to Cove is taken out, and the last one in the list goes to its place\n  ");
    print_roads(&map);
    if (shortest_network(&map, network, &n) != STATUS_OK) {
        return 1;
    }
    total = 0;
    for (int i = 0; i < n; i++) {
        total += network[i].length;
    }
    printf("  sorted and planned again: %d km\n", total);
    destroy(&map);

    printf("\nAny type of vertex\n");
    static const Village SMALL_ASH = {"Ash", 300}, SMALL_BAY = {"Bay", 120};
    EdgeList villages;
    create(&villages);
    if (add_vertex(&villages, &SMALL_ASH) != STATUS_OK || add_vertex(&villages, &SMALL_BAY) != STATUS_OK
        || add_edge(&villages, 0, 1, 5) != STATUS_OK) {
        return 1;
    }
    const Village *one = villages.vertices[villages.edges[0].a], *other = villages.vertices[villages.edges[0].b];
    printf("  a graph of structs: %s (%d people) and %s (%d people), %d km\n", one->name, one->people, other->name, other->people,
           villages.edges[0].length);
    destroy(&villages);

    printf("\nGood days and bad days\n");
    enum { MANY = 1000 };
    static int order[MANY];
    static long costs[MANY];
    mixed_order(order, MANY);
    EdgeList land;
    create(&land);
    for (int i = 0; i <= MANY; i++) {
        if (add_vertex(&land, "village") != STATUS_OK || (i > 0 && add_edge(&land, i - 1, i, 1 + order[i - 1]) != STATUS_OK)) {
            return 1;
        }
    }
    for (int i = 0; i < MANY; i++) {
        costs[i] = find_edge(&land, i, i + 1) + 1;
    }
    print_costs("1,000 roads, and each is looked for once", costs, MANY, "looks");
    sort_by_length(&land);
    printf("  sorted, the first one has length %d and the last one %d\n", land.edges[0].length, land.edges[MANY - 1].length);
    destroy(&land);
    printf("  add_edge: O(1) on average, for the entry goes to the end\n");
    printf("  find_edge, remove_edge and all roads of one village: best O(1), average and worst O(e) for e roads\n");
    printf("  sort_by_length: O(e log e); shortest_network: O(e log e + n squared) for n villages\n");
    printf("  space: O(n + e), just one entry for each road, and nothing is simpler\n");
    printf("  good when all roads are needed one after another, and bad when somebody asks about a single one\n");
    printf("  already in C: nothing for the graph, but qsort for the sorting\n");
    return 0;
}

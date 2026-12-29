/** Every behaviour the graph must have, including its edge cases. */
#include <limits.h>
#include <stdlib.h>

#include "check.h"
#include "edge_list.h"

static void make(EdgeList *graph, int n, int edges, const Edge *edge) {
    create(graph);
    for (int i = 0; i < n; i++) {
        CHECK_INT(add_vertex(graph, "v"), STATUS_OK);
    }
    for (int i = 0; i < edges; i++) {
        CHECK_INT(add_edge(graph, edge[i].a, edge[i].b, edge[i].length), STATUS_OK);
    }
}

static void an_edge_is_found_from_both_ends(void) {
    EdgeList graph;
    make(&graph, 3, 2, (const Edge[]) {{0, 1, 5}, {2, 1, 7}});
    CHECK_INT(find_edge(&graph, 1, 2), 1);
    CHECK_INT(find_edge(&graph, 2, 1), 1);
    CHECK_INT(find_edge(&graph, 0, 2), -1);
    CHECK_INT(graph.edges[1].length, 7);
    destroy(&graph);
}

static void the_last_edge_takes_the_empty_place(void) {
    EdgeList graph;
    Edge network[2];
    int n;
    make(&graph, 3, 3, (const Edge[]) {{0, 1, 5}, {1, 2, 7}, {0, 2, 9}});
    CHECK_INT(remove_edge(&graph, 1, 0), STATUS_OK);
    CHECK_INT(remove_edge(&graph, 1, 0), STATUS_NOT_FOUND);
    CHECK_INT(graph.edges[0].length, 9);
    CHECK_INT(remove_edge(&graph, 1, 2), STATUS_OK);
    CHECK_INT(remove_edge(&graph, 0, 2), STATUS_OK);
    CHECK_INT(graph.edge_count, 0);
    CHECK_INT(shortest_network(&graph, network, &n), STATUS_OK);
    CHECK_INT(n, 0);
    destroy(&graph);
}

static void wrong_numbers_are_refused(void) {
    EdgeList graph;
    int n;
    make(&graph, 0, 0, NULL);
    CHECK_INT(shortest_network(&graph, NULL, &n), STATUS_OK);
    CHECK_INT(add_edge(&graph, 0, 0, 1), STATUS_NO_SUCH_VERTEX);
    CHECK_INT(add_vertex(&graph, "v"), STATUS_OK);
    CHECK_INT(add_edge(&graph, 0, 1, 1), STATUS_NO_SUCH_VERTEX);
    CHECK_INT(add_edge(&graph, -1, 0, 1), STATUS_NO_SUCH_VERTEX);
    destroy(&graph);
}

static int compare_int(const void *a, const void *b) {
    return *(const int *) a - *(const int *) b;
}

static void any_list_is_sorted(void) {
    srand(81);
    for (int e = 0; e < 200; e++) {
        EdgeList graph;
        int lengths[200];
        make(&graph, 2, 0, NULL);
        for (int i = 0; i < e; i++) {
            lengths[i] = rand() % 50;
            add_edge(&graph, 0, 1, lengths[i]);
        }
        qsort(lengths, (size_t) e, sizeof *lengths, compare_int);
        sort_by_length(&graph);
        for (int i = 0; i < e; i++) {
            CHECK_INT(graph.edges[i].length, lengths[i]);
        }
        destroy(&graph);
    }
}

/** Tries every choice of so many edges, and returns the least total length of those that join a new group each time. */
static int least_by_trying(const EdgeList *graph, int needed) {
    int least = INT_MAX;
    for (int choice = 0; choice < 1 << graph->edge_count; choice++) {
        int group[6] = {0, 1, 2, 3, 4, 5}, used = 0, joined = 0, total = 0;
        for (int i = 0; i < graph->edge_count; i++) {
            if (choice >> i & 1) {
                int one = group[graph->edges[i].a], other = group[graph->edges[i].b];
                used++;
                joined += one != other;
                total += graph->edges[i].length;
                for (int k = 0; k < 6; k++) {
                    group[k] = group[k] == other ? one : group[k];
                }
            }
        }
        if (used == needed && joined == needed && total < least) {
            least = total;
        }
    }
    return least;
}

static void the_network_is_as_short_as_the_best_of_all_choices(void) {
    srand(82);
    for (int round = 0; round < 100; round++) {
        EdgeList graph;
        Edge network[5];
        int n = 2 + rand() % 5, taken, total = 0;
        make(&graph, n, 0, NULL);
        for (int i = 1 + rand() % 9; i > 0; i--) {
            int a = rand() % n, b = rand() % n;
            add_edge(&graph, a, b, 1 + rand() % 20);
        }
        CHECK_INT(shortest_network(&graph, network, &taken), STATUS_OK);
        for (int i = 0; i < taken; i++) {
            total += network[i].length;
        }
        CHECK_INT(total, least_by_trying(&graph, taken));
        CHECK(taken == n - 1 || least_by_trying(&graph, taken + 1) == INT_MAX);
        destroy(&graph);
    }
}

void run_tests(void) {
    RUN(an_edge_is_found_from_both_ends);
    RUN(the_last_edge_takes_the_empty_place);
    RUN(wrong_numbers_are_refused);
    RUN(any_list_is_sorted);
    RUN(the_network_is_as_short_as_the_best_of_all_choices);
}

/** Every behaviour the graph must have, including its edge cases. */
#include <stdlib.h>

#include "adjacency_matrix.h"
#include "check.h"

static void make(AdjacencyMatrix *graph, int n, int edges, const int (*edge)[2]) {
    CHECK_INT(create(graph, n), STATUS_OK);
    for (int i = 0; i < n; i++) {
        CHECK_INT(add_vertex(graph, "v"), STATUS_OK);
    }
    for (int i = 0; i < edges; i++) {
        CHECK_INT(add_edge(graph, edge[i][0], edge[i][1]), STATUS_OK);
    }
}

static void check_numbers(const int *actual, int n, const int *expected, int m) {
    CHECK_INT(n, m);
    for (int i = 0; i < n && i < m; i++) {
        CHECK_INT(actual[i], expected[i]);
    }
}

static void an_edge_goes_both_ways_and_can_be_removed(void) {
    AdjacencyMatrix graph;
    make(&graph, 3, 1, (const int[][2]) {{0, 2}});
    CHECK(has_edge(&graph, 0, 2));
    CHECK(has_edge(&graph, 2, 0));
    CHECK(!has_edge(&graph, 0, 1));
    CHECK_INT(remove_edge(&graph, 2, 0), STATUS_OK);
    CHECK(!has_edge(&graph, 0, 2));
    CHECK(!has_edge(&graph, 2, 0));
    destroy(&graph);
}

static void a_full_table_and_wrong_numbers_are_refused(void) {
    AdjacencyMatrix graph;
    int found[2], n;
    make(&graph, 2, 0, NULL);
    CHECK_INT(add_vertex(&graph, "x"), STATUS_OVERFLOW);
    CHECK(!has_edge(&graph, 0, 2));
    CHECK_INT(add_edge(&graph, -1, 0), STATUS_NO_SUCH_VERTEX);
    CHECK_INT(neighbours(&graph, 2, found, &n), STATUS_NO_SUCH_VERTEX);
    CHECK_INT(reachable_from(&graph, 2, found, &n), STATUS_NO_SUCH_VERTEX);
    CHECK_INT(n, 0);
    destroy(&graph);
}

static void neighbours_come_in_order(void) {
    AdjacencyMatrix graph;
    int found[5], n;
    make(&graph, 5, 4, (const int[][2]) {{2, 4}, {2, 0}, {3, 2}, {1, 1}});
    neighbours(&graph, 2, found, &n);
    check_numbers(found, n, (int[]) {0, 3, 4}, 3);
    neighbours(&graph, 1, found, &n);
    check_numbers(found, n, (int[]) {1}, 1);
    destroy(&graph);
}

static void the_search_goes_deep_first_and_ends_in_a_circle(void) {
    AdjacencyMatrix graph;
    int order[6], n;
    make(&graph, 6, 5, (const int[][2]) {{0, 1}, {1, 3}, {3, 0}, {0, 2}, {4, 5}});
    reachable_from(&graph, 0, order, &n);
    check_numbers(order, n, (int[]) {0, 1, 3, 2}, 4);
    reachable_from(&graph, 5, order, &n);
    check_numbers(order, n, (int[]) {5, 4}, 2);
    destroy(&graph);
}

static void it_finds_what_repeated_spreading_finds(void) {
    srand(79);
    for (int round = 0; round < 200; round++) {
        AdjacencyMatrix graph;
        int n = 1 + rand() % 30, order[30], visited, reached[30] = {1}, found[30] = {0};
        make(&graph, n, 0, NULL);
        for (int i = rand() % (2 * n); i > 0; i--) {
            int a = rand() % n, b = rand() % n;
            add_edge(&graph, a, b);
        }
        for (int again = 0; again < n; again++) {
            for (int a = 0; a < n; a++) {
                for (int b = 0; b < n; b++) {
                    reached[b] |= reached[a] && has_edge(&graph, a, b);
                }
            }
        }
        CHECK_INT(reachable_from(&graph, 0, order, &visited), STATUS_OK);
        for (int i = 0; i < visited; i++) {
            found[order[i]]++;
        }
        check_numbers(found, n, reached, n);
        destroy(&graph);
    }
}

void run_tests(void) {
    RUN(an_edge_goes_both_ways_and_can_be_removed);
    RUN(a_full_table_and_wrong_numbers_are_refused);
    RUN(neighbours_come_in_order);
    RUN(the_search_goes_deep_first_and_ends_in_a_circle);
    RUN(it_finds_what_repeated_spreading_finds);
}

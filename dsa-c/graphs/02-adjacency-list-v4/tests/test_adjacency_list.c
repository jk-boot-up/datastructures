/** Every behaviour the graph must have, including its edge cases. */
#include <stdlib.h>

#include "adjacency_list.h"
#include "check.h"

static void make(AdjacencyList *graph, int n, int edges, const int (*edge)[2]) {
    create(graph);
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

static void an_edge_goes_only_one_way(void) {
    AdjacencyList graph;
    make(&graph, 3, 1, (const int[][2]) {{0, 2}});
    CHECK(has_edge(&graph, 0, 2));
    CHECK(!has_edge(&graph, 2, 0));
    CHECK_INT(add_edge(&graph, 0, 2), STATUS_ALREADY_IN);
    CHECK_INT(graph.edges, 1);
    CHECK_INT(add_edge(&graph, 2, 0), STATUS_OK);
    CHECK_INT(graph.edges, 2);
    destroy(&graph);
}

static void edges_can_be_removed_anywhere_in_the_list(void) {
    for (int gone = 1; gone <= 3; gone++) {
        AdjacencyList graph;
        make(&graph, 4, 3, (const int[][2]) {{0, 1}, {0, 2}, {0, 3}});
        CHECK_INT(remove_edge(&graph, 0, gone), STATUS_OK);
        CHECK_INT(remove_edge(&graph, 0, gone), STATUS_NOT_FOUND);
        for (int to = 1; to <= 3; to++) {
            CHECK_INT(has_edge(&graph, 0, to), to != gone);
        }
        CHECK_INT(add_edge(&graph, 0, gone), STATUS_OK);
        CHECK_INT(graph.edges, 3);
        destroy(&graph);
    }
}

static void wrong_numbers_are_refused_and_many_vertices_fit(void) {
    AdjacencyList graph;
    int numbers[100], n;
    make(&graph, 100, 0, NULL);
    CHECK_INT(graph.size, 100);
    CHECK(!has_edge(&graph, 0, 100));
    CHECK_INT(add_edge(&graph, -1, 0), STATUS_NO_SUCH_VERTEX);
    CHECK_INT(remove_edge(&graph, 0, 100), STATUS_NOT_FOUND);
    CHECK_INT(reachable_from(&graph, 100, numbers, &n), STATUS_NO_SUCH_VERTEX);
    CHECK_INT(distances_from(&graph, -1, numbers), STATUS_NO_SUCH_VERTEX);
    destroy(&graph);
}

static void the_searches_end_in_a_circle(void) {
    AdjacencyList graph;
    int numbers[6], n;
    make(&graph, 6, 6, (const int[][2]) {{0, 1}, {1, 3}, {3, 0}, {0, 2}, {4, 0}, {5, 5}});
    reachable_from(&graph, 0, numbers, &n);
    check_numbers(numbers, n, (int[]) {0, 1, 3, 2}, 4);
    reachable_from(&graph, 4, numbers, &n);
    check_numbers(numbers, n, (int[]) {4, 0, 1, 3, 2}, 5);
    reachable_from(&graph, 5, numbers, &n);
    check_numbers(numbers, n, (int[]) {5}, 1);
    distances_from(&graph, 0, numbers);
    check_numbers(numbers, 6, (int[]) {0, 1, 1, 2, -1, -1}, 6);
    destroy(&graph);
}

static void it_agrees_with_a_table_on_random_graphs(void) {
    srand(80);
    for (int round = 0; round < 200; round++) {
        AdjacencyList graph;
        int table[30][30] = {{0}}, far[30][30], n = 1 + rand() % 30;
        make(&graph, n, 0, NULL);
        for (int i = rand() % (4 * n); i > 0; i--) {
            int a = rand() % n, b = rand() % n;
            if (rand() % 4 == 0) {
                CHECK_INT(remove_edge(&graph, a, b), table[a][b] ? STATUS_OK : STATUS_NOT_FOUND);
                table[a][b] = 0;
            } else {
                CHECK_INT(add_edge(&graph, a, b), table[a][b] ? STATUS_ALREADY_IN : STATUS_OK);
                table[a][b] = 1;
            }
        }
        for (int a = 0; a < n; a++) {
            for (int b = 0; b < n; b++) {
                CHECK_INT(has_edge(&graph, a, b), table[a][b]);
                far[a][b] = a == b ? 0 : table[a][b] ? 1 : 1000;
            }
        }
        for (int by = 0; by < n; by++) {
            for (int a = 0; a < n; a++) {
                for (int b = 0; b < n; b++) {
                    int around = far[a][by] + far[by][b];
                    far[a][b] = around < far[a][b] ? around : far[a][b];
                }
            }
        }
        int distance[30], order[30], reached[30] = {0}, visited;
        CHECK_INT(distances_from(&graph, 0, distance), STATUS_OK);
        CHECK_INT(reachable_from(&graph, 0, order, &visited), STATUS_OK);
        for (int i = 0; i < visited; i++) {
            reached[order[i]]++;
        }
        for (int b = 0; b < n; b++) {
            CHECK_INT(distance[b], far[0][b] >= 1000 ? -1 : far[0][b]);
            CHECK_INT(reached[b], distance[b] >= 0);
        }
        destroy(&graph);
    }
}

void run_tests(void) {
    RUN(an_edge_goes_only_one_way);
    RUN(edges_can_be_removed_anywhere_in_the_list);
    RUN(wrong_numbers_are_refused_and_many_vertices_fit);
    RUN(the_searches_end_in_a_circle);
    RUN(it_agrees_with_a_table_on_random_graphs);
}

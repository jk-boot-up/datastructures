/** Every behaviour the graph must have, including its edge cases. */
#include <algorithm>
#include <random>
#include <string>
#include <vector>

#include "adjacency_list.hpp"
#include "check.hpp"

using Graph = AdjacencyList<std::string>;
using Numbers = std::vector<int>;

static void fill(Graph &graph, int n, const std::vector<std::pair<int, int>> &edges) {
    for (int i = 0; i < n; i++) {
        CHECK_EQ(graph.add_vertex("v" + std::to_string(i)), i);
    }
    for (auto [from, to] : edges) {
        CHECK(graph.add_edge(from, to));
    }
}

static Numbers reachable(const Graph &graph, int start) {
    Numbers order(graph.size());
    order.resize(graph.reachable_from(start, order.data()));
    return order;
}

static Numbers distances(const Graph &graph, int start) {
    Numbers distance(graph.size());
    graph.distances_from(start, distance.data());
    return distance;
}

static void an_edge_goes_only_one_way() {
    Graph graph;
    fill(graph, 3, {{0, 2}});
    CHECK(graph.has_edge(0, 2));
    CHECK(!graph.has_edge(2, 0));
    CHECK(!graph.add_edge(0, 2));
    CHECK_EQ(graph.edges(), 1);
    CHECK(graph.add_edge(2, 0));
    CHECK_EQ(graph.edges(), 2);
}

static void edges_can_be_removed_anywhere_in_the_list() {
    for (int gone = 1; gone <= 3; gone++) {
        Graph graph;
        fill(graph, 4, {{0, 1}, {0, 2}, {0, 3}});
        CHECK(graph.remove_edge(0, gone));
        CHECK(!graph.remove_edge(0, gone));
        for (int to = 1; to <= 3; to++) {
            CHECK_EQ(graph.has_edge(0, to), to != gone);
        }
        CHECK(graph.add_edge(0, gone));
        CHECK_EQ(graph.edges(), 3);
    }
}

static void wrong_numbers_are_refused_and_many_vertices_fit() {
    Graph graph;
    fill(graph, 100, {});
    int order[100];
    CHECK_EQ(graph.vertex(99), "v99");
    CHECK_THROWS(graph.has_edge(0, 100), std::out_of_range);
    CHECK_THROWS(graph.add_edge(-1, 0), std::out_of_range);
    CHECK_THROWS(graph.reachable_from(100, order), std::out_of_range);
    CHECK(graph.first_edge(5) == nullptr);
}

static void the_searches_end_in_a_circle() {
    Graph graph;
    fill(graph, 6, {{0, 1}, {1, 3}, {3, 0}, {0, 2}, {4, 0}, {5, 5}});
    CHECK(reachable(graph, 0) == Numbers({0, 1, 3, 2}));
    CHECK(reachable(graph, 4) == Numbers({4, 0, 1, 3, 2}));
    CHECK(reachable(graph, 5) == Numbers({5}));
    CHECK(distances(graph, 0) == Numbers({0, 1, 1, 2, -1, -1}));
}

static void it_agrees_with_a_table_on_random_graphs() {
    std::mt19937 random(80);
    for (int round = 0; round < 200; round++) {
        int n = 1 + static_cast<int>(random() % 30);
        Graph graph;
        fill(graph, n, {});
        static bool table[30][30];
        static int far[30][30];
        std::fill(&table[0][0], &table[0][0] + 900, false);
        for (int i = static_cast<int>(random() % (4 * n)); i > 0; i--) {
            int a = static_cast<int>(random() % n), b = static_cast<int>(random() % n);
            if (random() % 4 == 0) {
                CHECK_EQ(graph.remove_edge(a, b), table[a][b]);
                table[a][b] = false;
            } else {
                CHECK_EQ(graph.add_edge(a, b), !table[a][b]);
                table[a][b] = true;
            }
        }
        for (int a = 0; a < n; a++) {
            for (int b = 0; b < n; b++) {
                CHECK_EQ(graph.has_edge(a, b), table[a][b]);
                far[a][b] = a == b ? 0 : table[a][b] ? 1 : 1000;
            }
        }
        for (int by = 0; by < n; by++) {
            for (int a = 0; a < n; a++) {
                for (int b = 0; b < n; b++) {
                    far[a][b] = std::min(far[a][b], far[a][by] + far[by][b]);
                }
            }
        }
        Numbers distance = distances(graph, 0), order = reachable(graph, 0);
        for (int b = 0; b < n; b++) {
            CHECK_EQ(distance[b], far[0][b] >= 1000 ? -1 : far[0][b]);
            CHECK_EQ(std::count(order.begin(), order.end(), b), distance[b] >= 0 ? 1 : 0);
        }
    }
}

void run_tests() {
    RUN(an_edge_goes_only_one_way);
    RUN(edges_can_be_removed_anywhere_in_the_list);
    RUN(wrong_numbers_are_refused_and_many_vertices_fit);
    RUN(the_searches_end_in_a_circle);
    RUN(it_agrees_with_a_table_on_random_graphs);
}

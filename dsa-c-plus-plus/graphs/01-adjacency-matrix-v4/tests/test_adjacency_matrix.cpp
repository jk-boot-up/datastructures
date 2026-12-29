/** Every behaviour the graph must have, including its edge cases. */
#include <random>
#include <string>
#include <vector>

#include "adjacency_matrix.hpp"
#include "check.hpp"

using Graph = AdjacencyMatrix<std::string>;
using Numbers = std::vector<int>;

static void fill(Graph &graph, int n, const std::vector<std::pair<int, int>> &edges) {
    for (int i = 0; i < n; i++) {
        CHECK_EQ(graph.add_vertex("v" + std::to_string(i)), i);
    }
    for (auto [a, b] : edges) {
        graph.add_edge(a, b);
    }
}

static Numbers neighbours(const Graph &graph, int vertex) {
    Numbers found(graph.size());
    found.resize(graph.neighbours(vertex, found.data()));
    return found;
}

static Numbers reachable(const Graph &graph, int start) {
    Numbers order(graph.size());
    order.resize(graph.reachable_from(start, order.data()));
    return order;
}

static void an_edge_goes_both_ways_and_can_be_removed() {
    Graph graph(3);
    fill(graph, 3, {{0, 2}});
    CHECK(graph.has_edge(0, 2));
    CHECK(graph.has_edge(2, 0));
    CHECK(!graph.has_edge(0, 1));
    graph.remove_edge(2, 0);
    CHECK(!graph.has_edge(0, 2));
    CHECK(!graph.has_edge(2, 0));
}

static void a_full_table_and_wrong_numbers_are_refused() {
    Graph graph(2);
    fill(graph, 2, {});
    int found[2];
    CHECK_THROWS(graph.add_vertex("x"), std::overflow_error);
    CHECK_THROWS(graph.has_edge(0, 2), std::out_of_range);
    CHECK_THROWS(graph.add_edge(-1, 0), std::out_of_range);
    CHECK_THROWS(graph.reachable_from(2, found), std::out_of_range);
    CHECK_EQ(graph.vertex(1), "v1");
}

static void neighbours_come_in_order() {
    Graph graph(5);
    fill(graph, 5, {{2, 4}, {2, 0}, {3, 2}, {1, 1}});
    CHECK(neighbours(graph, 2) == Numbers({0, 3, 4}));
    CHECK(neighbours(graph, 1) == Numbers({1}));
    CHECK(neighbours(graph, 0) == Numbers({2}));
}

static void the_search_goes_deep_first_and_ends_in_a_circle() {
    Graph graph(6);
    fill(graph, 6, {{0, 1}, {1, 3}, {3, 0}, {0, 2}, {4, 5}});
    CHECK(reachable(graph, 0) == Numbers({0, 1, 3, 2}));
    CHECK(reachable(graph, 5) == Numbers({5, 4}));
}

static void it_finds_what_repeated_spreading_finds() {
    std::mt19937 random(79);
    for (int round = 0; round < 200; round++) {
        int n = 1 + static_cast<int>(random() % 30);
        Graph graph(n);
        fill(graph, n, {});
        for (int i = static_cast<int>(random() % (2 * n)); i > 0; i--) {
            graph.add_edge(static_cast<int>(random() % n), static_cast<int>(random() % n));
        }
        std::vector<bool> reached(n), found(n);
        reached[0] = true;
        for (int again = 0; again < n; again++) {
            for (int a = 0; a < n; a++) {
                for (int b = 0; b < n; b++) {
                    reached[b] = reached[b] || (reached[a] && graph.has_edge(a, b));
                }
            }
        }
        for (int v : reachable(graph, 0)) {
            CHECK(!found[v]);
            found[v] = true;
        }
        CHECK(found == reached);
    }
}

void run_tests() {
    RUN(an_edge_goes_both_ways_and_can_be_removed);
    RUN(a_full_table_and_wrong_numbers_are_refused);
    RUN(neighbours_come_in_order);
    RUN(the_search_goes_deep_first_and_ends_in_a_circle);
    RUN(it_finds_what_repeated_spreading_finds);
}

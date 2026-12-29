/** Every behaviour the graph must have, including its edge cases. */
#include <algorithm>
#include <climits>
#include <random>
#include <string>
#include <vector>

#include "check.hpp"
#include "edge_list.hpp"

using Graph = EdgeList<std::string>;

static void fill(Graph &graph, int n, const std::vector<Edge> &edges) {
    for (int i = 0; i < n; i++) {
        CHECK_EQ(graph.add_vertex("v" + std::to_string(i)), i);
    }
    for (const Edge &e : edges) {
        graph.add_edge(e.a, e.b, e.length);
    }
}

static void an_edge_is_found_from_both_ends() {
    Graph graph(3);
    fill(graph, 3, {{0, 1, 5}, {2, 1, 7}});
    CHECK_EQ(graph.find(1, 2), 1);
    CHECK_EQ(graph.find(2, 1), 1);
    CHECK_EQ(graph.find(0, 2), -1);
    CHECK_EQ(graph.edge(1).length, 7);
}

static void the_last_edge_takes_the_empty_place() {
    Graph graph(3);
    fill(graph, 3, {{0, 1, 5}, {1, 2, 7}, {0, 2, 9}});
    CHECK(graph.remove_edge(1, 0));
    CHECK(!graph.remove_edge(1, 0));
    CHECK_EQ(graph.edge(0).length, 9);
    CHECK(graph.remove_edge(1, 2));
    CHECK(graph.remove_edge(0, 2));
    CHECK_EQ(graph.edges(), 0);
    CHECK_EQ(graph.shortest_network(nullptr), 0);
}

static void wrong_numbers_and_too_many_vertices_are_refused() {
    Graph graph(2);
    fill(graph, 2, {});
    CHECK_THROWS(graph.add_vertex("x"), std::overflow_error);
    CHECK_THROWS(graph.add_edge(0, 2, 1), std::out_of_range);
    CHECK_THROWS(graph.edge(0), std::out_of_range);
    CHECK_EQ(graph.vertex(1), "v1");
}

static void any_list_is_sorted() {
    std::mt19937 random(81);
    for (int e = 0; e < 200; e++) {
        Graph graph(2);
        fill(graph, 2, {});
        std::vector<int> lengths;
        for (int i = 0; i < e; i++) {
            lengths.push_back(static_cast<int>(random() % 50));
            graph.add_edge(0, 1, lengths.back());
        }
        std::sort(lengths.begin(), lengths.end());
        graph.sort_by_length();
        for (int i = 0; i < e; i++) {
            CHECK_EQ(graph.edge(i).length, lengths[i]);
        }
    }
}

/** Tries every choice of so many edges, and returns the least total length of those that join a new group each time. */
static int least_by_trying(const Graph &graph, int needed) {
    int least = INT_MAX;
    for (int choice = 0; choice < 1 << graph.edges(); choice++) {
        std::vector<int> group(graph.size());
        for (int i = 0; i < graph.size(); i++) {
            group[i] = i;
        }
        int used = 0, joined = 0, total = 0;
        for (int i = 0; i < graph.edges(); i++) {
            if (choice >> i & 1) {
                int one = group[graph.edge(i).a], other = group[graph.edge(i).b];
                used++;
                joined += one != other;
                total += graph.edge(i).length;
                std::replace(group.begin(), group.end(), other, one);
            }
        }
        if (used == needed && joined == needed) {
            least = std::min(least, total);
        }
    }
    return least;
}

static void the_network_is_as_short_as_the_best_of_all_choices() {
    std::mt19937 random(82);
    for (int round = 0; round < 100; round++) {
        int n = 2 + static_cast<int>(random() % 5);
        Graph graph(n);
        fill(graph, n, {});
        for (int i = 1 + static_cast<int>(random() % 9); i > 0; i--) {
            graph.add_edge(static_cast<int>(random() % n), static_cast<int>(random() % n), 1 + static_cast<int>(random() % 20));
        }
        std::vector<Edge> network(n - 1);
        int taken = graph.shortest_network(network.data()), total = 0;
        for (int i = 0; i < taken; i++) {
            total += network[i].length;
        }
        CHECK_EQ(total, least_by_trying(graph, taken));
        CHECK(taken == n - 1 || least_by_trying(graph, taken + 1) == INT_MAX);
    }
}

void run_tests() {
    RUN(an_edge_is_found_from_both_ends);
    RUN(the_last_edge_takes_the_empty_place);
    RUN(wrong_numbers_and_too_many_vertices_are_refused);
    RUN(any_list_is_sorted);
    RUN(the_network_is_as_short_as_the_best_of_all_choices);
}

/** The graph's operations. */
#include "edge_list.h"

#include <stdlib.h>

void create(EdgeList *graph) {
    graph->vertices = NULL;
    graph->edges = NULL;
    graph->size = graph->capacity = graph->edge_count = graph->edge_capacity = 0;
}

void destroy(EdgeList *graph) {
    free(graph->vertices);
    free(graph->edges);
    create(graph);
}

/** One more vertex; its number is the size before. Average O(1), worst O(n) when the array has to grow. */
Status add_vertex(EdgeList *graph, const void *vertex) {
    if (graph->size == graph->capacity) {
        int more = graph->capacity == 0 ? 4 : 2 * graph->capacity;
        const void **vertices = realloc(graph->vertices, (size_t) more * sizeof *vertices);
        if (vertices == NULL) {
            return STATUS_NO_MEMORY;
        }
        graph->vertices = vertices;
        graph->capacity = more;
    }
    graph->vertices[graph->size++] = vertex;
    return STATUS_OK;
}

/** One more entry at the end. Average O(1), worst O(e) when the array has to grow. */
Status add_edge(EdgeList *graph, int a, int b, int length) {
    if (a < 0 || a >= graph->size || b < 0 || b >= graph->size) {
        return STATUS_NO_SUCH_VERTEX;
    }
    if (graph->edge_count == graph->edge_capacity) {
        int more = graph->edge_capacity == 0 ? 4 : 2 * graph->edge_capacity;
        Edge *edges = realloc(graph->edges, (size_t) more * sizeof *edges);
        if (edges == NULL) {
            return STATUS_NO_MEMORY;
        }
        graph->edges = edges;
        graph->edge_capacity = more;
    }
    graph->edges[graph->edge_count++] = (Edge) {a, b, length};
    return STATUS_OK;
}

/** The place of an edge in the list, or -1. The list is read from the front, so O(e). */
int find_edge(const EdgeList *graph, int a, int b) {
    for (int i = 0; i < graph->edge_count; i++) {
        Edge e = graph->edges[i];
        if ((e.a == a && e.b == b) || (e.a == b && e.b == a)) {
            return i;
        }
    }
    return -1;
}

/** The last edge takes the empty place. O(e) to find it, then O(1). */
Status remove_edge(EdgeList *graph, int a, int b) {
    int place = find_edge(graph, a, b);
    if (place == -1) {
        return STATUS_NOT_FOUND;
    }
    graph->edges[place] = graph->edges[--graph->edge_count];
    return STATUS_OK;
}

static void sink(Edge *edges, int place, int end) {
    Edge edge = edges[place];
    while (2 * place + 1 < end) {
        int below = 2 * place + 1;
        if (below + 1 < end && edges[below + 1].length > edges[below].length) {
            below++;
        }
        if (edges[below].length <= edge.length) {
            break;
        }
        edges[place] = edges[below];
        place = below;
    }
    edges[place] = edge;
}

/**
 * Puts the shortest edge first: a heap sort. The list is made a heap with the longest edge in front, which then
 * changes places with the last one, again and again. O(e log e), without extra space.
 */
void sort_by_length(EdgeList *graph) {
    Edge *edges = graph->edges;
    for (int i = graph->edge_count / 2 - 1; i >= 0; i--) {
        sink(edges, i, graph->edge_count);
    }
    for (int last = graph->edge_count - 1; last > 0; last--) {
        Edge longest = edges[0];
        edges[0] = edges[last];
        edges[last] = longest;
        sink(edges, 0, last);
    }
}

/**
 * The shortest edges that connect everything that can be connected. The list is sorted, and then each edge is taken
 * whose two ends are not connected yet. Every vertex has the number of its group, and when two groups are connected,
 * one of them gets the number of the other. O(e log e + n squared).
 */
Status shortest_network(EdgeList *graph, Edge *network, int *n) {
    *n = 0;
    if (graph->size == 0) {
        return STATUS_OK;
    }
    int *group = malloc((size_t) graph->size * sizeof *group);
    if (group == NULL) {
        return STATUS_NO_MEMORY;
    }
    sort_by_length(graph);
    for (int i = 0; i < graph->size; i++) {
        group[i] = i;
    }
    for (int i = 0; i < graph->edge_count; i++) {
        int one = group[graph->edges[i].a], other = group[graph->edges[i].b];
        if (one == other) {
            continue;                           /* these two are connected already */
        }
        network[(*n)++] = graph->edges[i];
        for (int k = 0; k < graph->size; k++) {
            if (group[k] == other) {
                group[k] = one;
            }
        }
    }
    free(group);
    return STATUS_OK;
}

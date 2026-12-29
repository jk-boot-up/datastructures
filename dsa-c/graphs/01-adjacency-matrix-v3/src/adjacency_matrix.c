/** The graph's operations, with a search written as a loop. */
#include "adjacency_matrix.h"

#include <stdlib.h>

/** A graph without vertices, and with room for a fixed number of them. O(capacity squared). */
Status create(AdjacencyMatrix *graph, int capacity) {
    graph->capacity = capacity;
    graph->size = 0;
    graph->edge = calloc((size_t) capacity * (size_t) capacity, sizeof *graph->edge);
    graph->vertices = malloc((size_t) capacity * sizeof *graph->vertices);
    if (graph->edge == NULL || graph->vertices == NULL) {
        destroy(graph);
        return STATUS_NO_MEMORY;
    }
    return STATUS_OK;
}

void destroy(AdjacencyMatrix *graph) {
    free(graph->edge);
    free(graph->vertices);
    graph->edge = NULL;
    graph->vertices = NULL;
    graph->capacity = graph->size = 0;
}

static unsigned char *cell(const AdjacencyMatrix *graph, int a, int b) {
    return &graph->edge[(size_t) a * (size_t) graph->capacity + (size_t) b];
}

static int is_vertex(const AdjacencyMatrix *graph, int number) {
    return number >= 0 && number < graph->size;
}

/** Adds a vertex without edges; its number is the size before. O(1). */
Status add_vertex(AdjacencyMatrix *graph, const void *vertex) {
    if (graph->size == graph->capacity) {
        return STATUS_OVERFLOW;
    }
    graph->vertices[graph->size++] = vertex;
    return STATUS_OK;
}

static Status set(AdjacencyMatrix *graph, int a, int b, unsigned char value) {
    if (!is_vertex(graph, a) || !is_vertex(graph, b)) {
        return STATUS_NO_SUCH_VERTEX;
    }
    *cell(graph, a, b) = *cell(graph, b, a) = value;
    return STATUS_OK;
}

/** O(1). */
Status add_edge(AdjacencyMatrix *graph, int a, int b) {
    return set(graph, a, b, 1);
}

/** O(1). */
Status remove_edge(AdjacencyMatrix *graph, int a, int b) {
    return set(graph, a, b, 0);
}

/** A single look into the table. O(1). */
int has_edge(const AdjacencyMatrix *graph, int a, int b) {
    return is_vertex(graph, a) && is_vertex(graph, b) && *cell(graph, a, b);
}

/** All vertices that have an edge with this one. The whole row is read, so O(n). */
Status neighbours(const AdjacencyMatrix *graph, int vertex, int *found, int *n) {
    *n = 0;
    if (!is_vertex(graph, vertex)) {
        return STATUS_NO_SUCH_VERTEX;
    }
    for (int other = 0; other < graph->size; other++) {
        if (*cell(graph, vertex, other)) {
            found[(*n)++] = other;
        }
    }
    return STATUS_OK;
}

/**
 * All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and
 * back only when there is none. Each row is read once, so O(n squared).
 */
Status reachable_from(const AdjacencyMatrix *graph, int start, int *order, int *n) {
    *n = 0;
    if (!is_vertex(graph, start)) {
        return STATUS_NO_SUCH_VERTEX;
    }
    size_t size = (size_t) graph->size;
    unsigned char *seen = calloc(size, sizeof *seen);
    int *way = malloc(size * sizeof *way);              /* the vertices on the way from the start to here */
    int *next = calloc(size, sizeof *next);             /* the column to look at next, for each vertex */
    Status status = STATUS_NO_MEMORY;
    if (seen != NULL && way != NULL && next != NULL) {
        int length = 1;
        seen[start] = 1;
        order[(*n)++] = way[0] = start;
        while (length > 0) {
            int vertex = way[length - 1];
            if (next[vertex] == graph->size) {
                length--;                               /* the whole row has been read: one step back */
                continue;
            }
            int other = next[vertex]++;
            if (*cell(graph, vertex, other) && !seen[other]) {
                seen[other] = 1;
                order[(*n)++] = way[length++] = other;
            }
        }
        status = STATUS_OK;
    }
    free(seen);
    free(way);
    free(next);
    return status;
}

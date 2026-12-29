/** The graph's operations, with a recursive depth-first search. */
#include "adjacency_list.h"

#include <stdlib.h>

void create(AdjacencyList *graph) {
    graph->capacity = graph->size = graph->edges = 0;
    graph->vertices = NULL;
    graph->first = NULL;
}

void destroy(AdjacencyList *graph) {
    for (int i = 0; i < graph->size; i++) {
        while (graph->first[i] != NULL) {
            struct edge *gone = graph->first[i];
            graph->first[i] = gone->next;
            free(gone);
        }
    }
    free(graph->first);
    free(graph->vertices);
    create(graph);
}

static int is_vertex(const AdjacencyList *graph, int number) {
    return number >= 0 && number < graph->size;
}

/** Adds a vertex without edges; its number is the size before. Average O(1), worst O(n) when the arrays grow. */
Status add_vertex(AdjacencyList *graph, const char *vertex) {
    if (graph->size == graph->capacity) {
        int more = graph->capacity == 0 ? 4 : 2 * graph->capacity;
        const char **vertices = realloc(graph->vertices, (size_t) more * sizeof *vertices);
        if (vertices == NULL) {
            return STATUS_NO_MEMORY;
        }
        graph->vertices = vertices;
        struct edge **first = realloc(graph->first, (size_t) more * sizeof *first);
        if (first == NULL) {
            return STATUS_NO_MEMORY;
        }
        graph->first = first;
        graph->capacity = more;
    }
    graph->vertices[graph->size] = vertex;
    graph->first[graph->size] = NULL;
    graph->size++;
    return STATUS_OK;
}

/** The pointer that points at an edge, or the empty one at the end of the list. */
static struct edge **find(const AdjacencyList *graph, int from, int to) {
    struct edge **place = &graph->first[from];
    while (*place != NULL && (*place)->to != to) {
        place = &(*place)->next;
    }
    return place;
}

/** Adds an edge at the end of a list. O(d) for d edges that begin there. */
Status add_edge(AdjacencyList *graph, int from, int to) {
    if (!is_vertex(graph, from) || !is_vertex(graph, to)) {
        return STATUS_NO_SUCH_VERTEX;
    }
    struct edge **place = find(graph, from, to);
    if (*place != NULL) {
        return STATUS_ALREADY_IN;
    }
    struct edge *fresh = malloc(sizeof *fresh);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    fresh->to = to;
    fresh->next = NULL;
    *place = fresh;
    graph->edges++;
    return STATUS_OK;
}

/** Best O(1), average and worst O(d) for d edges that begin there. */
int has_edge(const AdjacencyList *graph, int from, int to) {
    return is_vertex(graph, from) && is_vertex(graph, to) && *find(graph, from, to) != NULL;
}

/** O(d) for d edges that begin there. */
Status remove_edge(AdjacencyList *graph, int from, int to) {
    if (!has_edge(graph, from, to)) {
        return STATUS_NOT_FOUND;
    }
    struct edge **place = find(graph, from, to);
    struct edge *gone = *place;
    *place = gone->next;
    free(gone);
    graph->edges--;
    return STATUS_OK;
}

/** Visits a vertex and then each new one that an edge leads to. */
static void visit(const AdjacencyList *graph, int vertex, unsigned char *seen, int *order, int *n) {
    seen[vertex] = 1;
    order[(*n)++] = vertex;
    for (const struct edge *e = graph->first[vertex]; e != NULL; e = e->next) {
        if (!seen[e->to]) {
            visit(graph, e->to, seen, order, n);
        }
    }
}

/**
 * All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and
 * back only when there is none. Each vertex and each edge is met once, so O(n + e) for n vertices and e edges.
 */
Status reachable_from(const AdjacencyList *graph, int start, int *order, int *n) {
    *n = 0;
    if (!is_vertex(graph, start)) {
        return STATUS_NO_SUCH_VERTEX;
    }
    size_t size = (size_t) graph->size;
    unsigned char *seen = calloc(size, sizeof *seen);
    if (seen == NULL) {
        return STATUS_NO_MEMORY;
    }
    visit(graph, start, seen, order, n);
    free(seen);
    return STATUS_OK;
}

/**
 * The fewest edges from a vertex to each other one, or -1 where no way leads: a breadth-first search, which looks at
 * all vertices one edge away, then two, then three. The queue is an array, since each vertex enters it only once.
 * O(n + e).
 */
Status distances_from(const AdjacencyList *graph, int start, int *distance) {
    if (!is_vertex(graph, start)) {
        return STATUS_NO_SUCH_VERTEX;
    }
    int *queue = malloc((size_t) graph->size * sizeof *queue);
    if (queue == NULL) {
        return STATUS_NO_MEMORY;
    }
    for (int i = 0; i < graph->size; i++) {
        distance[i] = -1;
    }
    int in = 0;
    distance[start] = 0;
    queue[in++] = start;
    for (int out = 0; out < in; out++) {
        for (const struct edge *e = graph->first[queue[out]]; e != NULL; e = e->next) {
            if (distance[e->to] == -1) {
                distance[e->to] = distance[queue[out]] + 1;
                queue[in++] = e->to;
            }
        }
    }
    free(queue);
    return STATUS_OK;
}

/**
 * A graph that keeps, for each vertex, a linked list of the edges that begin there.
 *
 * The vertices are numbered from 0 in the order they come in. The edges have a direction: an edge from a to b says
 * nothing about the way from b to a. Only edges that exist take up space. The graph stores the addresses of the
 * vertices, which may be anything, and which the caller keeps.
 */
#ifndef ADJACENCY_LIST_H
#define ADJACENCY_LIST_H

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_IN,
    STATUS_NOT_FOUND,
    STATUS_NO_SUCH_VERTEX,
    STATUS_NO_MEMORY
} Status;

struct edge {
    int to;                         /* the number of the vertex where the edge ends */
    struct edge *next;
};

typedef struct {
    int capacity;
    int size;
    int edges;
    const void **vertices;
    struct edge **first;            /* the first edge of each vertex */
} AdjacencyList;

void   create(AdjacencyList *graph);
void   destroy(AdjacencyList *graph);
Status add_vertex(AdjacencyList *graph, const void *vertex);
Status add_edge(AdjacencyList *graph, int from, int to);
Status remove_edge(AdjacencyList *graph, int from, int to);
int    has_edge(const AdjacencyList *graph, int from, int to);

/* These two write to arrays with room for graph->size numbers. */
Status reachable_from(const AdjacencyList *graph, int start, int *order, int *n);
Status distances_from(const AdjacencyList *graph, int start, int *distance);

#endif

/**
 * A graph as a table: one row and one column for each vertex, and a mark in each cell whose two vertices have an
 * edge between them.
 *
 * The vertices are numbered from 0 in the order they come in. The edges have no direction, so each one is marked
 * twice: in the row of the one vertex and in the row of the other. The graph stores the addresses of the
 * vertices, which may be anything, and which the caller keeps.
 */
#ifndef ADJACENCY_MATRIX_H
#define ADJACENCY_MATRIX_H

typedef enum {
    STATUS_OK,
    STATUS_OVERFLOW,
    STATUS_NO_SUCH_VERTEX,
    STATUS_NO_MEMORY
} Status;

typedef struct {
    int capacity;
    int size;
    unsigned char *edge;            /* capacity rows of capacity cells, one after another */
    const void **vertices;
} AdjacencyMatrix;

Status create(AdjacencyMatrix *graph, int capacity);
void   destroy(AdjacencyMatrix *graph);
Status add_vertex(AdjacencyMatrix *graph, const void *vertex);
Status add_edge(AdjacencyMatrix *graph, int a, int b);
Status remove_edge(AdjacencyMatrix *graph, int a, int b);
int    has_edge(const AdjacencyMatrix *graph, int a, int b);

/* These write numbers of vertices to an array with room for graph->size of them, and count them in n. */
Status neighbours(const AdjacencyMatrix *graph, int vertex, int *found, int *n);
Status reachable_from(const AdjacencyMatrix *graph, int start, int *order, int *n);

#endif

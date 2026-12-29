/**
 * A graph as one list of all its edges, each with its length.
 *
 * The vertices are numbered from 0 in the order they come in. The edges have no direction, and stand in one array, in
 * no special order until they are sorted by their length. The graph stores the addresses of the
 * vertices, which may be anything, and which the caller keeps.
 */
#ifndef EDGE_LIST_H
#define EDGE_LIST_H

typedef enum {
    STATUS_OK,
    STATUS_NOT_FOUND,
    STATUS_NO_SUCH_VERTEX,
    STATUS_NO_MEMORY
} Status;

/** An edge between two vertices, which are given by their numbers, and its length. */
typedef struct {
    int a;
    int b;
    int length;
} Edge;

typedef struct {
    const void **vertices;
    int size;
    int capacity;
    Edge *edges;
    int edge_count;
    int edge_capacity;
} EdgeList;

void   create(EdgeList *graph);
void   destroy(EdgeList *graph);
Status add_vertex(EdgeList *graph, const void *vertex);
Status add_edge(EdgeList *graph, int a, int b, int length);
int    find_edge(const EdgeList *graph, int a, int b);          /* its place in the list, or -1 */
Status remove_edge(EdgeList *graph, int a, int b);
void   sort_by_length(EdgeList *graph);

/* Writes the edges to an array with room for one less than there are vertices, and counts them in n. */
Status shortest_network(EdgeList *graph, Edge *network, int *n);

#endif

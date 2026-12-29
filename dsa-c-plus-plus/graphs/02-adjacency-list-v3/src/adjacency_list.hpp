/**
 * A graph that keeps, for each vertex, a linked list of the edges that begin there.
 *
 * The vertices are numbered from 0 in the order they come in. The edges have a direction: an edge from a to b says
 * nothing about the way from b to a. Only edges that exist take up space.
 *
 * The vertex type needs a default value, because new V[n] fills every place.
 */
#ifndef ADJACENCY_LIST_HPP
#define ADJACENCY_LIST_HPP

#include <stdexcept>

template <typename V>
class AdjacencyList {
public:
    struct Edge {
        int to;                     /* the number of the vertex where the edge ends */
        Edge *next = nullptr;
    };

    AdjacencyList() = default;

    ~AdjacencyList() {
        for (int i = 0; i < count; i++) {
            while (first[i] != nullptr) {
                Edge *gone = first[i];
                first[i] = gone->next;
                delete gone;
            }
        }
        delete[] first;
        delete[] vertices;
    }

    AdjacencyList(const AdjacencyList &) = delete;
    AdjacencyList &operator=(const AdjacencyList &) = delete;

    int size() const {
        return count;
    }

    int edges() const {
        return edge_count;
    }

    /** Adds a vertex without edges, and returns its number. Average O(1), worst O(n) when the arrays have to grow. */
    int add_vertex(const V &vertex) {
        if (count == capacity) {
            int more = capacity == 0 ? 4 : 2 * capacity;
            V *more_vertices = new V[more];
            Edge **more_first = new Edge *[more]();
            for (int i = 0; i < count; i++) {
                more_vertices[i] = vertices[i];
                more_first[i] = first[i];
            }
            delete[] vertices;
            delete[] first;
            vertices = more_vertices;
            first = more_first;
            capacity = more;
        }
        vertices[count] = vertex;
        return count++;
    }

    const V &vertex(int number) const {
        check(number);
        return vertices[number];
    }

    /** The first edge that begins at a vertex, or nullptr; the others follow behind it. */
    const Edge *first_edge(int vertex) const {
        check(vertex);
        return first[vertex];
    }

    /** Adds an edge at the end of a list. False if it was there already. O(d) for d edges that begin there. */
    bool add_edge(int from, int to) {
        Edge **place = find(from, to);
        if (*place != nullptr) {
            return false;
        }
        *place = new Edge{to};
        edge_count++;
        return true;
    }

    /** Best O(1), average and worst O(d) for d edges that begin there. */
    bool has_edge(int from, int to) const {
        return *find(from, to) != nullptr;
    }

    /** False if there was no such edge. O(d) for d edges that begin there. */
    bool remove_edge(int from, int to) {
        Edge **place = find(from, to);
        Edge *gone = *place;
        if (gone == nullptr) {
            return false;
        }
        *place = gone->next;
        delete gone;
        edge_count--;
        return true;
    }

    /**
     * All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and
     * back only when there is none. Their numbers are written to order, which needs room for size() of them; returns
     * how many there are. Each vertex and each edge is met once, so O(n + e) for n vertices and e edges.
     */
    int reachable_from(int start, int *order) const {
        check(start);
        bool *seen = new bool[count]();
        int *way = new int[count];              /* the vertices on the way from the start to here */
        Edge **next = new Edge *[count];        /* the edge to look at next, for each vertex on the way */
        seen[start] = true;
        order[0] = way[0] = start;
        next[start] = first[start];
        int visited = 1, length = 1;
        while (length > 0) {
            int vertex = way[length - 1];
            const Edge *e = next[vertex];
            if (e == nullptr) {
                length--;                       /* no edge is left here: one step back */
                continue;
            }
            next[vertex] = e->next;
            if (!seen[e->to]) {
                seen[e->to] = true;
                order[visited++] = way[length++] = e->to;
                next[e->to] = first[e->to];
            }
        }
        delete[] way;
        delete[] next;
        delete[] seen;
        return visited;
    }

    /**
     * Writes to distance the fewest edges from a vertex to each other one, or -1 where no way leads: a breadth-first
     * search, which looks at all vertices one edge away, then two, then three. The queue is an array, since each
     * vertex enters it only once. O(n + e).
     */
    void distances_from(int start, int *distance) const {
        check(start);
        for (int i = 0; i < count; i++) {
            distance[i] = -1;
        }
        int *queue = new int[count];
        int in = 0;
        distance[start] = 0;
        queue[in++] = start;
        for (int out = 0; out < in; out++) {
            for (const Edge *e = first[queue[out]]; e != nullptr; e = e->next) {
                if (distance[e->to] == -1) {
                    distance[e->to] = distance[queue[out]] + 1;
                    queue[in++] = e->to;
                }
            }
        }
        delete[] queue;
    }

private:
    /** The pointer that points at an edge, or the empty one at the end of the list. */
    Edge **find(int from, int to) const {
        check(from);
        check(to);
        Edge **place = &first[from];
        while (*place != nullptr && (*place)->to != to) {
            place = &(*place)->next;
        }
        return place;
    }

    void check(int number) const {
        if (number < 0 || number >= count) {
            throw std::out_of_range("no such vertex");
        }
    }

    V *vertices = nullptr;
    Edge **first = nullptr;         /* the first edge of each vertex */
    int capacity = 0;
    int count = 0;
    int edge_count = 0;
};

#endif

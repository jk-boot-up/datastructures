/**
 * A graph as one list of all its edges, each with its length.
 *
 * The vertices are numbered from 0 in the order they come in. The edges have no direction, and stand in one array, in
 * no special order until they are sorted by their length.
 *
 * The vertex type needs a default value, because new V[capacity] fills every place.
 */
#ifndef EDGE_LIST_HPP
#define EDGE_LIST_HPP

#include <stdexcept>

/** An edge between two vertices, which are given by their numbers, and its length. */
struct Edge {
    int a = 0;
    int b = 0;
    int length = 0;
};

template <typename V>
class EdgeList {
public:
    explicit EdgeList(int capacity) : capacity(capacity), vertices(new V[capacity]) {
    }

    ~EdgeList() {
        delete[] vertices;
        delete[] list;
    }

    EdgeList(const EdgeList &) = delete;
    EdgeList &operator=(const EdgeList &) = delete;

    int size() const {
        return count;
    }

    int edges() const {
        return edge_count;
    }

    /** Returns the number of the new vertex. O(1). */
    int add_vertex(const V &vertex) {
        if (count == capacity) {
            throw std::overflow_error("overflow: there is no room for another vertex");
        }
        vertices[count] = vertex;
        return count++;
    }

    const V &vertex(int number) const {
        check(number, count);
        return vertices[number];
    }

    const Edge &edge(int place) const {
        check(place, edge_count);
        return list[place];
    }

    /** One more entry at the end. Average O(1), worst O(e) when the array has to grow. */
    void add_edge(int a, int b, int length) {
        check(a, count);
        check(b, count);
        if (edge_count == room) {
            room = room == 0 ? 4 : 2 * room;
            Edge *more = new Edge[room];
            for (int i = 0; i < edge_count; i++) {
                more[i] = list[i];
            }
            delete[] list;
            list = more;
        }
        list[edge_count++] = {a, b, length};
    }

    /** The place of an edge in the list, or -1. The list is read from the front, so O(e). */
    int find(int a, int b) const {
        for (int i = 0; i < edge_count; i++) {
            const Edge &e = list[i];
            if ((e.a == a && e.b == b) || (e.a == b && e.b == a)) {
                return i;
            }
        }
        return -1;
    }

    /** The last edge takes the empty place. False if there was no such edge. O(e) to find it, then O(1). */
    bool remove_edge(int a, int b) {
        int place = find(a, b);
        if (place == -1) {
            return false;
        }
        list[place] = list[--edge_count];
        return true;
    }

    /**
     * Puts the shortest edge first: a heap sort. The list is made a heap with the longest edge in front, which then
     * changes places with the last one, again and again. O(e log e), without extra space.
     */
    void sort_by_length() {
        for (int i = edge_count / 2 - 1; i >= 0; i--) {
            sink(i, edge_count);
        }
        for (int last = edge_count - 1; last > 0; last--) {
            Edge longest = list[0];
            list[0] = list[last];
            list[last] = longest;
            sink(0, last);
        }
    }

    /**
     * The shortest edges that connect everything that can be connected. They are written to network, which needs room
     * for one less than there are vertices; returns how many there are. The list is sorted, and then each edge is
     * taken whose two ends are not connected yet. Every vertex has the number of its group, and when two groups are
     * connected, one of them gets the number of the other. O(e log e + n squared).
     */
    int shortest_network(Edge *network) {
        sort_by_length();
        int *group = new int[count];
        for (int i = 0; i < count; i++) {
            group[i] = i;
        }
        int taken = 0;
        for (int i = 0; i < edge_count; i++) {
            int one = group[list[i].a], other = group[list[i].b];
            if (one == other) {
                continue;                       /* these two are connected already */
            }
            network[taken++] = list[i];
            for (int k = 0; k < count; k++) {
                if (group[k] == other) {
                    group[k] = one;
                }
            }
        }
        delete[] group;
        return taken;
    }

private:
    void sink(int place, int end) {
        Edge edge = list[place];
        while (2 * place + 1 < end) {
            int below = 2 * place + 1;
            if (below + 1 < end && list[below + 1].length > list[below].length) {
                below++;
            }
            if (list[below].length <= edge.length) {
                break;
            }
            list[place] = list[below];
            place = below;
        }
        list[place] = edge;
    }

    static void check(int number, int end) {
        if (number < 0 || number >= end) {
            throw std::out_of_range("no such vertex or edge");
        }
    }

    int capacity;
    V *vertices;
    int count = 0;
    Edge *list = nullptr;
    int room = 0;
    int edge_count = 0;
};

#endif

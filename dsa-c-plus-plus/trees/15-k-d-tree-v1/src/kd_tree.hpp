/**
 * A k-d tree: a search tree for places, which have more than one number each. The k is how many numbers; here it
 * is two, x and y.
 *
 * The rows take turns. The top node divides the map by x, the nodes below it by y, the next ones by x again. To
 * find the nearest stop, go to the side where you are standing, and look at the other side of a line only when
 * the line is closer than the best stop so far.
 *
 * Taking a stop out is awkward, because each node divides the map for all below it. Most programs build the tree
 * again instead, and so this one has no removal.
 *
 * Written with loops. The sides left for later wait in a vector, which needs one place for each row.
 */
#ifndef KD_TREE_HPP
#define KD_TREE_HPP

#include <string>
#include <vector>

/** A bus stop: its name, and its place on the map. */
struct Stop {
    std::string name;
    int x;
    int y;
};

class KdTree {
public:
    struct Node {
        Stop stop;
        bool by_x;                  /* true when x decides the side, otherwise y does */
        Node *left = nullptr;       /* the stops with a smaller x, or a smaller y */
        Node *right = nullptr;
    };

    KdTree() = default;
    ~KdTree();

    KdTree(const KdTree &) = delete;
    KdTree &operator=(const KdTree &) = delete;

    const Node *root() const {
        return top;
    }

    int size() const {
        return count;
    }

    /** The number of rows, which is the length of the longest way down. */
    int rows() const {
        return height;
    }

    /** Adds a stop. False if there is one in the same place. Average O(log n), worst O(n). */
    bool insert(const Stop &stop);

    /** Adds many stops, the middle one first, so that an empty tree gets as few rows as possible. O(n log n). */
    void insert_balanced(std::vector<Stop> stops);

    /** The stop nearest to a place, or nullptr when there are no stops. Average O(log n), worst O(n). */
    const Stop *nearest(int x, int y) const;

    /** The names of the stops inside a rectangle, its edges included, separated by commas. O(sqrt(n) + k) for k stops in a low tree. */
    std::string inside(int from_x, int to_x, int from_y, int to_y) const;

private:
    Node *top = nullptr;
    int count = 0;
    int height = 0;
};

#endif

/**
 * A segment tree: the sum of every pair of neighbours, of every pair of those pairs, and so on up to one sum
 * for everything.
 *
 * Any stretch of values is made of a few of these ready sums, so a question about it never reads all the
 * values. A new value changes only the sums above it, one in each row. The same tree also keeps the largest
 * value of each stretch, which running totals cannot do.
 *
 * The nodes are in an array: the top is node 1, and below node i are nodes 2i and 2i + 1.
 *
 * Written recursively: a node asks the two halves below it. Every call goes one row down, so the calls are only
 * as deep as the tree has rows, and cannot overflow the call stack.
 */
#ifndef SEGMENT_TREE_HPP
#define SEGMENT_TREE_HPP

#include <vector>

class SegmentTree {
public:
    /** Builds the tree from the values. O(n). */
    explicit SegmentTree(const std::vector<int> &values);

    /** The number of values. */
    int size() const {
        return count;
    }

    /** The number of places in the lowest row: a power of two, at least size. */
    int leaves() const {
        return places;
    }

    /** The sum kept in a node: 1 is the top, and the lowest row starts at leaves(). */
    long long sum_at(int node) const {
        return nodes[static_cast<size_t>(node)].sum;
    }

    /** Puts a new value in place i, and corrects one sum in each row above. O(log n). */
    void set(int i, int value);

    /** The sum of the values from one place to another, both included. O(log n). */
    long long sum(int from, int to) const;

    /** The largest of the values from one place to another, both included. O(log n). */
    int largest(int from, int to) const;

private:
    struct Node {
        long long sum;
        int largest;
    };

    int count;
    int places = 1;
    std::vector<Node> nodes;

    static Node combined(const Node &a, const Node &b);
    void check(int from, int to) const;
    Node stretch(int from, int to) const;
    void build(size_t node, const std::vector<int> &values);
    void set_below(size_t node, int first, int last, int i, int value);
    Node stretch_below(size_t node, int first, int last, int from, int to) const;
};

#endif

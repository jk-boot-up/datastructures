/** The segment tree's operations, written recursively. */
#include "segment_tree.hpp"

#include <algorithm>
#include <climits>
#include <stdexcept>

/** Works a node out from the two below it. */
SegmentTree::Node SegmentTree::combined(const Node &a, const Node &b) {
    return {a.sum + b.sum, std::max(a.largest, b.largest)};
}

void SegmentTree::check(int from, int to) const {
    if (from < 0 || to >= count || from > to) {
        throw std::out_of_range("there are no such places");
    }
}

SegmentTree::SegmentTree(const std::vector<int> &values) : count(static_cast<int>(values.size())) {
    if (values.empty()) {
        throw std::invalid_argument("a segment tree needs at least one value");
    }
    while (places < count) {
        places *= 2;
    }
    nodes.assign(2 * static_cast<size_t>(places), {0, INT_MIN});        /* a place without a value changes no answer */
    build(1, values);
}

void SegmentTree::build(size_t node, const std::vector<int> &values) {
    size_t lowest = static_cast<size_t>(places);
    if (node >= lowest) {                       /* base case: the lowest row holds the values themselves */
        if (node - lowest < values.size()) {
            nodes[node] = {values[node - lowest], values[node - lowest]};
        }
        return;
    }
    build(2 * node, values);
    build(2 * node + 1, values);
    nodes[node] = combined(nodes[2 * node], nodes[2 * node + 1]);
}

void SegmentTree::set(int i, int value) {
    check(i, i);
    set_below(1, 0, places - 1, i, value);
}

void SegmentTree::set_below(size_t node, int first, int last, int i, int value) {
    if (first == last) {
        nodes[node] = {value, value};
        return;
    }
    int middle = (first + last) / 2;
    if (i <= middle) {
        set_below(2 * node, first, middle, i, value);
    } else {
        set_below(2 * node + 1, middle + 1, last, i, value);
    }
    nodes[node] = combined(nodes[2 * node], nodes[2 * node + 1]);
}

SegmentTree::Node SegmentTree::stretch(int from, int to) const {
    check(from, to);
    return stretch_below(1, 0, places - 1, from, to);
}

/** The part of the answer that lies below a node, which covers the places from first to last. */
SegmentTree::Node SegmentTree::stretch_below(size_t node, int first, int last, int from, int to) const {
    if (from <= first && last <= to) {          /* base case: all of it is wanted, and its answer is ready */
        return nodes[node];
    }
    if (last < from || to < first) {            /* base case: nothing below this node is wanted */
        return {0, INT_MIN};
    }
    int middle = (first + last) / 2;
    return combined(stretch_below(2 * node, first, middle, from, to), stretch_below(2 * node + 1, middle + 1, last, from, to));
}

long long SegmentTree::sum(int from, int to) const {
    return stretch(from, to).sum;
}

int SegmentTree::largest(int from, int to) const {
    return stretch(from, to).largest;
}

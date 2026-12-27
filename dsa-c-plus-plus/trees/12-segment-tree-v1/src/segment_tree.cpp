/** The segment tree's operations, written with loops. */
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
    for (size_t i = 0; i < values.size(); i++) {        /* the lowest row holds the values themselves */
        nodes[static_cast<size_t>(places) + i] = {values[i], values[i]};
    }
    for (size_t node = static_cast<size_t>(places) - 1; node >= 1; node--) {
        nodes[node] = combined(nodes[2 * node], nodes[2 * node + 1]);
    }
}

void SegmentTree::set(int i, int value) {
    check(i, i);
    size_t node = static_cast<size_t>(places + i);
    nodes[node] = {value, value};
    for (node /= 2; node >= 1; node /= 2) {
        nodes[node] = combined(nodes[2 * node], nodes[2 * node + 1]);
    }
}

SegmentTree::Node SegmentTree::stretch(int from, int to) const {
    check(from, to);
    Node answer = {0, INT_MIN};
    size_t left = static_cast<size_t>(places + from), right = static_cast<size_t>(places + to);
    while (left <= right) {
        if (left % 2 == 1) {                    /* the node above also covers a value before the first */
            answer = combined(answer, nodes[left++]);
        }
        if (right % 2 == 0) {                   /* the node above also covers a value after the last */
            answer = combined(answer, nodes[right--]);
        }
        left /= 2;
        right /= 2;
    }
    return answer;
}

long long SegmentTree::sum(int from, int to) const {
    return stretch(from, to).sum;
}

int SegmentTree::largest(int from, int to) const {
    return stretch(from, to).largest;
}

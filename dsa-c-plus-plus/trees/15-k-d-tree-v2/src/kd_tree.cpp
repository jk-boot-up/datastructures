/** The k-d tree's operations, written recursively. */
#include "kd_tree.hpp"

#include <algorithm>

using Node = KdTree::Node;

/** Deletes every node with a loop: left nodes are turned up to the top until the top has only a right one. */
KdTree::~KdTree() {
    while (top != nullptr) {
        if (top->left != nullptr) {
            Node *left = top->left;
            top->left = left->right;
            left->right = top;
            top = left;
        } else {
            Node *right = top->right;
            delete top;
            top = right;
        }
    }
}

/** By x, and by y when they are equal; or the other way round. */
static bool is_before(const Stop &a, const Stop &b, bool by_x) {
    if (by_x) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    }
    return a.y != b.y ? a.y < b.y : a.x < b.x;
}

/** How far a place is from the line of a node; below 0 on the left side. */
static long long gap_to(const Node *node, int x, int y) {
    return node->by_x ? static_cast<long long>(x) - node->stop.x : static_cast<long long>(y) - node->stop.y;
}

/** The distance multiplied by itself, which is enough to compare two distances. */
static long long distance(const Node *node, int x, int y) {
    long long dx = static_cast<long long>(x) - node->stop.x, dy = static_cast<long long>(y) - node->stop.y;
    return dx * dx + dy * dy;
}

/** The part of a map with these edges, which are included. */
struct Area {
    int from_x, to_x, from_y, to_y;

    bool has(const Stop &stop) const {
        return from_x <= stop.x && stop.x <= to_x && from_y <= stop.y && stop.y <= to_y;
    }

    bool reaches_left(const Node *node) const {
        return node->by_x ? from_x <= node->stop.x : from_y <= node->stop.y;
    }

    bool reaches_right(const Node *node) const {
        return node->by_x ? node->stop.x <= to_x : node->stop.y <= to_y;
    }
};

static void list(const Stop &stop, std::string &out) {
    out += (out.empty() ? "" : ", ") + stop.name;
}

/** Adds a stop from a place on. Returns its row, or 0 if there is a stop in the same place. */
static int insert_below(Node *&place, const Stop &stop, bool by_x, int row) {
    if (place == nullptr) {                     /* base case: an empty place takes the new node */
        place = new Node{stop, by_x};
        return row;
    }
    if (is_before(stop, place->stop, by_x)) {
        return insert_below(place->left, stop, !by_x, row + 1);
    }
    if (is_before(place->stop, stop, by_x)) {
        return insert_below(place->right, stop, !by_x, row + 1);
    }
    return 0;
}

bool KdTree::insert(const Stop &stop) {
    int row = insert_below(top, stop, true, 1);
    count += row > 0;
    height = std::max(height, row);
    return row > 0;
}

/** Adds the stops in the places from first up to, but not including, last. */
static void insert_part(KdTree &tree, Stop *first, Stop *last, bool by_x) {
    if (first == last) {
        return;
    }
    Stop *middle = first + (last - first) / 2;
    std::nth_element(first, middle, last, [by_x](const Stop &a, const Stop &b) { return is_before(a, b, by_x); });
    tree.insert(*middle);
    insert_part(tree, first, middle, !by_x);
    insert_part(tree, middle + 1, last, !by_x);
}

void KdTree::insert_balanced(std::vector<Stop> stops) {
    insert_part(*this, stops.data(), stops.data() + stops.size(), true);
}

/** The nearest of the best stop so far and all those from this node on. */
static const Node *nearest_below(const Node *node, int x, int y, const Node *best) {
    if (node == nullptr) {
        return best;
    }
    if (best == nullptr || distance(node, x, y) < distance(best, x, y)) {
        best = node;
    }
    long long gap = gap_to(node, x, y);
    best = nearest_below(gap < 0 ? node->left : node->right, x, y, best);
    if (gap * gap < distance(best, x, y)) {     /* the line is closer than the best stop */
        best = nearest_below(gap < 0 ? node->right : node->left, x, y, best);
    }
    return best;
}

const Stop *KdTree::nearest(int x, int y) const {
    const Node *best = nearest_below(top, x, y, nullptr);
    return best == nullptr ? nullptr : &best->stop;
}

static void list_inside(const Node *node, const Area &area, std::string &out) {
    if (node == nullptr) {
        return;
    }
    if (area.has(node->stop)) {
        list(node->stop, out);
    }
    if (area.reaches_left(node)) {
        list_inside(node->left, area, out);
    }
    if (area.reaches_right(node)) {
        list_inside(node->right, area, out);
    }
}

std::string KdTree::inside(int from_x, int to_x, int from_y, int to_y) const {
    std::string out;
    list_inside(top, {from_x, to_x, from_y, to_y}, out);
    return out;
}

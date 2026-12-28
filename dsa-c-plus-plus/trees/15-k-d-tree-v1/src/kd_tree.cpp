/** The k-d tree's operations, written with loops. */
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

bool KdTree::insert(const Stop &stop) {
    Node **place = &top;
    bool by_x = true;
    int row = 1;
    for (; *place != nullptr; by_x = !by_x, row++) {
        Node *node = *place;
        if (is_before(stop, node->stop, by_x)) {
            place = &node->left;
        } else if (is_before(node->stop, stop, by_x)) {
            place = &node->right;
        } else {
            return false;
        }
    }
    *place = new Node{stop, by_x};
    count++;
    height = std::max(height, row);
    return true;
}

void KdTree::insert_balanced(std::vector<Stop> stops) {
    struct Part {
        Stop *first, *last;                     /* last is just behind the part */
        bool by_x;
    };
    std::vector<Part> waiting = {{stops.data(), stops.data() + stops.size(), true}};
    while (!waiting.empty()) {
        Part part = waiting.back();
        waiting.pop_back();
        if (part.first == part.last) {
            continue;
        }
        Stop *middle = part.first + (part.last - part.first) / 2;
        std::nth_element(part.first, middle, part.last, [&part](const Stop &a, const Stop &b) { return is_before(a, b, part.by_x); });
        insert(*middle);
        waiting.push_back({middle + 1, part.last, !part.by_x});
        waiting.push_back({part.first, middle, !part.by_x});
    }
}

const Stop *KdTree::nearest(int x, int y) const {
    struct Side {
        const Node *node;
        long long gap;
    };
    std::vector<Side> others;                   /* the other sides of the lines, for later */
    const Node *best = nullptr, *node = top;
    while (node != nullptr) {
        if (best == nullptr || distance(node, x, y) < distance(best, x, y)) {
            best = node;
        }
        long long gap = gap_to(node, x, y);
        others.push_back({gap < 0 ? node->right : node->left, gap});
        node = gap < 0 ? node->left : node->right;
        while (node == nullptr && !others.empty()) {
            Side side = others.back();
            others.pop_back();
            if (side.gap * side.gap < distance(best, x, y)) {       /* the line is closer than the best stop */
                node = side.node;
            }
        }
    }
    return best == nullptr ? nullptr : &best->stop;
}

std::string KdTree::inside(int from_x, int to_x, int from_y, int to_y) const {
    Area area = {from_x, to_x, from_y, to_y};
    std::string out;
    std::vector<const Node *> waiting = {top};
    while (!waiting.empty()) {
        const Node *node = waiting.back();
        waiting.pop_back();
        if (node == nullptr) {
            continue;
        }
        if (area.has(node->stop)) {
            list(node->stop, out);
        }
        if (area.reaches_right(node)) {
            waiting.push_back(node->right);
        }
        if (area.reaches_left(node)) {
            waiting.push_back(node->left);
        }
    }
    return out;
}

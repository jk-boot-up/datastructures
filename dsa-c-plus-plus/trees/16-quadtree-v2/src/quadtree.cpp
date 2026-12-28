/** The quadtree's operations, written recursively. */
#include "quadtree.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

static Square checked(int side) {
    if (side < 1 || side > 1 << 30 || (side & (side - 1)) != 0) {
        throw std::invalid_argument("the side of the map must be a power of two");
    }
    return {0, 0, side};
}

Quadtree::Quadtree(int side) : top(checked(side)) {
}

/** Which quarter a place is in. */
static size_t quarter_of(const Square &square, int x, int y) {
    int half = square.side / 2;
    return (x < square.x + half ? 0 : 1) + (y < square.y + half ? 0 : 2);
}

static void add(Square &square, Tree tree) {
    square.trees.push_back(std::move(tree));
    square.count++;
}

/** Makes four quarters, and moves each tree to its own. */
static void split(Square &square) {
    int x = square.x, y = square.y, half = square.side / 2;
    square.quarters = {{x, y, half}, {x + half, y, half}, {x, y + half, half}, {x + half, y + half, half}};
    for (Tree &tree : square.trees) {
        size_t quarter = quarter_of(square, tree.x, tree.y);
        add(square.quarters[quarter], std::move(tree));
    }
    square.trees.clear();
}

static const Tree *find_here(const Square &square, int x, int y) {
    for (const Tree &tree : square.trees) {
        if (tree.x == x && tree.y == y) {
            return &tree;
        }
    }
    return nullptr;
}

/** Puts the last tree of the square in the place of the one that goes. */
static void take_out(Square &square, int x, int y) {
    size_t i = 0;
    while (square.trees[i].x != x || square.trees[i].y != y) {
        i++;
    }
    std::swap(square.trees[i], square.trees.back());
    square.trees.pop_back();
    square.count--;
}

static void list_here(const Square &square, const Area &area, std::string &out) {
    for (const Tree &tree : square.trees) {
        if (area.has(tree)) {
            out += (out.empty() ? "" : ", ") + tree.name;
        }
    }
}

static int count_here(const Square &square, const Area &area) {
    return static_cast<int>(std::count_if(square.trees.begin(), square.trees.end(), [&area](const Tree &tree) { return area.has(tree); }));
}

static const Tree *find_below(const Square &square, int x, int y) {
    if (!square.is_split()) {                   /* base case: a square that holds its trees itself */
        return find_here(square, x, y);
    }
    return find_below(square.quarters[quarter_of(square, x, y)], x, y);
}

const Tree *Quadtree::at(int x, int y) const {
    return find_below(top, x, y);
}

static void insert_below(Square &square, const Tree &tree) {
    if (!square.is_split() && square.count < Square::ROOM) {        /* base case: there is room */
        add(square, tree);
        return;
    }
    if (!square.is_split()) {
        split(square);
    }
    insert_below(square.quarters[quarter_of(square, tree.x, tree.y)], tree);
    square.count++;
}

bool Quadtree::insert(const Tree &tree) {
    if (tree.x < 0 || tree.x >= top.side || tree.y < 0 || tree.y >= top.side) {
        throw std::out_of_range("the place is not on the map");
    }
    if (at(tree.x, tree.y) != nullptr) {
        return false;
    }
    insert_below(top, tree);
    return true;
}

static void remove_below(Square &square, int x, int y) {
    if (!square.is_split()) {                   /* base case: the square that holds the tree */
        take_out(square, x, y);
        return;
    }
    remove_below(square.quarters[quarter_of(square, x, y)], x, y);
    square.count--;
    if (square.count <= Square::ROOM) {         /* few enough for one square again */
        std::vector<Square> quarters = std::move(square.quarters);
        square.quarters.clear();
        square.count = 0;
        for (Square &quarter : quarters) {      /* the quarters did the same before, so none of them is split */
            for (Tree &tree : quarter.trees) {
                add(square, std::move(tree));
            }
        }
    }
}

bool Quadtree::remove(int x, int y) {
    if (at(x, y) == nullptr) {
        return false;
    }
    remove_below(top, x, y);
    return true;
}

static void list_inside(const Square &square, const Area &area, std::string &out) {
    if (area.misses(square)) {
        return;
    }
    list_here(square, area, out);
    for (const Square &quarter : square.quarters) {
        list_inside(quarter, area, out);
    }
}

std::string Quadtree::inside(const Area &area) const {
    std::string out;
    list_inside(top, area, out);
    return out;
}

static int count_inside(const Square &square, const Area &area) {
    if (area.misses(square)) {
        return 0;
    }
    if (area.covers(square)) {
        return square.count;
    }
    int found = count_here(square, area);
    for (const Square &quarter : square.quarters) {
        found += count_inside(quarter, area);
    }
    return found;
}

int Quadtree::count(const Area &area) const {
    return count_inside(top, area);
}

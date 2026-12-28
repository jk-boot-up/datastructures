/** The quadtree's operations, written with loops. */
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

const Tree *Quadtree::at(int x, int y) const {
    const Square *square = &top;
    while (square->is_split()) {
        square = &square->quarters[quarter_of(*square, x, y)];
    }
    return find_here(*square, x, y);
}

bool Quadtree::insert(const Tree &tree) {
    if (tree.x < 0 || tree.x >= top.side || tree.y < 0 || tree.y >= top.side) {
        throw std::out_of_range("the place is not on the map");
    }
    if (at(tree.x, tree.y) != nullptr) {
        return false;
    }
    Square *square = &top;
    while (square->is_split() || square->count == Square::ROOM) {
        if (!square->is_split()) {
            split(*square);
        }
        square->count++;
        square = &square->quarters[quarter_of(*square, tree.x, tree.y)];
    }
    add(*square, tree);
    return true;
}

/** Lets the quarters of a square wait, the first one on top. */
static void push(const Square &square, std::vector<const Square *> &waiting) {
    for (size_t i = 4; i-- > 0; ) {
        waiting.push_back(&square.quarters[i]);
    }
}

/** Moves the trees of all quarters back into the square itself. */
static void gather(Square &square) {
    std::vector<Square> quarters = std::move(square.quarters);
    square.quarters.clear();
    square.count = 0;
    std::vector<const Square *> waiting;
    for (size_t i = 4; i-- > 0; ) {
        waiting.push_back(&quarters[i]);
    }
    while (!waiting.empty()) {
        const Square *part = waiting.back();
        waiting.pop_back();
        if (part->is_split()) {
            push(*part, waiting);
        }
        for (const Tree &tree : part->trees) {
            add(square, tree);
        }
    }
}

bool Quadtree::remove(int x, int y) {
    if (at(x, y) == nullptr) {
        return false;
    }
    Square *square = &top, *roomy = nullptr;    /* roomy is the largest square that has few enough trees now */
    while (square->is_split()) {
        square->count--;
        if (roomy == nullptr && square->count <= Square::ROOM) {
            roomy = square;
        }
        square = &square->quarters[quarter_of(*square, x, y)];
    }
    take_out(*square, x, y);
    if (roomy != nullptr) {
        gather(*roomy);
    }
    return true;
}

std::string Quadtree::inside(const Area &area) const {
    std::string out;
    std::vector<const Square *> waiting = {&top};
    while (!waiting.empty()) {
        const Square *square = waiting.back();
        waiting.pop_back();
        if (area.misses(*square)) {
            continue;
        }
        list_here(*square, area, out);
        if (square->is_split()) {
            push(*square, waiting);
        }
    }
    return out;
}

int Quadtree::count(const Area &area) const {
    int found = 0;
    std::vector<const Square *> waiting = {&top};
    while (!waiting.empty()) {
        const Square *square = waiting.back();
        waiting.pop_back();
        if (area.misses(*square)) {
            continue;
        }
        if (area.covers(*square)) {
            found += square->count;
            continue;
        }
        found += count_here(*square, area);
        if (square->is_split()) {
            push(*square, waiting);
        }
    }
    return found;
}

/**
 * A quadtree: a map cut into squares, with small squares only where there is much to see. Quad means four.
 *
 * The whole map is one square with room for four trees. When a fifth one comes, the square is split into four
 * quarters, and each tree moves to its own quarter. A quarter that gets too full is split in the same way. When
 * there are only four trees left in a split square, they move back together.
 *
 * To find the trees on a part of the map, leave out every square that does not touch that part.
 *
 * The side of the map is a power of two, so that it can be halved again and again. One place holds one tree, so a
 * square of 2 by 2 is never too full, and that is where the splitting ends, after at most 30 rows.
 *
 * Written with loops. The squares left for later wait in a vector.
 */
#ifndef QUADTREE_HPP
#define QUADTREE_HPP

#include <string>
#include <vector>

/** A tree in the park: its name, and its place on the map. */
struct Tree {
    std::string name;
    int x;
    int y;
};

/** A square of the map. It holds up to four trees itself, or it is split into four quarters that hold them. */
struct Square {
    static constexpr int ROOM = 4;

    int x, y, side;
    int count = 0;                      /* the trees in the whole square, those in its quarters included */
    std::vector<Tree> trees = {};
    std::vector<Square> quarters = {};  /* south-west, south-east, north-west, north-east; or none */

    bool is_split() const {
        return !quarters.empty();
    }
};

/** A part of the map, such as the part on a screen. Its edges are included. */
struct Area {
    int from_x, to_x, from_y, to_y;

    bool has(const Tree &tree) const {
        return from_x <= tree.x && tree.x <= to_x && from_y <= tree.y && tree.y <= to_y;
    }

    /** True when no place of the square is in this area. */
    bool misses(const Square &square) const {
        return square.x + square.side <= from_x || to_x < square.x || square.y + square.side <= from_y || to_y < square.y;
    }

    /** True when the whole square is in this area. */
    bool covers(const Square &square) const {
        return from_x <= square.x && square.x + square.side - 1 <= to_x && from_y <= square.y && square.y + square.side - 1 <= to_y;
    }
};

class Quadtree {
public:
    /** side is the width and the height of the map. Throws std::invalid_argument if it is not a power of two. */
    explicit Quadtree(int side);

    const Square &root() const {
        return top;
    }

    int size() const {
        return top.count;
    }

    /** The tree at a place, or nullptr. Good until the next change. Average O(log n), worst O(log s) for a map with a side of s. */
    const Tree *at(int x, int y) const;

    /**
     * Adds a tree. False if there is one in the same place. Throws std::out_of_range if the place is not on the map.
     * Average O(log n), worst O(log s).
     */
    bool insert(const Tree &tree);

    /** Takes the tree at a place away. False if there is none. Average O(log n), worst O(log s). */
    bool remove(int x, int y);

    /** The names of the trees in an area, separated by commas. It opens only squares that touch the area. */
    std::string inside(const Area &area) const;

    /** How many trees are in an area. A square that is wholly in the area knows its number, and stays closed. */
    int count(const Area &area) const;

private:
    Square top;
};

#endif

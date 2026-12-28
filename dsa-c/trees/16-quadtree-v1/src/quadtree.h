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
 * square of 2 by 2 is never too full, and that is where the splitting ends.
 *
 * Written with loops. The squares left for later wait in an array.
 *
 * The map copies each tree, but not the letters of its name, which the caller keeps.
 */
#ifndef QUADTREE_H
#define QUADTREE_H

enum {
    ROOM = 4,                       /* the most trees in a square that is not split */
    MOST_ROWS = 30                  /* the largest map has a side of 2 to the power of 30 */
};

typedef enum {
    STATUS_OK,
    STATUS_BAD_SIDE,                /* the side of the map is not a power of two */
    STATUS_NOT_ON_MAP,
    STATUS_ALREADY_IN,              /* there is a tree in the same place */
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY
} Status;

/** A tree in the park: its name, and its place on the map. */
struct tree {
    const char *name;
    int x;
    int y;
};

/** A square of the map. It holds up to four trees itself, or it is split into four quarters that hold them. */
struct square {
    int x, y, side;
    int count;                      /* the trees in the whole square, those in its quarters included */
    struct tree trees[ROOM];        /* used only when the square is not split */
    struct square *quarters;        /* south-west, south-east, north-west, north-east; or NULL */
};

/** A part of the map, such as the part on a screen. Its edges are included. */
struct area {
    int from_x, to_x, from_y, to_y;
};

typedef struct {
    struct square root;             /* the whole map */
} Quadtree;

/** Called with each tree found. context is whatever the caller passed in. */
typedef void (*VisitFn)(const struct tree *tree, void *context);

/** Makes an empty map. side is its width and its height, a power of two. */
Status create(Quadtree *map, int side);

/** Frees every square. The map is empty then, and can be used again. */
void   destroy(Quadtree *map);

/** The tree at a place, good until the next change. Average O(log n), worst O(log s) for a map with a side of s. */
Status find(const Quadtree *map, int x, int y, const struct tree **out);

/** Adds a tree. Average O(log n), worst O(log s). */
Status insert(Quadtree *map, struct tree tree);

/** Takes the tree at a place away. Average O(log n), worst O(log s). */
Status delete(Quadtree *map, int x, int y);

/** Shows a visitor the trees in an area. It opens only squares that touch the area. */
void   inside(const Quadtree *map, struct area area, VisitFn visit, void *context);

/** How many trees are in an area. A square that is wholly in the area knows its number, and stays closed. */
int    count_inside(const Quadtree *map, struct area area);

/** True when no place of the square is in the area. */
int    misses(const struct area *area, const struct square *square);

/** True when the whole square is in the area. */
int    covers(const struct area *area, const struct square *square);

#endif

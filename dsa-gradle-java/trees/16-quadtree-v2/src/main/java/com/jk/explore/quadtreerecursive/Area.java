package com.jk.explore.quadtreerecursive;

/** A part of the map, such as the part on a screen. Its edges are included. */
public record Area(int fromX, int toX, int fromY, int toY) {

    boolean has(Tree tree) {
        return fromX <= tree.x() && tree.x() <= toX && fromY <= tree.y() && tree.y() <= toY;
    }

    /** True when no place of the square is in this area. */
    boolean misses(Square square) {
        return square.x + square.side <= fromX || toX < square.x || square.y + square.side <= fromY || toY < square.y;
    }

    /** True when the whole square is in this area. */
    boolean covers(Square square) {
        return fromX <= square.x && square.x + square.side - 1 <= toX && fromY <= square.y && square.y + square.side - 1 <= toY;
    }
}

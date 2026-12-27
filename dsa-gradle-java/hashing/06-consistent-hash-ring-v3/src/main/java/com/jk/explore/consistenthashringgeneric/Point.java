package com.jk.explore.consistenthashringgeneric;

/** A place on the ring that belongs to a node: every key between the point before and this one is the node's. */
record Point<T>(long position, T node) {
}

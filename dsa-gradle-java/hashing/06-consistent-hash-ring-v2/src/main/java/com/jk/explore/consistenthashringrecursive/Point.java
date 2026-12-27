package com.jk.explore.consistenthashringrecursive;

/** A place on the ring that belongs to a node: every key between the point before and this one is the node's. */
record Point(long position, String node) {
}

package com.jk.explore.fibonacciheap;

/** A node of the heap. The heap hands it out when an element comes in, so that its value can be made smaller later. */
public final class Node {

    int value;
    Node above;
    Node below;                               // one of the nodes below this one
    Node left = this;                         // the neighbours: all nodes below the same one stand in a ring
    Node right = this;
    int children;                           // how many nodes stand right below this one
    boolean lostOne;                        // one of them has been taken away already

    Node(int value) {
        this.value = value;
    }

    public int value() {
        return value;
    }

    public Node above() {
        return above;
    }

    public Node below() {
        return below;
    }

    public Node left() {
        return left;
    }

    public Node right() {
        return right;
    }

    public int children() {
        return children;
    }

    public boolean lostOne() {
        return lostOne;
    }
}

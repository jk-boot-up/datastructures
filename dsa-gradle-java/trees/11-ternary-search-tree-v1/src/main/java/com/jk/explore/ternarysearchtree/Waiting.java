package com.jk.explore.ternarysearchtree;

/** Work a walk must still do, newest first: a stack made of linked cells. */
final class Waiting {

    final Node node;
    final int length;           // the letters of the text before this node
    final boolean leftIsDone;
    final Waiting below;

    Waiting(Node node, int length, boolean leftIsDone, Waiting below) {
        this.node = node;
        this.length = length;
        this.leftIsDone = leftIsDone;
        this.below = below;
    }
}

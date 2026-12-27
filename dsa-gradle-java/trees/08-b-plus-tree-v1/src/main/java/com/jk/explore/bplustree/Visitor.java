package com.jk.explore.bplustree;

/** Is shown the entries of a range, one after another. */
public interface Visitor {

    void visit(int key, String value);
}

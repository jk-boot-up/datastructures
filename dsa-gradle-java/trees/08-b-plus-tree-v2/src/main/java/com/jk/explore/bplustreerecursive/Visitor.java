package com.jk.explore.bplustreerecursive;

/** Is shown the entries of a range, one after another. */
public interface Visitor {

    void visit(int key, String value);
}

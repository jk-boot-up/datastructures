package com.jk.explore.bplustreegeneric;

/** Is shown the entries of a range, one after another. */
public interface Visitor<K, V> {

    void visit(K key, V value);
}

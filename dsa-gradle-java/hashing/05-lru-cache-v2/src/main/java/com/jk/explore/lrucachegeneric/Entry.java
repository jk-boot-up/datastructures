package com.jk.explore.lrucachegeneric;

/** One entry. It is in two lists at once: its bucket's chain, and the line from newest to oldest. */
final class Entry<K, V> {

    final K key;
    V value;
    Entry<K, V> nextInChain;
    Entry<K, V> newer;
    Entry<K, V> older;

    Entry(K key, V value) {
        this.key = key;
        this.value = value;
    }
}

package com.jk.explore.lrucache;

/** One entry. It is in two lists at once: its bucket's chain, and the line from newest to oldest. */
final class Entry {

    final String key;
    String value;
    Entry nextInChain;
    Entry newer;
    Entry older;

    Entry(String key, String value) {
        this.key = key;
        this.value = value;
    }
}

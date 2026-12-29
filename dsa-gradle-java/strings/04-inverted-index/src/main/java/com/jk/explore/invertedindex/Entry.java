package com.jk.explore.invertedindex;

/** A word of the index, and the numbers of all pages it is on. */
public final class Entry {

    final String word;
    private int[] pages = new int[2];
    private int count;
    Entry next;                             // the next word in the same bucket of the hash table

    Entry(String word) {
        this.word = word;
    }

    /** Adds a page, unless it is there already. The pages come in order, so only the last one has to be checked. */
    void add(int page) {
        if (count > 0 && pages[count - 1] == page) {
            return;
        }
        if (count == pages.length) {
            int[] more = new int[2 * count];
            for (int i = 0; i < count; i++) {
                more[i] = pages[i];
            }
            pages = more;
        }
        pages[count++] = page;
    }

    public String word() {
        return word;
    }

    /** On how many pages the word is. */
    public int count() {
        return count;
    }

    public int page(int i) {
        return pages[i];
    }
}

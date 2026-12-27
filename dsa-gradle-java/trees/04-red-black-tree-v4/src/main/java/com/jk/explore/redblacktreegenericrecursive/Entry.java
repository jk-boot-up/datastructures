package com.jk.explore.redblacktreegenericrecursive;

/** A word and what it means: a type of our own, ordered by the word. */
public record Entry(String word, String meaning) implements Comparable<Entry> {

    @Override
    public int compareTo(Entry other) {
        return word.compareTo(other.word);
    }

    @Override
    public String toString() {
        return word + " = " + meaning;
    }
}

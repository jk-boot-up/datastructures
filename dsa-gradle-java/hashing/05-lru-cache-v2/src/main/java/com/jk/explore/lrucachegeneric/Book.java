package com.jk.explore.lrucachegeneric;

/** A book: a type of our own, to show that the values can be any type of object. */
public record Book(String title, int pages) {

    @Override
    public String toString() {
        return title + ", " + pages + " pages";
    }
}

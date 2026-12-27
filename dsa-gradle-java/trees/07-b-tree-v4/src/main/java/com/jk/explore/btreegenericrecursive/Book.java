package com.jk.explore.btreegenericrecursive;

/** A book's number and title: a type of our own, ordered by the number. */
public record Book(int number, String title) implements Comparable<Book> {

    @Override
    public int compareTo(Book other) {
        return Integer.compare(number, other.number);
    }

    @Override
    public String toString() {
        return number + " " + title;
    }
}

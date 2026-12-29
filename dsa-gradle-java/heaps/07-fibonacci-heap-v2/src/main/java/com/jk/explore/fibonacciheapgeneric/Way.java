package com.jk.explore.fibonacciheapgeneric;

/** The best way found so far: a type of our own, ordered by the minutes, and then by the kilometres. */
public record Way(int minutes, int kilometres) implements Comparable<Way> {

    @Override
    public int compareTo(Way other) {
        return minutes != other.minutes ? Integer.compare(minutes, other.minutes) : Integer.compare(kilometres, other.kilometres);
    }

    @Override
    public String toString() {
        return minutes + " min, " + kilometres + " km";
    }
}

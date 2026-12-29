package com.jk.explore.pairingheapgenericrecursive;

/** A request and the minutes until it must be answered: a type of our own, ordered by the minutes. */
public record Request(String from, int minutes) implements Comparable<Request> {

    @Override
    public int compareTo(Request other) {
        return Integer.compare(minutes, other.minutes);
    }

    @Override
    public String toString() {
        return from + " " + minutes;
    }
}

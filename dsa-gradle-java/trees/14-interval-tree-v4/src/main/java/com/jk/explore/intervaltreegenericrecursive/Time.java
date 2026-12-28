package com.jk.explore.intervaltreegenericrecursive;

/** A time of day of our own. All the tree needs from it is an order. */
public record Time(int hour, int minute) implements Comparable<Time> {

    @Override
    public int compareTo(Time other) {
        return hour != other.hour ? Integer.compare(hour, other.hour) : Integer.compare(minute, other.minute);
    }

    @Override
    public String toString() {
        return hour + ":" + (minute < 10 ? "0" : "") + minute;
    }
}

package com.jk.explore.indexedpriorityqueuegeneric;

/** When a flight leaves: a type of our own, ordered by the day and then by the hour. */
public record Departure(int day, int hour) implements Comparable<Departure> {

    @Override
    public int compareTo(Departure other) {
        return day != other.day ? Integer.compare(day, other.day) : Integer.compare(hour, other.hour);
    }

    @Override
    public String toString() {
        return "day " + day + " at " + hour;
    }
}

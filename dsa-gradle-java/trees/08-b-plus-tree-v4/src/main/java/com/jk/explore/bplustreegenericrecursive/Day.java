package com.jk.explore.bplustreegenericrecursive;

/** A day of the year: a type of our own, ordered by month and then by day. */
public record Day(int month, int day) implements Comparable<Day> {

    @Override
    public int compareTo(Day other) {
        return month != other.month ? Integer.compare(month, other.month) : Integer.compare(day, other.day);
    }

    @Override
    public String toString() {
        return day + "/" + month;
    }
}

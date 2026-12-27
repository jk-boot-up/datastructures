package com.jk.explore.treapgenericrecursive;

/** A ticket and who holds it: a type of our own, ordered by the number on the ticket. */
public record Ticket(int number, String holder) implements Comparable<Ticket> {

    @Override
    public int compareTo(Ticket other) {
        return Integer.compare(number, other.number);
    }

    @Override
    public String toString() {
        return number + " " + holder;
    }
}

package com.jk.explore.binomialheapgenericrecursive;

/** A player and the place in the ranking: a type of our own, ordered by the place, where 1 is the best. */
public record Player(String name, int place) implements Comparable<Player> {

    @Override
    public int compareTo(Player other) {
        return Integer.compare(place, other.place);
    }

    @Override
    public String toString() {
        return name + " " + place;
    }
}

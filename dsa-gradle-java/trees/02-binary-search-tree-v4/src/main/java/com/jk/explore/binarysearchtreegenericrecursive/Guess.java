package com.jk.explore.binarysearchtreegenericrecursive;

/** A guess and the player who made it: a type of our own, ordered by the number. */
public record Guess(int number, String player) implements Comparable<Guess> {

    @Override
    public int compareTo(Guess other) {
        return Integer.compare(number, other.number);
    }

    @Override
    public String toString() {
        return number + " by " + player;
    }
}

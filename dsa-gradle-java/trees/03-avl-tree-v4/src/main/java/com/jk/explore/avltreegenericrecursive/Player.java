package com.jk.explore.avltreegenericrecursive;

/** Someone who joins the game: a type of our own, ordered by name. */
public record Player(String name, int age) implements Comparable<Player> {

    @Override
    public int compareTo(Player other) {
        return name.compareTo(other.name);
    }

    @Override
    public String toString() {
        return name + " (" + age + ")";
    }
}

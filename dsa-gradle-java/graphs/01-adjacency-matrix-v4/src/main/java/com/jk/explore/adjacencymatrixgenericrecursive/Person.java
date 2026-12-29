package com.jk.explore.adjacencymatrixgenericrecursive;

/** Somebody in the group: a type of our own. */
public record Person(String name, String town) {

    @Override
    public String toString() {
        return name + " from " + town;
    }
}

package com.jk.explore.adjacencylistgenericrecursive;

/** A place in the city: a type of our own. */
public record Place(String name, int visitors) {

    @Override
    public String toString() {
        return name + " (" + visitors + " visitors)";
    }
}

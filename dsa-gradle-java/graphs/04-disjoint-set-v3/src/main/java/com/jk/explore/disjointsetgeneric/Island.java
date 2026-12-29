package com.jk.explore.disjointsetgeneric;

/** An island: a type of our own. */
public record Island(String name, int beaches) {

    @Override
    public String toString() {
        return name + " (" + beaches + " beaches)";
    }
}

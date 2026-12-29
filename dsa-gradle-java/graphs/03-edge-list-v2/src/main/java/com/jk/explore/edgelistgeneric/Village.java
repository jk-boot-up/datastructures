package com.jk.explore.edgelistgeneric;

/** A village: a type of our own. */
public record Village(String name, int people) {

    @Override
    public String toString() {
        return name + " (" + people + " people)";
    }
}

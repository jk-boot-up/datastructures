package com.jk.explore.stackgeneric;

/** One change made in the editor: a type of our own, to show that the stack holds any type of object. */
public record Edit(String action, int position) {

    @Override
    public String toString() {
        return action + " at " + position;
    }
}

package com.jk.explore.cuckoohashtablegeneric;

/** A coat: a type of our own, to show that the values can be any type of object. */
public record Coat(String colour, int pegs) {

    @Override
    public String toString() {
        return colour + " coat";
    }
}

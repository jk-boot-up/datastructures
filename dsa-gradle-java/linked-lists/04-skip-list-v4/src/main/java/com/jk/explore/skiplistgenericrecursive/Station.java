package com.jk.explore.skiplistgenericrecursive;

/** A station on the line: a type of our own, to show that the values can be any type of object. */
public record Station(String name, int platforms) {

    @Override
    public String toString() {
        return name;
    }
}

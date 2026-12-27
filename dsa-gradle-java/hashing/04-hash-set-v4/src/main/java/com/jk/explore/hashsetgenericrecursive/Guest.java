package com.jk.explore.hashsetgenericrecursive;

/** An invited guest: a type of our own. A record gets a matching equals and hashCode from Java. */
public record Guest(String name, String street) {

    @Override
    public String toString() {
        return name + " from " + street;
    }
}

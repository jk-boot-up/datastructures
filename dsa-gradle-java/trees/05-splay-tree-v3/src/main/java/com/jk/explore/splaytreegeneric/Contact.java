package com.jk.explore.splaytreegeneric;

/** A name and a phone number: a type of our own, ordered by the name. */
public record Contact(String name, String number) implements Comparable<Contact> {

    @Override
    public int compareTo(Contact other) {
        return name.compareTo(other.name);
    }

    @Override
    public String toString() {
        return name + " on " + number;
    }
}

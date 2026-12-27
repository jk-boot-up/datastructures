package com.jk.explore.binarytreegenericrecursive;

/** A person in the family: a type of our own, to show that the tree holds any type of object. */
public record Person(String name, int born) {

    @Override
    public String toString() {
        return name + " " + born;
    }
}

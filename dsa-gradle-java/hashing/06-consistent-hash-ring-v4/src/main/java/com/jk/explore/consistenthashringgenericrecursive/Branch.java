package com.jk.explore.consistenthashringgenericrecursive;

/** A library branch: a node type of our own. Its hash code uses only the name, which never changes. */
public record Branch(String name, int shelves) {

    @Override
    public boolean equals(Object other) {
        return other instanceof Branch b && name.equals(b.name);
    }

    @Override
    public int hashCode() {
        return name.hashCode();
    }

    @Override
    public String toString() {
        return name;
    }
}

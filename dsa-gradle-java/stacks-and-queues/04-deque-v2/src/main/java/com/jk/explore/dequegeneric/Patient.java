package com.jk.explore.dequegeneric;

/** Someone waiting to be seen: a type of our own, to show that the deque holds any type of object. */
public record Patient(String name, int age) {

    @Override
    public String toString() {
        return name + " (" + age + ")";
    }
}

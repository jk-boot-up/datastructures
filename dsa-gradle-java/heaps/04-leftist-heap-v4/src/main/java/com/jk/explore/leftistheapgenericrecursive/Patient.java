package com.jk.explore.leftistheapgenericrecursive;

/** A patient and how urgent the case is: a type of our own, ordered by the urgency, where 1 is the most urgent. */
public record Patient(String name, int urgency) implements Comparable<Patient> {

    @Override
    public int compareTo(Patient other) {
        return Integer.compare(urgency, other.urgency);
    }

    @Override
    public String toString() {
        return name + " " + urgency;
    }
}

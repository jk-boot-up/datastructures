package com.jk.explore.circularlinkedlistgenericrecursive;

/** Someone at the table: a type of our own, to show that the list holds any type of object. */
public record Player(String name, int score) {

    @Override
    public String toString() {
        return name + " " + score;
    }
}

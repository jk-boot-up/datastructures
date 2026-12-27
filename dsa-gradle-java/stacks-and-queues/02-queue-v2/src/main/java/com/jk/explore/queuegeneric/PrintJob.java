package com.jk.explore.queuegeneric;

/** A document waiting to be printed: a type of our own, to show that the queue holds any type of object. */
public record PrintJob(String name, int pages) {

    @Override
    public String toString() {
        return name + " (" + pages + "p)";
    }
}

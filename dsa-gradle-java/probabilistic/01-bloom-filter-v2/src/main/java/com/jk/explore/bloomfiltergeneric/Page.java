package com.jk.explore.bloomfiltergeneric;

/** A page of a website: a type of our own. A record gets a matching equals and hashCode from Java. */
public record Page(String site, int number) {
}

package com.jk.explore.countminsketchgeneric;

/** A hashtag in one country: a type of our own. A record gets a matching equals and hashCode from Java. */
public record Tag(String name, String country) {
}

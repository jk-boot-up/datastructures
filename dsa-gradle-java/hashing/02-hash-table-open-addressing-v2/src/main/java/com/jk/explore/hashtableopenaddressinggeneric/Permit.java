package com.jk.explore.hashtableopenaddressinggeneric;

/** A parking permit: a key type of our own. A record gets a matching equals and hashCode from Java. */
public record Permit(String street, int number) {
}

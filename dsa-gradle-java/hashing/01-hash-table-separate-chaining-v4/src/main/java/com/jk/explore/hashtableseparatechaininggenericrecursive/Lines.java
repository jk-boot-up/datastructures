package com.jk.explore.hashtableseparatechaininggenericrecursive;

/**
 * The demo's printed lines, kept in one {@code StringBuilder} so the tests can check them.
 *
 * <p>Deliberately not a Java collection: the course builds its data structures by hand, so the
 * demos do not lean on ready-made ones either.
 */
final class Lines {

    private final StringBuilder text = new StringBuilder();

    void add(String line) {
        text.append(line).append('\n');
    }

    /** A blank line, then a heading: the next part of the story. */
    void heading(String line) {
        if (text.length() > 0) {
            text.append('\n');
        }
        add(line);
    }

    /** Every line, each ending in a newline. */
    String text() {
        return text.toString();
    }
}

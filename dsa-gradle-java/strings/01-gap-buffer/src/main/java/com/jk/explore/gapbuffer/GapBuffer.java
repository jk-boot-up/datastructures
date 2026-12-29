package com.jk.explore.gapbuffer;

/**
 * A text that is being typed: one array of letters, with a gap of free places at the cursor.
 *
 * <p>A new letter goes into the gap, so nothing has to make room for it. When the cursor moves, the letters it passes
 * jump over the gap to the other side. When the gap is full, the array is doubled.
 */
public final class GapBuffer {

    private char[] letters;
    private int gapStart;                   // the cursor: the text before it stands in front of the gap
    private int gapEnd;                     // the text after the cursor begins here
    private final StepCounter steps = new StepCounter();

    public GapBuffer(int capacity) {
        letters = new char[Math.max(1, capacity)];
        gapEnd = letters.length;
    }

    public int length() {
        return letters.length - (gapEnd - gapStart);
    }

    public int capacity() {
        return letters.length;
    }

    public int cursor() {
        return gapStart;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Types a letter at the cursor. Average O(1), worst O(n) when the gap is full. */
    public void type(char letter) {
        if (gapStart == gapEnd) {
            grow();
        }
        letters[gapStart++] = letter;
    }

    public void type(String text) {
        for (int i = 0; i < text.length(); i++) {
            type(text.charAt(i));
        }
    }

    /** Deletes the letter before the cursor: the gap gets one place larger. O(1). @return false at the beginning */
    public boolean deleteBefore() {
        if (gapStart == 0) {
            return false;
        }
        gapStart--;
        return true;
    }

    /** Deletes the letter after the cursor. O(1). @return false at the end */
    public boolean deleteAfter() {
        if (gapEnd == letters.length) {
            return false;
        }
        gapEnd++;
        return true;
    }

    /** Moves the cursor to a place between 0 and the length. O(d) for a distance of d letters. */
    public void moveTo(int place) {
        if (place < 0 || place > length()) {
            throw new IndexOutOfBoundsException("place " + place + " of " + length());
        }
        while (gapStart > place) {
            letters[--gapEnd] = letters[--gapStart];
            steps.move();
        }
        while (gapStart < place) {
            letters[gapStart++] = letters[gapEnd++];
            steps.move();
        }
    }

    /** One letter of the text, wherever the cursor is. O(1). */
    public char charAt(int place) {
        if (place < 0 || place >= length()) {
            throw new IndexOutOfBoundsException("place " + place + " of " + length());
        }
        return letters[place < gapStart ? place : place + gapEnd - gapStart];
    }

    /** The whole text without the gap. O(n). */
    public String text() {
        return new String(letters, 0, gapStart) + new String(letters, gapEnd, letters.length - gapEnd);
    }

    private void grow() {
        char[] more = new char[2 * letters.length];
        int after = letters.length - gapEnd;
        for (int i = 0; i < gapStart; i++) {
            more[i] = letters[i];
            steps.move();
        }
        for (int i = 1; i <= after; i++) {
            more[more.length - i] = letters[letters.length - i];
            steps.move();
        }
        letters = more;
        gapEnd = more.length - after;
    }
}

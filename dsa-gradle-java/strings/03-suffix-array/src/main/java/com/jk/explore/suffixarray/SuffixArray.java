package com.jk.explore.suffixarray;

/**
 * All endings of a text, sorted as in a dictionary, so that any phrase in it is found quickly.
 *
 * <p>An ending begins at one place and goes on to the end of the text. Only the places are stored. A phrase can begin
 * anywhere, and then it is the beginning of an ending. All endings that begin with it stand next to each other.
 */
public final class SuffixArray {

    private final String text;
    private final int[] starts;             // the place where each ending begins, in the order of the alphabet
    private final StepCounter steps = new StepCounter();

    /** Sorts all endings, by merging. O(n log n) comparisons, and each may have to read many letters. */
    public SuffixArray(String text) {
        this.text = text;
        int n = text.length();
        int[] from = new int[n];
        int[] to = new int[n];
        for (int i = 0; i < n; i++) {
            from[i] = i;
        }
        for (int width = 1; width < n; width *= 2) {            // sorted parts of 1, 2, 4, ... become parts of 2, 4, 8, ...
            for (int left = 0; left < n; left += 2 * width) {
                int middle = Math.min(left + width, n);
                int right = Math.min(left + 2 * width, n);
                int a = left;
                int b = middle;
                for (int i = left; i < right; i++) {
                    boolean takeLeft = b == right || a < middle && endsBefore(from[a], from[b]);
                    to[i] = takeLeft ? from[a++] : from[b++];
                }
            }
            int[] other = from;
            from = to;
            to = other;
        }
        starts = from;
    }

    public int size() {
        return starts.length;
    }

    public StepCounter steps() {
        return steps;
    }

    /** The place where the ending with this rank begins, and rank 0 is the first in the alphabet. */
    public int start(int rank) {
        return starts[rank];
    }

    public String ending(int rank) {
        return text.substring(starts[rank]);
    }

    /** How often a phrase is in the text. O(m log n) for a phrase of m letters. */
    public int count(String phrase) {
        return firstFrom(phrase, true) - firstFrom(phrase, false);
    }

    /** All places where a phrase begins, in the order of the endings. O(m log n + k) for k places. */
    public int[] find(String phrase) {
        int first = firstFrom(phrase, false);
        int[] places = new int[firstFrom(phrase, true) - first];
        for (int i = 0; i < places.length; i++) {
            places[i] = starts[first + i];
        }
        return places;
    }

    /**
     * The longest phrase that is there at least twice. Two endings that share it are neighbours, so it is enough to
     * compare each ending with the next one.
     */
    public String longestRepeated() {
        int place = 0;
        int longest = 0;
        for (int rank = 1; rank < starts.length; rank++) {
            int same = sharedLetters(starts[rank - 1], starts[rank]);
            if (same > longest) {
                longest = same;
                place = starts[rank];
            }
        }
        return text.substring(place, place + longest);
    }

    /** The rank of the first ending that begins with the phrase or comes after it; or, with after, only comes after it. */
    private int firstFrom(String phrase, boolean after) {
        int low = 0;
        int high = starts.length;
        while (low < high) {
            int middle = (low + high) / 2;
            steps.look();
            int order = compare(starts[middle], phrase);
            if (order < 0 || after && order == 0) {
                low = middle + 1;
            } else {
                high = middle;
            }
        }
        return low;
    }

    /** Below 0, 0 or above 0 when the ending comes before the phrase, begins with it, or comes after it. */
    private int compare(int start, String phrase) {
        for (int i = 0; i < phrase.length(); i++) {
            if (start + i == text.length()) {
                return -1;                      // the ending is over, and shorter words come first
            }
            int difference = text.charAt(start + i) - phrase.charAt(i);
            if (difference != 0) {
                return difference;
            }
        }
        return 0;
    }

    private boolean endsBefore(int a, int b) {
        int same = sharedLetters(a, b);
        return Math.max(a, b) + same == text.length() ? a > b : text.charAt(a + same) < text.charAt(b + same);
    }

    private int sharedLetters(int a, int b) {
        int n = 0;
        while (Math.max(a, b) + n < text.length() && text.charAt(a + n) == text.charAt(b + n)) {
            n++;
        }
        return n;
    }
}

package com.jk.explore.invertedindex;

/**
 * An index as at the back of a book: for each word, the list of the pages it is on.
 *
 * <p>The words are kept in a hash table, so each one is found at once. The pages are added in order, so every list is
 * sorted, and two lists can be walked side by side to find the pages with both words.
 */
public final class InvertedIndex {

    private Entry[] buckets = new Entry[8];
    private int words;
    private int pages;
    private final StepCounter steps = new StepCounter();

    public int words() {
        return words;
    }

    public int pages() {
        return pages;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Reads a page, word by word. Capital letters count as small ones. O(1) on average for each word. @return its number */
    public int addPage(String text) {
        pages++;
        StringBuilder word = new StringBuilder();
        for (int i = 0; i <= text.length(); i++) {
            char letter = i < text.length() ? Character.toLowerCase(text.charAt(i)) : ' ';
            if (letter >= 'a' && letter <= 'z') {
                word.append(letter);
            } else if (word.length() > 0) {
                add(word.toString());
                word.setLength(0);
            }
        }
        return pages;
    }

    /** The entry of a word, or null when it is nowhere in the book. Average O(1). */
    public Entry find(String word) {
        for (Entry e = buckets[bucket(word)]; e != null; e = e.next) {
            steps.look();
            if (e.word.equals(word)) {
                return e;
            }
        }
        return null;
    }

    /**
     * The pages that have both words. Always go on in the list whose page has the smaller number.
     * O(a + b) for a and b pages.
     */
    public int[] pagesWithBoth(String word, String other) {
        Entry a = find(word);
        Entry b = find(other);
        if (a == null || b == null) {
            return new int[0];
        }
        int[] both = new int[Math.min(a.count(), b.count())];
        int n = 0;
        int i = 0;
        int k = 0;
        while (i < a.count() && k < b.count()) {
            steps.step();
            int difference = a.page(i) - b.page(k);
            if (difference == 0) {
                both[n++] = a.page(i);
            }
            if (difference <= 0) {
                i++;
            }
            if (difference >= 0) {
                k++;
            }
        }
        int[] found = new int[n];
        for (int p = 0; p < n; p++) {
            found[p] = both[p];
        }
        return found;
    }

    /** All words in the order of the alphabet, as they are printed at the back of the book. O(w log w). */
    public Entry[] sorted() {
        Entry[] all = new Entry[words];
        int n = 0;
        for (Entry e : buckets) {
            for (; e != null; e = e.next) {
                all[n++] = e;
            }
        }
        for (int i = n / 2 - 1; i >= 0; i--) {
            sink(all, i, n);
        }
        for (int last = n - 1; last > 0; last--) {              // a heap sort: the last word goes to the end
            Entry e = all[0];
            all[0] = all[last];
            all[last] = e;
            sink(all, 0, last);
        }
        return all;
    }

    private static void sink(Entry[] all, int place, int end) {
        Entry e = all[place];
        while (2 * place + 1 < end) {
            int below = 2 * place + 1;
            if (below + 1 < end && all[below + 1].word.compareTo(all[below].word) > 0) {
                below++;
            }
            if (all[below].word.compareTo(e.word) <= 0) {
                break;
            }
            all[place] = all[below];
            place = below;
        }
        all[place] = e;
    }

    private void add(String word) {
        int b = bucket(word);
        Entry e = buckets[b];
        while (e != null && !e.word.equals(word)) {
            e = e.next;
        }
        if (e == null) {
            if (words == buckets.length) {
                grow();
                b = bucket(word);
            }
            e = new Entry(word);
            e.next = buckets[b];
            buckets[b] = e;
            words++;
        }
        e.add(pages);
    }

    private void grow() {
        Entry[] old = buckets;
        buckets = new Entry[2 * old.length];
        for (Entry e : old) {
            while (e != null) {
                Entry next = e.next;
                int b = bucket(e.word);
                e.next = buckets[b];
                buckets[b] = e;
                e = next;
            }
        }
    }

    private int bucket(String word) {
        int hash = 0;
        for (int i = 0; i < word.length(); i++) {
            hash = 31 * hash + word.charAt(i);
        }
        return (hash & 0x7fffffff) % buckets.length;
    }
}

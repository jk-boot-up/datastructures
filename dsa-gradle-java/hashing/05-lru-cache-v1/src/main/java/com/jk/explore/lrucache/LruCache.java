package com.jk.explore.lrucache;

/**
 * A cache that holds a fixed number of entries and, when it is full, drops the least recently used one.
 *
 * <p>Two structures share the same entries. A hash table finds an entry by its key in one step on
 * average. A doubly linked list keeps the entries in order of use, so an entry that is used can be
 * unlinked from the middle and put at the newest end, and the oldest dropped, each in one step.
 * Neither alone would do: the table has no order, and the list has no quick way to find a key.
 */
public final class LruCache {

    private final int capacity;
    private final Entry[] buckets;
    private Entry newest;
    private Entry oldest;
    private int size;
    private final StepCounter steps = new StepCounter();

    /** An empty cache for at most {@code capacity} entries. It never holds more, so its buckets never grow. */
    public LruCache(int capacity) {
        if (capacity < 1) {
            throw new IllegalArgumentException("a cache needs room for at least one entry");
        }
        this.capacity = capacity;
        this.buckets = newBuckets(2 * capacity);
    }

    public int size() {
        return size;
    }

    public StepCounter steps() {
        return steps;
    }

    /** The value for {@code key}, which becomes the newest entry; or null, a miss. Average O(1), worst O(n). */
    public String get(String key) {
        Entry entry = find(key);
        if (entry == null) {
            return null;
        }
        unlink(entry);
        linkAsNewest(entry);
        return entry.value;
    }

    /**
     * Puts a value in as the newest entry. If the cache is full, the oldest entry goes. Average O(1), worst O(n).
     *
     * @return the key that was dropped to make room, or null
     */
    public String put(String key, String value) {
        Entry entry = find(key);
        if (entry != null) {
            entry.value = value;
            unlink(entry);
            linkAsNewest(entry);
            return null;
        }
        String dropped = null;
        if (size == capacity) {
            dropped = oldest.key;
            removeFromChain(oldest);
            unlink(oldest);
            size--;
        }
        entry = new Entry(key, value);
        int b = bucketOf(key);
        entry.nextInChain = buckets[b];
        buckets[b] = entry;
        linkAsNewest(entry);
        size++;
        return dropped;
    }

    /** Every key, from the newest to the oldest. Looking this way does not count as using them. */
    @Override
    public String toString() {
        StringBuilder s = new StringBuilder();
        for (Entry entry = newest; entry != null; entry = entry.older) {
            s.append(s.length() > 0 ? ", " : "").append(entry.key);
        }
        return s.toString();
    }

    private Entry find(String key) {
        for (Entry entry = buckets[bucketOf(key)]; entry != null; entry = entry.nextInChain) {
            steps.compare();
            if (entry.key.equals(key)) {
                return entry;
            }
        }
        return null;
    }

    /** The hash: start at 0, then for each letter multiply by 31 and add its code; then the remainder. */
    private int bucketOf(String key) {
        int h = 0;
        for (int i = 0; i < key.length(); i++) {
            h = 31 * h + key.charAt(i);
        }
        return (h & 0x7fffffff) % buckets.length;
    }

    private void removeFromChain(Entry gone) {
        int b = bucketOf(gone.key);
        if (buckets[b] == gone) {
            buckets[b] = gone.nextInChain;
            return;
        }
        Entry before = buckets[b];
        while (before.nextInChain != gone) {
            before = before.nextInChain;
        }
        before.nextInChain = gone.nextInChain;
    }

    /** Takes an entry out of the line: its two neighbours are linked to each other. O(1). */
    private void unlink(Entry entry) {
        if (entry.newer == null) {
            newest = entry.older;
        } else {
            entry.newer.older = entry.older;
        }
        if (entry.older == null) {
            oldest = entry.newer;
        } else {
            entry.older.newer = entry.newer;
        }
    }

    private void linkAsNewest(Entry entry) {
        entry.newer = null;
        entry.older = newest;
        if (newest == null) {
            oldest = entry;
        } else {
            newest.newer = entry;
        }
        newest = entry;
    }

    private static Entry[] newBuckets(int n) {
        return new Entry[n];
    }
}

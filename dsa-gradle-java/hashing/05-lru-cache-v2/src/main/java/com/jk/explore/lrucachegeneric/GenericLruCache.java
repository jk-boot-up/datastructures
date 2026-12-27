package com.jk.explore.lrucachegeneric;

/**
 * A cache that holds a fixed number of entries and, when it is full, drops the least recently used one.
 *
 * <p>Two structures share the same entries. A hash table finds an entry by its key in one step on
 * average. A doubly linked list keeps the entries in order of use, so an entry that is used can be
 * unlinked from the middle and put at the newest end, and the oldest dropped, each in one step.
 * Neither alone would do: the table has no order, and the list has no quick way to find a key.
 *
 * @param <K> the type of the keys, whose hashCode and equals must agree: equal keys, equal hash codes
 * @param <V> the type of the values
 */
public final class GenericLruCache<K, V> {

    private final int capacity;
    private final Entry<K, V>[] buckets;
    private Entry<K, V> newest;
    private Entry<K, V> oldest;
    private int size;
    private final StepCounter steps = new StepCounter();

    /** An empty cache for at most {@code capacity} entries. It never holds more, so its buckets never grow. */
    public GenericLruCache(int capacity) {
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
    public V get(K key) {
        Entry<K, V> entry = find(key);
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
    public K put(K key, V value) {
        Entry<K, V> entry = find(key);
        if (entry != null) {
            entry.value = value;
            unlink(entry);
            linkAsNewest(entry);
            return null;
        }
        K dropped = null;
        if (size == capacity) {
            dropped = oldest.key;
            removeFromChain(oldest);
            unlink(oldest);
            size--;
        }
        entry = new Entry<>(key, value);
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
        for (Entry<K, V> entry = newest; entry != null; entry = entry.older) {
            s.append(s.length() > 0 ? ", " : "").append(entry.key);
        }
        return s.toString();
    }

    private Entry<K, V> find(K key) {
        for (Entry<K, V> entry = buckets[bucketOf(key)]; entry != null; entry = entry.nextInChain) {
            steps.compare();
            if (entry.key.equals(key)) {
                return entry;
            }
        }
        return null;
    }

    private int bucketOf(K key) {
        return (key.hashCode() & 0x7fffffff) % buckets.length;
    }

    private void removeFromChain(Entry<K, V> gone) {
        int b = bucketOf(gone.key);
        if (buckets[b] == gone) {
            buckets[b] = gone.nextInChain;
            return;
        }
        Entry<K, V> before = buckets[b];
        while (before.nextInChain != gone) {
            before = before.nextInChain;
        }
        before.nextInChain = gone.nextInChain;
    }

    /** Takes an entry out of the line: its two neighbours are linked to each other. O(1). */
    private void unlink(Entry<K, V> entry) {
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

    private void linkAsNewest(Entry<K, V> entry) {
        entry.newer = null;
        entry.older = newest;
        if (newest == null) {
            oldest = entry;
        } else {
            newest.newer = entry;
        }
        newest = entry;
    }

    @SuppressWarnings({"unchecked", "rawtypes"})
    private static <K, V> Entry<K, V>[] newBuckets(int n) {
        return (Entry<K, V>[]) new Entry[n];    // Java cannot create an array of a generic type directly
    }
}

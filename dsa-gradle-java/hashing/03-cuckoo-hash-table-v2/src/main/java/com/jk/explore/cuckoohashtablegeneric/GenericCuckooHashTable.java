package com.jk.explore.cuckoohashtablegeneric;

/**
 * A cuckoo hash table: two rows of slots, and every key has exactly one possible slot in each row.
 *
 * <p>A search looks in those two slots and nowhere else, so it is O(1) in the worst case, not only on
 * average. An insertion takes the key's slot in the first row. If an entry is there it is pushed out,
 * as a cuckoo pushes an egg out of a nest, and goes to its slot in the other row, where it may push
 * out another. When that goes on too long, both rows are doubled and every entry is placed again.
 *
 * @param <K> the type of the keys, whose hashCode and equals must agree: equal keys, equal hash codes
 * @param <V> the type of the values
 */
public final class GenericCuckooHashTable<K, V> {

    private static final int INITIAL_CAPACITY = 8;
    /** After this many entries have been pushed out, the insertion is taken to be going round in circles. */
    private static final int MOST_MOVES = 32;

    private Entry<K, V>[][] rows = newRows(INITIAL_CAPACITY);
    private int size;
    private final StepCounter steps = new StepCounter();

    public int size() {
        return size;
    }

    /** The number of slots in each of the two rows. */
    public int capacity() {
        return rows[0].length;
    }

    public StepCounter steps() {
        return steps;
    }

    /** The key's slot in row 0 or row 1. Row 1 scrambles the hash first, so its slot is unrelated to row 0's. */
    int slotOf(int row, K key) {
        int h = key.hashCode();
        if (row == 1) {
            h = h * 0x9E3779B1 >>> 15;
        }
        return (h & 0x7fffffff) % capacity();
    }

    /** Search: the value for {@code key}, or null. Two looks at most: O(1) in every case. */
    public V get(K key) {
        for (int row = 0; row < 2; row++) {
            steps.look();
            Entry<K, V> entry = rows[row][slotOf(row, key)];
            if (entry != null && entry.key().equals(key)) {
                return entry.value();
            }
        }
        return null;
    }

    /**
     * Insertion, or replacement when the key is there. O(1) on average, O(n) when the rows must grow.
     *
     * @return the old value, or null
     * @throws IllegalStateException for a third key with one hash: three keys cannot share two slots
     */
    public V put(K key, V value) {
        int sameHash = 0;
        for (int row = 0; row < 2; row++) {
            int i = slotOf(row, key);
            Entry<K, V> entry = rows[row][i];
            if (entry != null && entry.key().equals(key)) {
                rows[row][i] = new Entry<>(key, value);
                return entry.value();
            }
            if (entry != null && entry.key().hashCode() == key.hashCode()) {
                sameHash++;
            }
        }
        if (sameHash == 2) {
            throw new IllegalStateException("a third key with the same hash: " + key);
        }
        Entry<K, V> left = place(new Entry<>(key, value));
        while (left != null) {
            grow();
            left = place(left);
        }
        size++;
        return null;
    }

    /** Deletion: empties the slot. O(1) in every case. @return the value that was there, or null */
    public V remove(K key) {
        for (int row = 0; row < 2; row++) {
            int i = slotOf(row, key);
            Entry<K, V> entry = rows[row][i];
            if (entry != null && entry.key().equals(key)) {
                rows[row][i] = null;
                size--;
                return entry.value();
            }
        }
        return null;
    }

    /** The key in one slot, or null. */
    public K keyAt(int row, int slot) {
        return rows[row][slot] == null ? null : rows[row][slot].key();
    }

    /** Puts the entry in its slot, and whatever it pushes out in the other row, and so on. @return the entry left over, or null */
    private Entry<K, V> place(Entry<K, V> entry) {
        for (int move = 0; move <= MOST_MOVES; move++) {
            int row = move % 2;
            int i = slotOf(row, entry.key());
            Entry<K, V> pushedOut = rows[row][i];
            rows[row][i] = entry;
            if (pushedOut == null) {
                return null;
            }
            steps.move();
            entry = pushedOut;
        }
        return entry;
    }

    /** Doubles both rows, as often as it takes for every entry to find a slot. O(n). */
    private void grow() {
        Entry<K, V>[][] old = rows;
        boolean allPlaced = false;
        for (int capacity = 2 * old[0].length; !allPlaced; capacity *= 2) {
            rows = newRows(capacity);
            allPlaced = true;
            for (int row = 0; row < 2; row++) {
                for (int i = 0; i < old[row].length && allPlaced; i++) {
                    allPlaced = old[row][i] == null || place(old[row][i]) == null;
                }
            }
        }
    }

    @SuppressWarnings({"unchecked", "rawtypes"})
    private static <K, V> Entry<K, V>[][] newRows(int capacity) {
        return (Entry<K, V>[][]) new Entry[2][capacity];     // Java cannot create an array of a generic type directly
    }
}

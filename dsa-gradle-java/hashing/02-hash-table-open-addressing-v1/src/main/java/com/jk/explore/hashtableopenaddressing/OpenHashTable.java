package com.jk.explore.hashtableopenaddressing;

/**
 * A hash table with open addressing: every entry sits in the array itself, with no lists.
 *
 * <p>The hash gives a key's home slot. If another key is there, the next slot is tried, and the next,
 * going round from the end to the beginning: linear probing. A search follows the same path and stops
 * at a slot that has never been used. A deleted entry therefore leaves a marker, so that searches
 * walk on past it. When 3 of every 4 slots are taken or marked, the table is rebuilt without markers.
 */
public final class OpenHashTable {

    private static final int INITIAL_CAPACITY = 8;

    /** What a slot holds. EMPTY has never been used since the last rebuild; LEFT is the marker of a deleted entry. */
    private static final byte EMPTY = 0;
    private static final byte TAKEN = 1;
    private static final byte LEFT = 2;

    private String[] keys = new String[INITIAL_CAPACITY];
    private String[] values = new String[INITIAL_CAPACITY];
    private byte[] states = new byte[INITIAL_CAPACITY];
    private int size;
    private int used;               // slots that are taken or marked
    private final StepCounter steps = new StepCounter();

    public int size() {
        return size;
    }

    public int capacity() {
        return keys.length;
    }

    public StepCounter steps() {
        return steps;
    }

    /** The slot where the search for a key begins: its hash without the sign, modulo the capacity. */
    int homeOf(String key) {
        return (hash(key) & 0x7fffffff) % keys.length;
    }

    /** The hash function: start at 0, then for each letter multiply by 31 and add the letter's code. */
    static int hash(String key) {
        int h = 0;
        for (int i = 0; i < key.length(); i++) {
            h = 31 * h + key.charAt(i);
        }
        return h;
    }

    /** The slot that holds the key, or -1. There is always an EMPTY slot, so the walk ends. */
    int slotOf(String key) {
        int i = homeOf(key);
        steps.probe();
        while (states[i] != EMPTY) {
            if (states[i] == TAKEN && keys[i].equals(key)) {
                return i;
            }
            i = (i + 1) % keys.length;          // after the last slot comes slot 0
            steps.probe();
        }
        return -1;
    }

    /** Search: the value for {@code key}, or null. Best and average O(1), worst O(n). */
    public String get(String key) {
        int i = slotOf(key);
        return i < 0 ? null : values[i];
    }

    /** Insertion, or replacement when the key is there. Average O(1), worst O(n). @return the old value, or null */
    public String put(String key, String value) {
        int i = slotOf(key);
        if (i >= 0) {
            String old = values[i];
            values[i] = value;
            return old;
        }
        if (4 * (used + 1) > 3 * keys.length) {
            rebuild(2 * size >= keys.length ? 2 * keys.length : keys.length);
        }
        place(key, value);
        return null;
    }

    /** Deletion: the slot keeps a marker. Average O(1), worst O(n). @return the value that was there, or null */
    public String remove(String key) {
        int i = slotOf(key);
        if (i < 0) {
            return null;
        }
        String old = values[i];
        keys[i] = null;
        values[i] = null;
        states[i] = LEFT;
        size--;
        return old;
    }

    /** What is in a slot: a key, "(left)" for a marker, or "" for a slot never used. */
    public String slot(int i) {
        return states[i] == TAKEN ? String.valueOf(keys[i]) : states[i] == LEFT ? "(left)" : "";
    }

    /** Puts a new key in the first slot from its home that holds no entry; a marker can be used again. */
    private void place(String key, String value) {
        int i = homeOf(key);
        while (states[i] == TAKEN) {
            i = (i + 1) % keys.length;
        }
        if (states[i] == EMPTY) {
            used++;
        }
        keys[i] = key;
        values[i] = value;
        states[i] = TAKEN;
        size++;
    }

    /** Moves every entry to a fresh array, bigger if it is needed, and leaves the markers behind. O(n). */
    private void rebuild(int capacity) {
        String[] oldKeys = keys;
        String[] oldValues = values;
        byte[] oldStates = states;
        keys = new String[capacity];
        values = new String[capacity];
        states = new byte[capacity];
        size = 0;
        used = 0;
        for (int i = 0; i < oldKeys.length; i++) {
            if (oldStates[i] == TAKEN) {
                place(oldKeys[i], oldValues[i]);
                steps.move();
            }
        }
    }
}

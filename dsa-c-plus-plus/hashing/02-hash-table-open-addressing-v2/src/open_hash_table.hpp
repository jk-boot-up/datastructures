/**
 * A hash table with open addressing: every entry sits in the array itself, with no lists.
 *
 * The hash gives a key's home slot. If another key is there, the next slot is tried, and the next,
 * going round from the end to the beginning: linear probing. A search follows the same path and stops
 * at a slot that has never been used. A deleted entry therefore leaves a marker, so that searches walk
 * on past it. When 3 of every 4 slots are taken or marked, the table is rebuilt without markers.
 *
 * The key type needs == and a function hash_of(key), and equal keys must have equal hashes.
 */
#ifndef OPEN_HASH_TABLE_HPP
#define OPEN_HASH_TABLE_HPP

#include "hash.hpp"

/** EMPTY has never been used since the last rebuild; LEFT is the marker of a deleted entry. */
enum class State { EMPTY, TAKEN, LEFT };

template <typename K, typename V>
class OpenHashTable {
public:
    struct Slot {
        K key{};
        V value{};
        State state = State::EMPTY;
    };

    OpenHashTable() : slots(new Slot[8]) {
    }

    ~OpenHashTable() {
        delete[] slots;
    }

    OpenHashTable(const OpenHashTable &) = delete;
    OpenHashTable &operator=(const OpenHashTable &) = delete;

    int size() const {
        return count;
    }

    int capacity() const {
        return count_of_slots;
    }

    /** One slot of the array: for looking at the table from outside. */
    const Slot &slot(int i) const {
        return slots[i];
    }

    /** The slot where the search for a key begins: its hash modulo the capacity. */
    int home_of(const K &key) const {
        return static_cast<int>(hash_of(key) % static_cast<unsigned>(count_of_slots));
    }

    /** The slot that holds the key, or -1. There is always an EMPTY slot, so the walk ends. */
    int slot_of(const K &key) const {
        int i = home_of(key);
        while (slots[i].state != State::EMPTY) {
            if (slots[i].state == State::TAKEN && slots[i].key == key) {
                return i;
            }
            i = (i + 1) % count_of_slots;       /* after the last slot comes slot 0 */
        }
        return -1;
    }

    /** Search: the address of the value for key, or nullptr. Best and average O(1), worst O(n). */
    const V *get(const K &key) const {
        int i = slot_of(key);
        return i < 0 ? nullptr : &slots[i].value;
    }

    /** Insertion, or replacement when the key is there. True for a new key. Average O(1), worst O(n). */
    bool put(const K &key, const V &value) {
        int i = slot_of(key);
        if (i >= 0) {
            slots[i].value = value;
            return false;
        }
        if (4 * (used + 1) > 3 * count_of_slots) {
            rebuild(2 * count >= count_of_slots ? 2 * count_of_slots : count_of_slots);
        }
        place(key, value);
        return true;
    }

    /** Deletion: the slot keeps a marker. True if the key was there. Average O(1), worst O(n). */
    bool remove(const K &key) {
        int i = slot_of(key);
        if (i < 0) {
            return false;
        }
        slots[i] = Slot{};                      /* let go of the key and the value */
        slots[i].state = State::LEFT;
        count--;
        return true;
    }

private:
    /** Puts a new key in the first slot from its home that holds no entry; a marker can be used again. */
    void place(const K &key, const V &value) {
        int i = home_of(key);
        while (slots[i].state == State::TAKEN) {
            i = (i + 1) % count_of_slots;
        }
        if (slots[i].state == State::EMPTY) {
            used++;
        }
        slots[i] = Slot{key, value, State::TAKEN};
        count++;
    }

    /** Moves every entry to a fresh array, bigger if it is needed, and leaves the markers behind. O(n). */
    void rebuild(int new_capacity) {
        Slot *old = slots;
        int old_capacity = count_of_slots;
        slots = new Slot[new_capacity];
        count_of_slots = new_capacity;
        count = 0;
        used = 0;
        for (int i = 0; i < old_capacity; i++) {
            if (old[i].state == State::TAKEN) {
                place(old[i].key, old[i].value);
            }
        }
        delete[] old;
    }

    Slot *slots;
    int count_of_slots = 8;
    int count = 0;
    int used = 0;                   /* slots that are taken or marked */
};

#endif

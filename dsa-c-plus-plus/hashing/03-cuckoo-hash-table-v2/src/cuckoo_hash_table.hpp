/**
 * A cuckoo hash table: two rows of slots, and every key has exactly one possible slot in each row.
 *
 * A search looks in those two slots and nowhere else, so it is O(1) in the worst case, not only on
 * average. An insertion takes the key's slot in the first row. If an entry is there it is pushed out, as
 * a cuckoo pushes an egg out of a nest, and goes to its slot in the other row, where it may push out
 * another. When that goes on too long, both rows are doubled and every entry is placed again.
 *
 * The key type needs == and a function hash_of(key), and equal keys must have equal hashes.
 */
#ifndef CUCKOO_HASH_TABLE_HPP
#define CUCKOO_HASH_TABLE_HPP

#include <stdexcept>
#include <utility>

#include "hash.hpp"

template <typename K, typename V>
class CuckooHashTable {
public:
    /** After this many entries have been pushed out, the insertion is taken to be going round in circles. */
    static const int MOST_MOVES = 32;

    struct Slot {
        K key{};
        V value{};
        bool taken = false;
    };

    CuckooHashTable() : rows{new Slot[8], new Slot[8]} {
    }

    ~CuckooHashTable() {
        delete[] rows[0];
        delete[] rows[1];
    }

    CuckooHashTable(const CuckooHashTable &) = delete;
    CuckooHashTable &operator=(const CuckooHashTable &) = delete;

    int size() const {
        return count;
    }

    /** The number of slots in each of the two rows. */
    int capacity() const {
        return slots_in_row;
    }

    /** One slot: for looking at the table from outside. */
    const Slot &slot(int row, int i) const {
        return rows[row][i];
    }

    /** The key's slot in row 0 or row 1. Row 1 scrambles the hash first, so its slot is unrelated to row 0's. */
    int slot_of(int row, const K &key) const {
        unsigned h = hash_of(key);
        if (row == 1) {
            h = h * 0x9E3779B1u >> 15;
        }
        return static_cast<int>(h % static_cast<unsigned>(slots_in_row));
    }

    /** Search: the address of the value for key, or nullptr. Two looks at most: O(1) in every case. */
    const V *get(const K &key) const {
        for (int row = 0; row < 2; row++) {
            const Slot &s = rows[row][slot_of(row, key)];
            if (s.taken && s.key == key) {
                return &s.value;
            }
        }
        return nullptr;
    }

    /**
     * Insertion, or replacement when the key is there. True for a new key. O(1) on average, O(n) when the
     * rows must grow. Throws for a third key with one hash: three keys cannot share two slots.
     */
    bool put(const K &key, const V &value) {
        int same_hash = 0;
        for (int row = 0; row < 2; row++) {
            Slot &s = rows[row][slot_of(row, key)];
            if (s.taken && s.key == key) {
                s.value = value;
                return false;
            }
            if (s.taken && hash_of(s.key) == hash_of(key)) {
                same_hash++;
            }
        }
        if (same_hash == 2) {
            throw std::length_error("a third key with the same hash");
        }
        Slot entry{key, value, true};
        while (!place(entry)) {
            grow();
        }
        count++;
        return true;
    }

    /** Deletion: empties the slot. True if the key was there. O(1) in every case. */
    bool remove(const K &key) {
        for (int row = 0; row < 2; row++) {
            Slot &s = rows[row][slot_of(row, key)];
            if (s.taken && s.key == key) {
                s = Slot{};
                count--;
                return true;
            }
        }
        return false;
    }

private:
    /**
     * Puts the entry in its slot, and whatever it pushes out in the other row, and so on. False when that
     * does not end; entry is then the one left over.
     */
    bool place(Slot &entry) {
        for (int move = 0; move <= MOST_MOVES; move++) {
            int row = move % 2;
            std::swap(entry, rows[row][slot_of(row, entry.key)]);
            if (!entry.taken) {
                return true;                    /* the slot was free, so nothing was pushed out */
            }
        }
        return false;
    }

    /** Doubles both rows, as often as it takes for every entry to find a slot. O(n). */
    void grow() {
        Slot *old[2] = {rows[0], rows[1]};
        int old_slots = slots_in_row;
        bool all_placed = false;
        while (!all_placed) {
            if (slots_in_row > old_slots) {
                delete[] rows[0];               /* a try that did not work out */
                delete[] rows[1];
            }
            slots_in_row *= 2;
            rows[0] = new Slot[slots_in_row];
            rows[1] = new Slot[slots_in_row];
            all_placed = true;
            for (int i = 0; i < 2 * old_slots && all_placed; i++) {
                Slot entry = old[i / old_slots][i % old_slots];     /* a copy: old must survive a failed try */
                all_placed = !entry.taken || place(entry);
            }
        }
        delete[] old[0];
        delete[] old[1];
    }

    Slot *rows[2];
    int slots_in_row = 8;
    int count = 0;
};

#endif

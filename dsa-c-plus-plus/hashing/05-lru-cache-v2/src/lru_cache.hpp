/**
 * A cache that holds a fixed number of entries and, when it is full, drops the least recently used one.
 *
 * Two structures share the same entries. A hash table finds an entry by its key in one step on average. A
 * doubly linked list keeps the entries in order of use, so an entry that is used can be unlinked from the
 * middle and put at the newest end, and the oldest dropped, each in one step. Neither alone would do: the
 * table has no order, and the list has no quick way to find a key.
 *
 * The key type needs == and a function hash_of(key), and equal keys must have equal hashes.
 */
#ifndef LRU_CACHE_HPP
#define LRU_CACHE_HPP

#include <stdexcept>

#include "hash.hpp"

template <typename K, typename V>
class LruCache {
public:
    /** One entry. It is in two lists at once: its bucket's chain, and the line from newest to oldest. */
    struct Entry {
        K key;
        V value;
        Entry *next_in_chain = nullptr;
        Entry *newer = nullptr;
        Entry *older = nullptr;
    };

    /** An empty cache for at most capacity entries. It never holds more, so its buckets never grow. */
    explicit LruCache(int capacity) : room(checked(capacity)), buckets(new Entry *[2 * room]()) {
    }

    ~LruCache() {
        while (first != nullptr) {
            Entry *next = first->older;
            delete first;
            first = next;
        }
        delete[] buckets;
    }

    LruCache(const LruCache &) = delete;
    LruCache &operator=(const LruCache &) = delete;

    int size() const {
        return count;
    }

    /** The newest entry, or nullptr; the rest follow through older. Looking does not count as using. */
    const Entry *newest() const {
        return first;
    }

    /** The first entry in the chain where a key would be, or nullptr. */
    const Entry *chain_of(const K &key) const {
        return buckets[bucket_of(key)];
    }

    /** The address of the value for key, which becomes the newest entry; or nullptr, a miss. Average O(1), worst O(n). */
    const V *get(const K &key) {
        Entry *entry = find(key);
        if (entry == nullptr) {
            return nullptr;
        }
        unlink(entry);
        link_as_newest(entry);
        return &entry->value;
    }

    /** Puts a value in as the newest entry. If the cache is full, the oldest entry goes. Average O(1), worst O(n). */
    void put(const K &key, const V &value) {
        Entry *entry = find(key);
        if (entry != nullptr) {
            entry->value = value;
            unlink(entry);
        } else {
            if (count == room) {
                drop_oldest();
            }
            Entry *&bucket = buckets[bucket_of(key)];
            entry = new Entry{key, value, bucket};
            bucket = entry;
            count++;
        }
        link_as_newest(entry);
    }

private:
    static int checked(int capacity) {
        if (capacity < 1) {
            throw std::invalid_argument("a cache needs room for at least one entry");
        }
        return capacity;
    }

    unsigned bucket_of(const K &key) const {
        return hash_of(key) % (2 * static_cast<unsigned>(room));
    }

    Entry *find(const K &key) const {
        Entry *entry = buckets[bucket_of(key)];
        while (entry != nullptr && !(entry->key == key)) {
            entry = entry->next_in_chain;
        }
        return entry;
    }

    void drop_oldest() {
        Entry *gone = last;
        Entry **link = &buckets[bucket_of(gone->key)];
        while (*link != gone) {
            link = &(*link)->next_in_chain;
        }
        *link = gone->next_in_chain;
        unlink(gone);
        delete gone;
        count--;
    }

    /** Takes an entry out of the line: its two neighbours are linked to each other. O(1). */
    void unlink(Entry *entry) {
        (entry->newer == nullptr ? first : entry->newer->older) = entry->older;
        (entry->older == nullptr ? last : entry->older->newer) = entry->newer;
    }

    void link_as_newest(Entry *entry) {
        entry->newer = nullptr;
        entry->older = first;
        (first == nullptr ? last : first->newer) = entry;
        first = entry;
    }

    int room;
    Entry **buckets;
    Entry *first = nullptr;         /* the newest */
    Entry *last = nullptr;          /* the oldest */
    int count = 0;
};

#endif

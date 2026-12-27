/**
 * A hash table with separate chaining: an array of linked lists, and a sum that says which list a key is in.
 *
 * The hash function turns a key into a number, and the remainder after dividing by the number of
 * buckets gives the bucket. Keys that land in the same bucket share a chain, searched one node at a
 * time. With more than 3 entries for every 4 buckets the table doubles, so the chains stay short: O(1) on
 * average. If every key landed in one bucket it would be one long list: O(n).
 *
 * Chains are walked recursively: look at one node, then call the same function for the rest.
 *
 * The key type needs == and a function hash_of(key), and equal keys must have equal hashes.
 */
#ifndef CHAINED_HASH_TABLE_HPP
#define CHAINED_HASH_TABLE_HPP

#include "hash.hpp"

template <typename K, typename V>
class ChainedHashTable {
public:
    /** One entry: a key, its value, and the next entry in the same chain. */
    struct Node {
        K key;
        V value;
        Node *next;
    };

    ChainedHashTable() : buckets(new Node *[8]()) {
    }

    ~ChainedHashTable() {
        for (int b = 0; b < count_of_buckets; b++) {
            while (buckets[b] != nullptr) {
                Node *next = buckets[b]->next;
                delete buckets[b];
                buckets[b] = next;
            }
        }
        delete[] buckets;
    }

    ChainedHashTable(const ChainedHashTable &) = delete;
    ChainedHashTable &operator=(const ChainedHashTable &) = delete;

    int size() const {
        return count;
    }

    /** The number of buckets. */
    int capacity() const {
        return count_of_buckets;
    }

    /** The bucket a key belongs in: the hash modulo the number of buckets. */
    int bucket_of(const K &key) const {
        return static_cast<int>(hash_of(key) % static_cast<unsigned>(count_of_buckets));
    }

    /** The first node of a bucket's chain, or nullptr: for looking at the table from outside. */
    const Node *chain(int bucket) const {
        return buckets[bucket];
    }

    /** Search: the address of the value for key, or nullptr. Best and average O(1), worst O(n). */
    const V *get(const K &key) const {
        const Node *node = find(buckets[bucket_of(key)], key);
        return node == nullptr ? nullptr : &node->value;
    }

    /** Insertion, or replacement when the key is there. True for a new key. Average O(1), worst O(n). */
    bool put(const K &key, const V &value) {
        Node *node = find(buckets[bucket_of(key)], key);
        if (node != nullptr) {
            node->value = value;
            return false;
        }
        if (4 * (count + 1) > 3 * count_of_buckets) {
            grow();
        }
        int b = bucket_of(key);
        buckets[b] = new Node{key, value, buckets[b]};      /* the new node goes first in its chain */
        count++;
        return true;
    }

    /** Deletion. True if the key was there. Average O(1), worst O(n). */
    bool remove(const K &key) {
        if (!remove_from(&buckets[bucket_of(key)], key)) {
            return false;
        }
        count--;
        return true;
    }

private:
    static Node *find(Node *node, const K &key) {
        if (node == nullptr || node->key == key) {      /* base cases: the end of the chain, or found */
            return node;
        }
        return find(node->next, key);
    }

    /** link is the address of whatever points at the rest of the chain. */
    static bool remove_from(Node **link, const K &key) {
        if (*link == nullptr) {
            return false;
        }
        if ((*link)->key == key) {
            Node *gone = *link;
            *link = gone->next;                 /* whatever pointed at the node now points past it */
            delete gone;
            return true;
        }
        return remove_from(&(*link)->next, key);
    }

    void move_chain(Node *node) {
        if (node == nullptr) {
            return;
        }
        Node *next = node->next;
        move(node);
        move_chain(next);
    }

    void move(Node *node) {
        int b = bucket_of(node->key);
        node->next = buckets[b];
        buckets[b] = node;
    }

    /** Doubles the number of buckets. Every key's bucket is worked out again, so every node may move. O(n). */
    void grow() {
        Node **old = buckets;
        int old_count = count_of_buckets;
        count_of_buckets = 2 * old_count;
        buckets = new Node *[count_of_buckets]();
        for (int b = 0; b < old_count; b++) {
            move_chain(old[b]);
        }
        delete[] old;
    }

    Node **buckets;
    int count_of_buckets = 8;
    int count = 0;
};

#endif

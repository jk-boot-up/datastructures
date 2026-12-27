/**
 * A hash set: a hash table that keeps only keys, so it answers one question, "is it in?", in O(1) on average.
 *
 * An element's hash gives its bucket, and elements in the same bucket are chained. Adding looks along the
 * chain first, which is why an element is never in the set twice. The buckets are doubled when there are
 * more than 3 elements for every 4 of them, so the chains stay short.
 *
 * Chains are walked recursively: look at one node, then call the same function for the rest.
 *
 * The element type needs == and a function hash_of(element), and equal elements must have equal hashes.
 */
#ifndef HASH_SET_HPP
#define HASH_SET_HPP

#include "hash.hpp"

template <typename T>
class HashSet {
public:
    struct Node {
        T element;
        Node *next;
    };

    HashSet() : buckets(new Node *[8]()) {
    }

    ~HashSet() {
        for (int b = 0; b < count_of_buckets; b++) {
            while (buckets[b] != nullptr) {
                Node *next = buckets[b]->next;
                delete buckets[b];
                buckets[b] = next;
            }
        }
        delete[] buckets;
    }

    HashSet(const HashSet &) = delete;
    HashSet &operator=(const HashSet &) = delete;

    int size() const {
        return count;
    }

    int capacity() const {
        return count_of_buckets;
    }

    int bucket_of(const T &element) const {
        return static_cast<int>(hash_of(element) % static_cast<unsigned>(count_of_buckets));
    }

    /** The first node of a bucket's chain, or nullptr: for looking at the set from outside. */
    const Node *chain(int bucket) const {
        return buckets[bucket];
    }

    /** Is the element in the set? Best and average O(1), worst O(n). */
    bool contains(const T &element) const {
        return contains(buckets[bucket_of(element)], element);
    }

    /** Puts the element in; false when it was in already, and nothing changed. Average O(1), worst O(n). */
    bool add(const T &element) {
        if (contains(element)) {
            return false;
        }
        if (4 * (count + 1) > 3 * count_of_buckets) {
            grow();
        }
        int b = bucket_of(element);
        buckets[b] = new Node{element, buckets[b]};
        count++;
        return true;
    }

    /** Takes the element out; false when it was not in. Average O(1), worst O(n). */
    bool remove(const T &element) {
        if (!remove_from(&buckets[bucket_of(element)], element)) {
            return false;
        }
        count--;
        return true;
    }

    /** Union: adds everything that is in the other set. O(m) on average. */
    void add_all(const HashSet &other) {
        for (int b = 0; b < other.count_of_buckets; b++) {
            add_chain(other.buckets[b], nullptr);
        }
    }

    /** Intersection: adds everything that is in both a and b. O(n) on average: one look in b for each of a. */
    void add_common(const HashSet &a, const HashSet &b) {
        for (int bucket = 0; bucket < a.count_of_buckets; bucket++) {
            add_chain(a.buckets[bucket], &b);
        }
    }

private:
    /** Adds the elements of a chain, or only those that are also in filter when there is one. */
    void add_chain(const Node *node, const HashSet *filter) {
        if (node == nullptr) {
            return;
        }
        if (filter == nullptr || filter->contains(node->element)) {
            add(node->element);
        }
        add_chain(node->next, filter);
    }

    static bool contains(const Node *node, const T &element) {
        if (node == nullptr) {                  /* base case: the chain has ended */
            return false;
        }
        return node->element == element || contains(node->next, element);
    }

    /** link is the address of whatever points at the rest of the chain. */
    static bool remove_from(Node **link, const T &element) {
        if (*link == nullptr) {
            return false;
        }
        if ((*link)->element == element) {
            Node *gone = *link;
            *link = gone->next;                 /* whatever pointed at the node now points past it */
            delete gone;
            return true;
        }
        return remove_from(&(*link)->next, element);
    }

    /** Doubles the buckets and puts every node in the bucket it now belongs in. O(n). */
    void grow() {
        Node **old = buckets;
        int old_count = count_of_buckets;
        count_of_buckets = 2 * old_count;
        buckets = new Node *[count_of_buckets]();
        for (int b = 0; b < old_count; b++) {
            for (Node *node = old[b]; node != nullptr;) {
                Node *next = node->next;
                int to = bucket_of(node->element);
                node->next = buckets[to];
                buckets[to] = node;
                node = next;
            }
        }
        delete[] old;
    }

    Node **buckets;
    int count_of_buckets = 8;
    int count = 0;
};

#endif

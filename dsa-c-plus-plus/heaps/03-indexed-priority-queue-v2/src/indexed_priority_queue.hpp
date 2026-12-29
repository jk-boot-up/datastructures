/**
 * An indexed priority queue: a binary heap in which every item can be found, so its priority can be changed.
 *
 * The items are numbered from 0. The heap keeps the numbers of the items, with the smallest priority at the front.
 * A second array says, for each item, at which place of the heap it is now. Whenever an item moves, both are
 * changed. So an item is found in one step, and after a change it only has to climb or sink.
 *
 * The priority type needs <, and a default value, because new E[n] fills every place.
 */
#ifndef INDEXED_PRIORITY_QUEUE_HPP
#define INDEXED_PRIORITY_QUEUE_HPP

#include <stdexcept>

template <typename E>
class IndexedPriorityQueue {
public:
    static constexpr int NOT_IN = -1;

    /** An empty queue for the items 0 to items - 1. O(items). */
    explicit IndexedPriorityQueue(int items)
        : items(items), heap(new int[items]), places(new int[items]), priorities(new E[items]) {
        for (int item = 0; item < items; item++) {
            places[item] = NOT_IN;
        }
    }

    ~IndexedPriorityQueue() {
        delete[] heap;
        delete[] places;
        delete[] priorities;
    }

    IndexedPriorityQueue(const IndexedPriorityQueue &) = delete;
    IndexedPriorityQueue &operator=(const IndexedPriorityQueue &) = delete;

    int size() const {
        return count;
    }

    bool contains(int item) const {
        return place_of(item) != NOT_IN;
    }

    /** The place of an item in the heap, or NOT_IN. O(1). */
    int place_of(int item) const {
        if (item < 0 || item >= items) {
            throw std::out_of_range("no such item");
        }
        return places[item];
    }

    /** The item at a place of the heap, where place 0 is the front. */
    int item_at(int place) const {
        if (place < 0 || place >= count) {
            throw std::out_of_range("no such place in the heap");
        }
        return heap[place];
    }

    const E &priority_of(int item) const {
        if (!contains(item)) {
            throw std::out_of_range("the item is not in the queue");
        }
        return priorities[item];
    }

    /** Insertion: at the end, and then up. False if the item was in already. Average O(1), worst O(log n). */
    bool insert(int item, const E &priority) {
        if (contains(item)) {
            return false;
        }
        priorities[item] = priority;
        set(count, item);
        count++;
        climb(item);
        return true;
    }

    /** Gives an item a new priority, smaller or larger. False if the item is not in. O(log n). */
    bool change(int item, const E &priority) {
        if (!contains(item)) {
            return false;
        }
        priorities[item] = priority;
        climb(item);                            /* only one of the two does anything */
        sink(item);
        return true;
    }

    /** The item with the smallest priority, which stays in the queue. O(1). */
    int first() const {
        if (count == 0) {
            throw std::underflow_error("underflow: the queue is empty");
        }
        return heap[0];
    }

    /** Takes the item with the smallest priority out. O(log n). */
    int remove_first() {
        int item = first();
        remove(item);
        return item;
    }

    /** Takes any item out: the last one goes to its place, and then up or down. False if it was not in. O(log n). */
    bool remove(int item) {
        if (!contains(item)) {
            return false;
        }
        count--;
        int last = heap[count];
        set(places[item], last);
        places[item] = NOT_IN;
        if (last != item) {
            climb(last);
            sink(last);
        }
        return true;
    }

private:
    /** Puts an item at a place, and writes the place down. The two arrays are only ever changed together. */
    void set(int place, int item) {
        heap[place] = item;
        places[item] = place;
    }

    bool before(int item, int other) const {
        return priorities[item] < priorities[other];
    }

    void climb(int item) {
        int place = places[item];
        while (place > 0 && before(item, heap[(place - 1) / 2])) {
            set(place, heap[(place - 1) / 2]);
            place = (place - 1) / 2;
        }
        set(place, item);
    }

    void sink(int item) {
        int place = places[item];
        while (2 * place + 1 < count) {
            int below = 2 * place + 1;
            if (below + 1 < count && before(heap[below + 1], heap[below])) {
                below++;                        /* the one of the two below that comes first */
            }
            if (!before(heap[below], item)) {
                break;
            }
            set(place, heap[below]);
            place = below;
        }
        set(place, item);
    }

    int items;
    int *heap;                      /* the item at each place, row after row */
    int *places;                    /* the place of each item, or NOT_IN */
    E *priorities;                  /* the priority of each item */
    int count = 0;
};

#endif

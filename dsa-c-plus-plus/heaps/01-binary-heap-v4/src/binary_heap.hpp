/**
 * A binary heap: the smallest element is always at the front, and nothing else is promised.
 *
 * It is a binary tree in which no element is smaller than the one above it. Every row is full, except that the
 * last one may still be filling from the left. Such a tree has no gaps, so it needs no pointers and is kept in an
 * array, row after row: the element above place i is at (i - 1) / 2, and the two below it are at 2i + 1 and 2i + 2.
 *
 * A new element starts at the end and climbs while it is smaller than the one above. When the first one is taken,
 * the last takes its place and sinks while one below it is smaller. Both ways are at most as long as the tree is
 * high.
 * Climbing and sinking are written recursively, one call for each row.
 *
 * The element type needs <, and a default value, because new E[n] fills every place.
 */
#ifndef BINARY_HEAP_HPP
#define BINARY_HEAP_HPP

#include <stdexcept>

template <typename E>
class BinaryHeap {
public:
    BinaryHeap() : arr(new E[8]), capacity(8) {
    }

    /** A heap of n values at once: every place that has something below it sinks, from the last to the first. O(n). */
    BinaryHeap(const E *values, int n) : arr(new E[n > 8 ? n : 8]), capacity(n > 8 ? n : 8), count(n) {
        for (int i = 0; i < n; i++) {
            arr[i] = values[i];
        }
        for (int place = n / 2 - 1; place >= 0; place--) {
            sink(place, E(arr[place]));
        }
    }

    ~BinaryHeap() {
        delete[] arr;
    }

    BinaryHeap(const BinaryHeap &) = delete;
    BinaryHeap &operator=(const BinaryHeap &) = delete;

    int size() const {
        return count;
    }

    /** The element at a place of the array, where place 0 is the front. */
    const E &at(int place) const {
        if (place < 0 || place >= count) {
            throw std::out_of_range("no such place in the heap");
        }
        return arr[place];
    }

    /** Insertion: at the end, and then up. Best and average O(1), worst O(log n), and O(n) when the array has to grow, which is rare. */
    void insert(const E &value) {
        E fresh = value;                       /* a copy: value may lie in the array that is about to be replaced */
        if (count == capacity) {
            E *bigger = new E[2 * capacity];
            for (int i = 0; i < count; i++) {
                bigger[i] = arr[i];
            }
            delete[] arr;
            arr = bigger;
            capacity *= 2;
        }
        count++;
        climb(count - 1, fresh);
    }

    /** The smallest element, which stays in the heap. O(1). */
    const E &first() const {
        if (count == 0) {
            throw std::underflow_error("underflow: the heap is empty");
        }
        return arr[0];
    }

    /** Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(log n). */
    E remove_first() {
        E smallest = first();
        count--;
        if (count > 0) {
            sink(0, E(arr[count]));
        }
        return smallest;
    }

private:
    /** Finds the place for a value that starts at the given place, on the way up. */
    void climb(int place, const E &value) {
        int above = (place - 1) / 2;
        if (place == 0 || !(value < arr[above])) {
            arr[place] = value;                 /* base case: nothing larger is above it */
        } else {
            arr[place] = arr[above];
            climb(above, value);
        }
    }

    /** Finds the place for a value that starts at the given place, on the way down. */
    void sink(int place, const E &value) {
        int below = 2 * place + 1;
        if (below + 1 < count && arr[below + 1] < arr[below]) {
            below++;                            /* the smaller of the two below */
        }
        if (below >= count || !(arr[below] < value)) {
            arr[place] = value;                 /* base case: nothing smaller is below it */
        } else {
            arr[place] = arr[below];
            sink(below, value);
        }
    }

    E *arr;
    int capacity;
    int count = 0;
};

#endif

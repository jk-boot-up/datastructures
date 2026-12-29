/**
 * A d-ary heap: a heap in which every element has up to d others below it, where a binary heap has two.
 *
 * The rule is the same: no element is smaller than the one above it, so the smallest is at the front. The rows
 * are kept one after another in an array: with d ways down, the element above place i is at (i - 1) / d, and the
 * ones below it are at d x i + 1 up to d x i + d.
 *
 * With more ways down there are fewer rows. So a new element climbs a shorter way. An element that sinks has a
 * shorter way too, but has to be compared with all the d below it in each row.
 * Climbing and sinking are written recursively, one call for each row.
 *
 * The element type needs <, and a default value, because new E[n] fills every place.
 */
#ifndef D_ARY_HEAP_HPP
#define D_ARY_HEAP_HPP

#include <stdexcept>

template <typename E>
class DAryHeap {
public:
    /** An empty heap in which up to this many elements are below each one: 2 makes it a binary heap. */
    explicit DAryHeap(int ways) : d(checked(ways)), arr(new E[8]), capacity(8) {
    }

    /** A heap of n values at once: every place that has something below it sinks, from the last to the first. O(n). */
    DAryHeap(int ways, const E *values, int n)
        : d(checked(ways)), arr(new E[n > 8 ? n : 8]), capacity(n > 8 ? n : 8), count(n) {
        for (int i = 0; i < n; i++) {
            arr[i] = values[i];
        }
        for (int place = (n - 2 + d) / d - 1; place >= 0; place--) {
            sink(place, E(arr[place]));
        }
    }

    ~DAryHeap() {
        delete[] arr;
    }

    DAryHeap(const DAryHeap &) = delete;
    DAryHeap &operator=(const DAryHeap &) = delete;

    int ways() const {
        return d;
    }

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

    /** Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(d x log n / log d). */
    E remove_first() {
        E smallest = first();
        count--;
        if (count > 0) {
            sink(0, E(arr[count]));
        }
        return smallest;
    }

private:
    static int checked(int ways) {
        if (ways < 2) {
            throw std::invalid_argument("a heap needs at least 2 ways down");
        }
        return ways;
    }

    /** The place of the smallest element just below a place, or -1 when nothing is below it. */
    int smallest_below(int place) const {
        int first = d * place + 1;
        int smallest = first;
        for (int next = first + 1; next < first + d && next < count; next++) {
            smallest = arr[next] < arr[smallest] ? next : smallest;
        }
        return first < count ? smallest : -1;
    }

    /** Finds the place for a value that starts at the given place, on the way up. */
    void climb(int place, const E &value) {
        int above = (place - 1) / d;
        if (place == 0 || !(value < arr[above])) {
            arr[place] = value;                 /* base case: nothing larger is above it */
        } else {
            arr[place] = arr[above];
            climb(above, value);
        }
    }

    /** Finds the place for a value that starts at the given place, on the way down. */
    void sink(int place, const E &value) {
        int below = smallest_below(place);
        if (below < 0 || !(arr[below] < value)) {
            arr[place] = value;                 /* base case: nothing smaller is below it */
        } else {
            arr[place] = arr[below];
            sink(below, value);
        }
    }

    int d;                          /* the number of ways down */
    E *arr;
    int capacity;
    int count = 0;
};

#endif

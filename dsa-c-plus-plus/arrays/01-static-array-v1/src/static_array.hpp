/**
 * A static (fixed-capacity) array of integers: n elements in arr[0] to arr[n - 1], in one block of memory.
 *
 * Reaching arr[i] is one step, because its address is computed: base + i x element size. Inserting or
 * deleting in the middle shifts the elements after it. The capacity never changes.
 */
#ifndef STATIC_ARRAY_HPP
#define STATIC_ARRAY_HPP

#include <ostream>
#include <stdexcept>

class StaticArray {
public:
    explicit StaticArray(int capacity) : arr(new int[checked(capacity)]), max(capacity) {
    }

    ~StaticArray() {
        delete[] arr;
    }

    StaticArray(const StaticArray &) = delete;
    StaticArray &operator=(const StaticArray &) = delete;

    int size() const {
        return n;
    }

    int capacity() const {
        return max;
    }

    bool is_full() const {
        return n == max;
    }

    /** Access: the element at index i. O(1) in every case. */
    const int &get(int i) const {
        check_index(i);
        return arr[i];
    }

    /** Update: replaces the element at index i. O(1) in every case. */
    void update(int i, const int &value) {
        check_index(i);
        arr[i] = value;
    }

    /** Insertion at pos (0 to n): shifts the elements from pos onwards right. Best O(1), average and worst O(n). */
    void insert_at(int pos, const int &value) {
        if (is_full()) {
            throw std::overflow_error("overflow: the array is full");
        }
        if (pos < 0 || pos > n) {
            throw std::out_of_range("no such position");
        }
        for (int i = n - 1; i >= pos; i--) {
            arr[i + 1] = arr[i];
        }
        arr[pos] = value;
        n++;
    }

    /** Deletion at pos: shifts the elements after pos left. Best O(1), average and worst O(n). */
    int delete_at(int pos) {
        if (n == 0) {
            throw std::underflow_error("underflow: the array is empty");
        }
        check_index(pos);
        int deleted = arr[pos];
        for (int i = pos; i < n - 1; i++) {
            arr[i] = arr[i + 1];
        }
        n--;
        return deleted;
    }

    /** Linear search: the first index holding key, or -1. Best O(1), average and worst O(n). */
    int linear_search(const int &key) const {
        for (int i = 0; i < n; i++) {
            if (arr[i] == key) {
                return i;
            }
        }
        return -1;
    }

    /** Binary search in a sorted array: discard half each time. Best O(1), average and worst O(log n). */
    int binary_search(const int &key) const {
        int low = 0;
        int high = n - 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;       /* not (low + high) / 2, which can overflow */
            if (arr[mid] == key) {
                return mid;
            }
            if (arr[mid] < key) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return -1;
    }

    /** The index of the largest element (the first, on a tie), or -1 when empty. O(n). */
    int find_max() const {
        if (n == 0) {
            return -1;
        }
        int largest = 0;
        for (int i = 1; i < n; i++) {
            if (arr[largest] < arr[i]) {
                largest = i;
            }
        }
        return largest;
    }

    /** The sum of the elements. O(n). */
    long sum() const {
        long total = 0;
        for (int i = 0; i < n; i++) {
            total += arr[i];
        }
        return total;
    }

    /** Reverses the elements in place, swapping from the ends inward. O(n). */
    void reverse() {
        for (int i = 0, j = n - 1; i < j; i++, j--) {
            swap(i, j);
        }
    }

    /** Traversal: every element in order. O(n). */
    void traverse(std::ostream &out) const {
        out << '[';
        for (int i = 0; i < n; i++) {
            out << (i > 0 ? ", " : "") << arr[i];
        }
        out << ']';
    }

private:
    static int checked(int capacity) {
        if (capacity < 0) {
            throw std::invalid_argument("capacity must not be negative");
        }
        return capacity;
    }

    void check_index(int i) const {
        if (i < 0 || i >= n) {
            throw std::out_of_range("no such index");
        }
    }

    void swap(int i, int j) {
        int t = arr[i];
        arr[i] = arr[j];
        arr[j] = t;
    }

    int *arr;
    int max;
    int n = 0;
};

#endif

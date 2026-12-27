/**
 * A static (fixed-capacity) array of integers: n elements in arr[0] to arr[n - 1], in one block of memory.
 *
 * Reaching arr[i] is one step, because its address is computed: base + i x element size. Inserting or
 * deleting in the middle shifts the elements after it. The capacity never changes.
 *
 * Every operation that repeats is written recursively: deal with one element (or one half), then call
 * the same function for the rest. The calls that wait keep a frame each on the call stack, so extra
 * space is O(n) for a walk and O(log n) for binary search.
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
        shift_right(n - 1, pos);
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
        shift_left(pos);
        n--;
        return deleted;
    }

    /** Linear search: the first index holding key, or -1. Best O(1), average and worst O(n). */
    int linear_search(const int &key) const {
        return linear_search(key, 0);
    }

    /** Binary search in a sorted array: discard half each time. Best O(1), average and worst O(log n). */
    int binary_search(const int &key) const {
        return binary_search(key, 0, n - 1);
    }

    /** The index of the largest element (the first, on a tie), or -1 when empty. O(n). */
    int find_max() const {
        return n == 0 ? -1 : find_max(0);
    }

    /** The sum of the elements. O(n). */
    long sum() const {
        return sum(0);
    }

    /** Reverses the elements in place, swapping from the ends inward. O(n). */
    void reverse() {
        reverse(0, n - 1);
    }

    /** Traversal: every element in order. O(n). */
    void traverse(std::ostream &out) const {
        out << '[';
        traverse(out, 0);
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

    void shift_right(int i, int pos) {
        if (i < pos) {                      /* base case: everything from pos onwards has moved */
            return;
        }
        arr[i + 1] = arr[i];
        shift_right(i - 1, pos);
    }

    void shift_left(int i) {
        if (i >= n - 1) {                   /* base case: the last element has moved */
            return;
        }
        arr[i] = arr[i + 1];
        shift_left(i + 1);
    }

    int linear_search(const int &key, int i) const {
        if (i == n) {
            return -1;
        }
        return arr[i] == key ? i : linear_search(key, i + 1);
    }

    int binary_search(const int &key, int low, int high) const {
        if (low > high) {
            return -1;
        }
        int mid = low + (high - low) / 2;
        if (arr[mid] == key) {
            return mid;
        }
        return arr[mid] < key ? binary_search(key, mid + 1, high) : binary_search(key, low, mid - 1);
    }

    int find_max(int i) const {
        if (i == n - 1) {                   /* base case: one element is the largest of itself */
            return i;
        }
        int rest = find_max(i + 1);
        return arr[i] < arr[rest] ? rest : i;
    }

    long sum(int i) const {
        return i == n ? 0 : arr[i] + sum(i + 1);
    }

    void reverse(int i, int j) {
        if (i >= j) {
            return;
        }
        swap(i, j);
        reverse(i + 1, j - 1);
    }

    void traverse(std::ostream &out, int i) const {
        if (i == n) {
            return;
        }
        out << (i > 0 ? ", " : "") << arr[i];
        traverse(out, i + 1);
    }

    int *arr;
    int max;
    int n = 0;
};

#endif

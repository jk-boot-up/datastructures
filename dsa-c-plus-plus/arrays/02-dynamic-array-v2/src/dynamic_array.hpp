/**
 * A dynamic array of strings: a static array inside, replaced by a bigger one when it is full.
 *
 * When there is no room, a new array of twice the capacity is made and every element is copied across.
 * Doubling makes those copies rare, so an append costs O(1) amortised. When only a quarter is in use
 * the array is halved, so spare memory stays in proportion to the size.
 *
 * Every walk, shift and copy is written recursively, one element per call, so it needs O(n) of call
 * stack: a resize of a very long array overflows it.
 */
#ifndef DYNAMIC_ARRAY_HPP
#define DYNAMIC_ARRAY_HPP

#include <ostream>
#include <stdexcept>
#include <string>

class DynamicArray {
public:
    static const int INITIAL_CAPACITY = 4;

    DynamicArray() : arr(new std::string[INITIAL_CAPACITY]) {
    }

    ~DynamicArray() {
        delete[] arr;
    }

    DynamicArray(const DynamicArray &) = delete;
    DynamicArray &operator=(const DynamicArray &) = delete;

    int size() const {
        return count;
    }

    int capacity() const {
        return max;
    }

    bool is_empty() const {
        return count == 0;
    }

    /** Access: the element at index i. O(1) in every case. */
    const std::string &get(int i) const {
        check_index(i);
        return arr[i];
    }

    /** Update: replaces the element at index i. O(1) in every case. */
    void update(int i, const std::string &value) {
        check_index(i);
        arr[i] = value;
    }

    /** Insertion at the end. Best O(1), worst O(n) when it has to grow; O(1) amortised. */
    void append(const std::string &value) {
        insert_at(count, value);
    }

    /** Insertion at pos (0 to size): shifts the elements from pos onwards right. O(n), and O(1) amortised at the end. */
    void insert_at(int pos, const std::string &value) {
        if (pos < 0 || pos > count) {
            throw std::out_of_range("no such position");
        }
        std::string copy = value;                    /* value may be an element of this array, about to move */
        if (count == max) {
            resize(2 * max);
        }
        shift_right(count - 1, pos);
        arr[pos] = copy;
        count++;
    }

    /** Deletion at the end. O(1) amortised, O(n) when it has to shrink. */
    std::string delete_at_end() {
        return delete_at(count - 1);
    }

    /** Deletion at pos: shifts the elements after pos left. Best O(1), average and worst O(n). */
    std::string delete_at(int pos) {
        if (is_empty()) {
            throw std::underflow_error("underflow: the array is empty");
        }
        check_index(pos);
        std::string deleted = arr[pos];
        shift_left(pos);
        count--;
        if (max > INITIAL_CAPACITY && count <= max / 4) {
            resize(max / 2);
        }
        return deleted;
    }

    /** Linear search: the first index holding key, or -1. Best O(1), average and worst O(n). */
    int linear_search(const std::string &key) const {
        return linear_search(key, 0);
    }

    /** Traversal: every element in order. O(n). */
    void traverse(std::ostream &out) const {
        out << '[';
        traverse(out, 0);
        out << ']';
    }

private:
    void check_index(int i) const {
        if (i < 0 || i >= count) {
            throw std::out_of_range("no such index");
        }
    }

    /** Moves every element into a new array of another capacity. O(n). */
    void resize(int new_capacity) {
        std::string *other = new std::string[new_capacity];
        copy_into(other, 0);
        delete[] arr;
        arr = other;
        max = new_capacity;
    }

    void copy_into(std::string *other, int i) const {
        if (i == count) {                   /* base case: every element is copied */
            return;
        }
        other[i] = arr[i];
        copy_into(other, i + 1);
    }

    void shift_right(int i, int pos) {
        if (i < pos) {
            return;
        }
        arr[i + 1] = arr[i];
        shift_right(i - 1, pos);
    }

    void shift_left(int i) {
        if (i >= count - 1) {
            return;
        }
        arr[i] = arr[i + 1];
        shift_left(i + 1);
    }

    int linear_search(const std::string &key, int i) const {
        if (i == count) {
            return -1;
        }
        return arr[i] == key ? i : linear_search(key, i + 1);
    }

    void traverse(std::ostream &out, int i) const {
        if (i == count) {
            return;
        }
        out << (i > 0 ? ", " : "") << arr[i];
        traverse(out, i + 1);
    }

    std::string *arr;
    int max = INITIAL_CAPACITY;
    int count = 0;
};

#endif

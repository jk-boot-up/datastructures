/**
 * A deque (double-ended queue) of strings: elements join and leave at both ends.
 *
 * The elements sit in a circular array: head is the index of the first one, and position i is
 * arr[(head + i) % capacity]. Inserting at the front steps head back one place, wrapping from index 0
 * to the last index, so nothing is shifted at either end. A full array is replaced by one twice as
 * big: that insert is O(n), but it is rare, so an insert is O(1) amortised.
 */
#ifndef DEQUE_HPP
#define DEQUE_HPP

#include <ostream>
#include <stdexcept>
#include <string>

class Deque {
public:
    explicit Deque(int capacity) : arr(new std::string[checked(capacity)]), max(capacity) {
    }

    ~Deque() {
        delete[] arr;
    }

    Deque(const Deque &) = delete;
    Deque &operator=(const Deque &) = delete;

    int size() const {
        return count;
    }

    int capacity() const {
        return max;
    }

    bool is_empty() const {
        return count == 0;
    }

    /** The index of the front element in the array. */
    int front_index() const {
        return head;
    }

    /** Insertion at the front: step head back one place and write there. O(1) amortised, O(n) worst case. */
    void insert_front(const std::string &value) {
        grow_if_full();
        head = (head - 1 + max) % max;      /* + max: the % of a negative number is negative */
        arr[head] = value;
        count++;
    }

    /** Insertion at the rear: write in the place after the last element. O(1) amortised, O(n) worst case. */
    void insert_rear(const std::string &value) {
        grow_if_full();
        arr[(head + count) % max] = value;
        count++;
    }

    /** Deletion at the front: head moves on one place. O(1) in every case. */
    std::string delete_front() {
        std::string value = front();
        head = (head + 1) % max;
        count--;
        return value;
    }

    /** Deletion at the rear: there is one element fewer. O(1) in every case. */
    std::string delete_rear() {
        std::string value = rear();
        count--;
        return value;
    }

    /** The element at the front, left where it is. O(1). */
    const std::string &front() const {
        check_not_empty();
        return arr[head];
    }

    /** The element at the rear, left where it is. O(1). */
    const std::string &rear() const {
        check_not_empty();
        return arr[(head + count - 1) % max];
    }

    /** Display: every element from the front to the rear. O(n). */
    void display(std::ostream &out) const {
        out << '[';
        for (int i = 0; i < count; i++) {
            out << (i > 0 ? ", " : "") << arr[(head + i) % max];
        }
        out << ']';
    }

    /** The array as it lies in memory, "-" for a place not in use. */
    void display_places(std::ostream &out) const {
        out << '|';
        for (int i = 0; i < max; i++) {
            if ((i - head + max) % max < count) {
                out << ' ' << arr[i] << " |";
            } else {
                out << " - |";
            }
        }
    }

private:
    static int checked(int capacity) {
        if (capacity < 1) {
            throw std::invalid_argument("capacity must be at least 1");
        }
        return capacity;
    }

    void check_not_empty() const {
        if (is_empty()) {
            throw std::underflow_error("underflow: the deque is empty");
        }
    }

    /** Replaces a full array with one twice as big, copying the elements in order from index 0. O(n). */
    void grow_if_full() {
        if (count < max) {
            return;
        }
        std::string *bigger = new std::string[2 * max];
        for (int i = 0; i < count; i++) {
            bigger[i] = arr[(head + i) % max];
        }
        delete[] arr;
        arr = bigger;
        max *= 2;
        head = 0;
    }

    std::string *arr;
    int max;
    int head = 0;
    int count = 0;
};

#endif

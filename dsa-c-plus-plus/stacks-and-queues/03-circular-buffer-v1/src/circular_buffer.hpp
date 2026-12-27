/**
 * A circular buffer of strings: a fixed array whose end joins back to its beginning, so when it is full
 * each new element replaces the oldest one.
 *
 * head is the index of the oldest element and count says how many are in use. The element i places
 * after the oldest is in arr[(head + i) % capacity]: the remainder turns the place after the last one
 * into place 0. Nothing is shifted and the array never grows, so writing and reading are always O(1).
 */
#ifndef CIRCULAR_BUFFER_HPP
#define CIRCULAR_BUFFER_HPP

#include <ostream>
#include <stdexcept>
#include <string>

class CircularBuffer {
public:
    explicit CircularBuffer(int capacity) : arr(new std::string[checked(capacity)]), max(capacity) {
    }

    ~CircularBuffer() {
        delete[] arr;
    }

    CircularBuffer(const CircularBuffer &) = delete;
    CircularBuffer &operator=(const CircularBuffer &) = delete;

    int size() const {
        return count;
    }

    int capacity() const {
        return max;
    }

    bool is_empty() const {
        return count == 0;
    }

    bool is_full() const {
        return count == max;
    }

    /** The index of the oldest element. */
    int head_index() const {
        return head;
    }

    /** The index the next element will be written to. */
    int tail_index() const {
        return (head + count) % max;
    }

    /**
     * Write: stores the element after the newest one, replacing the oldest when the buffer is full.
     * O(1) in every case. Returns true if an element was replaced.
     */
    bool write(const std::string &value) {
        arr[tail_index()] = value;
        if (is_full()) {
            head = (head + 1) % max;        /* the second oldest is now the oldest */
            return true;
        }
        count++;
        return false;
    }

    /** Read: takes the oldest element out. O(1) in every case. */
    std::string read() {
        if (is_empty()) {
            throw std::underflow_error("underflow: the buffer is empty");
        }
        std::string value = arr[head];
        head = (head + 1) % max;
        count--;
        return value;
    }

    /** The element i places after the oldest, left where it is. O(1): the index is computed. */
    const std::string &get(int i) const {
        if (i < 0 || i >= count) {
            throw std::out_of_range("no element at that position");
        }
        return arr[(head + i) % max];
    }

    /** Display: the elements from the oldest to the newest. O(n). */
    void display(std::ostream &out) const {
        out << '[';
        for (int i = 0; i < count; i++) {
            out << (i > 0 ? ", " : "") << get(i);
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

    std::string *arr;
    int max;
    int head = 0;
    int count = 0;
};

#endif

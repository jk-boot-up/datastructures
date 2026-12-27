/**
 * A stack of strings on a fixed array: elements are added and removed at one end only, the top.
 *
 * The elements sit in arr[0] to arr[top], and top is the index of the last one pushed, so an empty
 * stack has top == -1. Push and pop move top by one and touch one place, however many elements
 * there are. The last element in is the first out (LIFO).
 */
#ifndef STACK_HPP
#define STACK_HPP

#include <ostream>
#include <stdexcept>
#include <string>

class Stack {
public:
    /** An empty stack with room for capacity elements. */
    explicit Stack(int capacity) : arr(new std::string[checked(capacity)]), max(capacity) {
    }

    ~Stack() {
        delete[] arr;
    }

    /* The stack owns its array, so it is not copied: two owners would both delete it. */
    Stack(const Stack &) = delete;
    Stack &operator=(const Stack &) = delete;

    int size() const {
        return top + 1;
    }

    int capacity() const {
        return max;
    }

    /** The index of the top element, or -1 when the stack is empty. */
    int top_index() const {
        return top;
    }

    bool is_empty() const {
        return top == -1;
    }

    bool is_full() const {
        return top == max - 1;
    }

    /** Push: moves top up one place and stores the element there. O(1) in every case. */
    void push(const std::string &value) {
        if (is_full()) {
            throw std::overflow_error("overflow: the stack is full");
        }
        top++;
        arr[top] = value;
    }

    /** Pop: takes the top element and moves top down one place. O(1) in every case. */
    std::string pop() {
        if (is_empty()) {
            throw std::underflow_error("underflow: the stack is empty");
        }
        std::string value = arr[top];
        top--;
        return value;
    }

    /** Peek: the top element, left where it is. O(1) in every case. */
    const std::string &peek() const {
        if (is_empty()) {
            throw std::underflow_error("underflow: the stack is empty");
        }
        return arr[top];
    }

    /** Search: how far below the top the nearest match is, or -1. Best O(1), average and worst O(n). */
    int search(const std::string &key) const {
        for (int i = top; i >= 0; i--) {
            if (arr[i] == key) {
                return top - i;
            }
        }
        return -1;
    }

    /** Display: every element from the bottom to the top. O(n). */
    void display(std::ostream &out) const {
        out << '[';
        for (int i = 0; i <= top; i++) {
            out << (i > 0 ? ", " : "") << arr[i];
        }
        out << (is_empty() ? "]" : " <- top]");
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
    int top = -1;
};

#endif

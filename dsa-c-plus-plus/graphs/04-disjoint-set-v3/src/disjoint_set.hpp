/**
 * Elements in groups that never overlap, for two questions: are these two in the same group, and make one group of
 * these two.
 *
 * Each element points at one above it, and the one at the top stands for the whole group. Two rules keep the way to
 * the top short. When two groups are joined, the top of the smaller one goes below the top of the larger one. And
 * after each search, all elements on the way point straight at the top.
 *
 * The element type needs a default value, because new V[capacity] fills every place.
 */
#ifndef DISJOINT_SET_HPP
#define DISJOINT_SET_HPP

#include <stdexcept>

template <typename V>
class DisjointSet {
public:
    explicit DisjointSet(int capacity)
        : capacity(capacity), elements(new V[capacity]), aboves(new int[capacity]), counts(new int[capacity]) {
    }

    ~DisjointSet() {
        delete[] elements;
        delete[] aboves;
        delete[] counts;
    }

    DisjointSet(const DisjointSet &) = delete;
    DisjointSet &operator=(const DisjointSet &) = delete;

    int size() const {
        return count;
    }

    int groups() const {
        return group_count;
    }

    /** Adds an element, which is a group of its own, and returns its number. O(1). */
    int add(const V &element) {
        if (count == capacity) {
            throw std::overflow_error("overflow: there is no room for another element");
        }
        elements[count] = element;
        aboves[count] = count;
        counts[count] = 1;
        group_count++;
        return count++;
    }

    const V &element(int number) const {
        check(number);
        return elements[number];
    }

    /** The number of the element above, or the element's own number when it is at the top. */
    int above(int number) const {
        check(number);
        return aboves[number];
    }

    /** The top of an element's group. Average almost O(1) over many searches, worst O(log n) for a single one. */
    int find(int number) {
        check(number);
        int top = number;
        while (aboves[top] != top) {
            top = aboves[top];
        }
        while (aboves[number] != top) {         /* the same way again: all on it now point straight at the top */
            int next = aboves[number];
            aboves[number] = top;
            number = next;
        }
        return top;
    }

    bool connected(int a, int b) {
        return find(a) == find(b);
    }

    /** How many elements the group of this one has. */
    int members(int number) {
        return counts[find(number)];
    }

    /** Makes one group of two. False if they were in the same group. Costs two searches, and O(1) after that. */
    bool join(int a, int b) {
        int top = find(a), other = find(b);
        if (top == other) {
            return false;
        }
        if (counts[top] < counts[other]) {
            int smaller = top;
            top = other;
            other = smaller;
        }
        aboves[other] = top;
        counts[top] += counts[other];
        group_count--;
        return true;
    }

private:
    void check(int number) const {
        if (number < 0 || number >= count) {
            throw std::out_of_range("no such element");
        }
    }

    int capacity;
    V *elements;
    int *aboves;                    /* the number of the element above, or its own number at the top */
    int *counts;                    /* at the top: how many elements the group has */
    int count = 0;
    int group_count = 0;
};

#endif

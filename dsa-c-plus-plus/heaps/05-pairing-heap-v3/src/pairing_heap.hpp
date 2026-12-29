/**
 * A pairing heap: a heap of nodes with pointers that puts work off until it has to be done.
 *
 * A node may have any number of nodes below it, and none of them is smaller. To merge two heaps, their two top
 * nodes are compared, and the larger one is hung below the smaller one. That is all, and an insertion is the same.
 *
 * The tidying up is left to the removal. When the top is taken, a row of nodes is left. First they are joined
 * in pairs, and then the pairs are joined to one heap, from the last to the first.
 * That is written with two loops.
 *
 * The element type needs only <.
 */
#ifndef PAIRING_HEAP_HPP
#define PAIRING_HEAP_HPP

#include <stdexcept>

template <typename E>
class PairingHeap {
public:
    struct Node {
        E value;
        Node *below = nullptr;      /* the first of the nodes below this one */
        Node *next = nullptr;       /* the next node with the same node above */
    };

    PairingHeap() = default;

    ~PairingHeap() {
        clear();
    }

    PairingHeap(const PairingHeap &) = delete;
    PairingHeap &operator=(const PairingHeap &) = delete;

    const Node *root() const {
        return top;
    }

    int size() const {
        return count;
    }

    /** Insertion: a heap with only the new element is merged with this one. O(1). */
    void insert(const E &value) {
        top = join(top, new Node{value});
        count++;
    }

    /** Takes every element of another heap, which is empty afterwards. O(1). */
    void merge(PairingHeap &other) {
        if (&other != this) {
            top = join(top, other.top);
            count += other.count;
            other.top = nullptr;
            other.count = 0;
        }
    }

    /** The smallest element, which stays in the heap. O(1). */
    const E &first() const {
        if (top == nullptr) {
            throw std::underflow_error("underflow: the heap is empty");
        }
        return top->value;
    }

    /** Takes the smallest element out, and joins the row that is left. Average O(log n) over many, worst O(n) for one. */
    E remove_first() {
        E smallest = first();
        Node *gone = top;
        top = join_all(gone->below);
        delete gone;
        count--;
        return smallest;
    }

private:
    /** Deletes every node with a loop: lower nodes are turned up to the top until the top has only a next one. */
    void clear() {
        while (top != nullptr) {
            Node *next = top->below;
            if (next != nullptr) {
                top->below = next->next;
                next->next = top;
            } else {
                next = top->next;
                delete top;
            }
            top = next;
        }
    }

    /** Hangs the larger one of two top nodes below the smaller one. Either may be nullptr. */
    static Node *join(Node *a, Node *b) {
        if (a == nullptr || b == nullptr) {
            return a == nullptr ? b : a;
        }
        Node *upper = b->value < a->value ? b : a;
        Node *under = upper == a ? b : a;
        under->next = upper->below;
        upper->below = under;
        return upper;
    }

    static Node *join_all(Node *first) {
        Node *pairs = nullptr;                          /* the pairs so far, the last one first */
        while (first != nullptr) {
            Node *second = first->next;
            Node *rest = second == nullptr ? nullptr : second->next;
            first->next = nullptr;
            if (second != nullptr) {
                second->next = nullptr;
            }
            Node *pair = join(first, second);
            pair->next = pairs;
            pairs = pair;
            first = rest;
        }
        Node *upper = nullptr;
        while (pairs != nullptr) {
            Node *rest = pairs->next;
            pairs->next = nullptr;
            upper = join(pairs, upper);
            pairs = rest;
        }
        return upper;
    }

    Node *top = nullptr;
    int count = 0;
};

#endif

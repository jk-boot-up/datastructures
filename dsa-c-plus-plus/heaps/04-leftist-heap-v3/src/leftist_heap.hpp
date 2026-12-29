/**
 * A leftist heap: a heap of nodes with pointers, made for merging.
 *
 * No element is smaller than the one above it, so the smallest is at the top. There is one more rule. For
 * each node, count the steps to the nearest empty place below it. On the left this is never fewer than on the
 * right. So the way that always goes right is short: with n elements it has at most log2(n + 1) nodes.
 *
 * Two heaps are merged along these two short ways, and nothing else is touched. Everything else is a merge:
 * a new element is a heap of one, and when the first is taken, the two parts below it are merged.
 * Merging is written with a loop that goes down and one that comes back up.
 *
 * The element type needs only <.
 */
#ifndef LEFTIST_HEAP_HPP
#define LEFTIST_HEAP_HPP

#include <stdexcept>

template <typename E>
class LeftistHeap {
public:
    struct Node {
        E value;
        int way = 1;                /* the nodes from here to an empty place, always going right */
        Node *left = nullptr;
        Node *right = nullptr;
    };

    LeftistHeap() = default;

    ~LeftistHeap() {
        clear();
    }

    LeftistHeap(const LeftistHeap &) = delete;
    LeftistHeap &operator=(const LeftistHeap &) = delete;

    const Node *root() const {
        return top;
    }

    int size() const {
        return count;
    }

    /** Insertion: a heap with only the new element is merged with this one. Best O(1), worst O(log n). */
    void insert(const E &value) {
        top = join(top, new Node{value});
        count++;
    }

    /** Takes every element of another heap, which is empty afterwards. O(log n). */
    void merge(LeftistHeap &other) {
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

    /** Takes the smallest element out: the two parts below it are merged. O(log n). */
    E remove_first() {
        E smallest = first();
        Node *gone = top;
        top = join(gone->left, gone->right);
        delete gone;
        count--;
        return smallest;
    }

private:
    /** Deletes every node with a loop: left nodes are turned up to the top until the top has only a right one. */
    void clear() {
        while (top != nullptr) {
            Node *next = top->left;
            if (next != nullptr) {
                top->left = next->right;
                next->right = top;
            } else {
                next = top->right;
                delete top;
            }
            top = next;
        }
    }

    /** Puts the longer way on the left, and counts the way on the right again. */
    static void settle(Node *node) {
        if (node->left == nullptr || (node->right != nullptr && node->left->way < node->right->way)) {
            Node *side = node->left;
            node->left = node->right;
            node->right = side;
        }
        node->way = node->right == nullptr ? 1 : node->right->way + 1;
    }

    /** Merges two parts, either of which may be empty, and returns the top node. */
    static Node *join(Node *one, Node *two) {
        Node *back = nullptr;                           /* the way back: each node on it points up for now */
        while (one != nullptr && two != nullptr) {
            if (two->value < one->value) {
                Node *other = one;
                one = two;
                two = other;
            }
            Node *next = one->right;
            one->right = back;
            back = one;
            one = next;
        }
        Node *upper = one == nullptr ? two : one;
        while (back != nullptr) {
            Node *above = back->right;
            back->right = upper;
            settle(back);
            upper = back;
            back = above;
        }
        return upper;
    }

    Node *top = nullptr;
    int count = 0;
};

#endif

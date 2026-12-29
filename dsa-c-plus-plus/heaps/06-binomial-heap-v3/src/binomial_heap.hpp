/**
 * A binomial heap: a row of trees with 1, 2, 4, 8, ... nodes, and never two of the same size.
 *
 * In each tree nothing is smaller than what is above it. Two trees of the same size become one of twice the size
 * by a single comparison. So the row looks like the number of elements written with ones and twos: 7 is 4 + 2 + 1.
 *
 * To merge two heaps is to add two such numbers. Where both have a tree of the same size, the two are joined and
 * carried to the next size. With n elements there are at most log2(n) + 1 trees, so that is quick.
 * The adding is written as a loop over the sizes.
 *
 * The element type needs only <.
 */
#ifndef BINOMIAL_HEAP_HPP
#define BINOMIAL_HEAP_HPP

#include <stdexcept>

template <typename E>
class BinomialHeap {
public:
    struct Node {
        E value;
        int size = 1;               /* the nodes in the tree that begins here: 1, 2, 4, 8, ... */
        Node *below = nullptr;      /* the first of the nodes below this one, the one with the largest tree */
        Node *next = nullptr;       /* the next node below the same one, or the next tree of the heap */
    };

    BinomialHeap() = default;

    ~BinomialHeap() {
        clear();
    }

    BinomialHeap(const BinomialHeap &) = delete;
    BinomialHeap &operator=(const BinomialHeap &) = delete;

    const Node *root() const {
        return top;
    }

    int size() const {
        return count;
    }

    /** Insertion: a heap with only the new element is merged with this one. Best and average O(1), worst O(log n). */
    void insert(const E &value) {
        top = join(top, new Node{value});
        count++;
    }

    /** Takes every element of another heap, which is empty afterwards. O(log n). */
    void merge(BinomialHeap &other) {
        if (&other != this) {
            top = join(top, other.top);
            count += other.count;
            other.top = nullptr;
            other.count = 0;
        }
    }

    /** The smallest element, which stays in the heap. O(log n). */
    const E &first() const {
        return smallest_top()->value;
    }

    /** Takes the smallest element out. The trees below it are a heap too, and are merged with the others. O(log n). */
    E remove_first() {
        Node *gone = smallest_top();
        Node **link_to_it = &top;
        while (*link_to_it != gone) {
            link_to_it = &(*link_to_it)->next;
        }
        *link_to_it = gone->next;
        Node *trees = nullptr;                  /* the ones below it, turned round: the smallest tree first */
        for (Node *tree = gone->below; tree != nullptr; ) {
            Node *next = tree->next;
            tree->next = trees;
            trees = tree;
            tree = next;
        }
        top = join(top, trees);
        E smallest = gone->value;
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

    /** The top of the tree with the smallest element. There are at most log2(n) + 1 trees to look at. */
    Node *smallest_top() const {
        if (top == nullptr) {
            throw std::underflow_error("underflow: the heap is empty");
        }
        Node *smallest = top;
        for (Node *tree = top->next; tree != nullptr; tree = tree->next) {
            if (tree->value < smallest->value) {
                smallest = tree;
            }
        }
        return smallest;
    }

    /** Makes one tree of two that have the same size: the larger top goes below the smaller one. */
    static Node *link(Node *a, Node *b) {
        Node *upper = b->value < a->value ? b : a;
        Node *under = upper == a ? b : a;
        under->next = upper->below;
        upper->below = under;
        upper->size *= 2;
        return upper;
    }

    /** Adds two rows of trees, as two numbers are added, with a tree that is carried to the next size. */
    static Node *join(Node *a, Node *b) {
        Node *first = nullptr;
        Node *last = nullptr;
        Node *carry = nullptr;
        while (carry != nullptr || (a != nullptr && b != nullptr)) {
            int size = carry != nullptr ? carry->size : a->size < b->size ? a->size : b->size;
            Node *one = carry;
            carry = nullptr;
            if (a != nullptr && a->size == size) {
                Node *rest = a->next;
                if (one == nullptr) {
                    one = a;
                } else {
                    carry = link(one, a);
                    one = nullptr;
                }
                a = rest;
            }
            if (b != nullptr && b->size == size) {
                Node *rest = b->next;
                if (one == nullptr) {
                    one = b;
                } else {
                    carry = link(one, b);
                    one = nullptr;
                }
                b = rest;
            }
            if (one != nullptr) {          /* the only one of its size, so it stays */
                if (last == nullptr) {
                    first = one;
                } else {
                    last->next = one;
                }
                last = one;
            }
        }
        Node *others = a == nullptr ? b : a;
        if (last == nullptr) {
            return others;
        }
        last->next = others;
        return first;
    }

    Node *top = nullptr;
    int count = 0;
};

#endif

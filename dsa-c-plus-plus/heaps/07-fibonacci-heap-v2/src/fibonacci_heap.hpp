/**
 * A Fibonacci heap: a ring of trees, made for elements that often become smaller.
 *
 * In each tree nothing is smaller than what is above it, and the heap remembers the smallest of the tops. A new
 * element is a tree of its own. When an element becomes smaller than the one above it, it is taken off, with
 * everything below it, and is a tree of its own as well. A node that loses a second one is taken off too, so the
 * trees do not become thin.
 *
 * The tidying up is left to the removal: trees whose tops have the same number of nodes right below them are joined,
 * until all these numbers are different.
 *
 * The element type needs only <.
 */
#ifndef FIBONACCI_HEAP_HPP
#define FIBONACCI_HEAP_HPP

#include <stdexcept>

template <typename E>
class FibonacciHeap {
public:
    /** The heap hands out the node when an element comes in, so that its value can be made smaller later. */
    struct Node {
        E value;
        Node *above = nullptr;
        Node *below = nullptr;      /* one of the nodes below this one */
        Node *left = this;          /* the neighbours: all nodes below the same one stand in a ring */
        Node *right = this;
        int children = 0;           /* how many nodes stand right below this one */
        bool lost_one = false;      /* one of them has been taken away already */

        explicit Node(const E &value) : value(value) {
        }
    };

    FibonacciHeap() = default;

    /** Deletes every node: the ones below a top become tops themselves, before it goes. */
    ~FibonacciHeap() {
        while (top != nullptr) {
            top = without_first();
        }
    }

    FibonacciHeap(const FibonacciHeap &) = delete;
    FibonacciHeap &operator=(const FibonacciHeap &) = delete;

    int size() const {
        return count;
    }

    /** The node with the smallest element, which stays in the heap. O(1). */
    const Node *first() const {
        if (top == nullptr) {
            throw std::underflow_error("underflow: the heap is empty");
        }
        return top;
    }

    /** Insertion: one more tree in the ring. Returns the node, which is needed to make its value smaller. O(1). */
    Node *insert(const E &value) {
        Node *node = new Node(value);
        add_tree(node);
        count++;
        return node;
    }

    /** Takes every tree of another heap, which is empty afterwards: two rings become one. O(1). */
    void merge(FibonacciHeap &other) {
        if (&other == this || other.top == nullptr) {
            return;
        }
        if (top == nullptr) {
            top = other.top;
        } else {
            Node *end = top->left, *other_end = other.top->left;
            end->right = other.top;
            other.top->left = end;
            other_end->right = top;
            top->left = other_end;
            if (other.top->value < top->value) {
                top = other.top;
            }
        }
        count += other.count;
        other.top = nullptr;
        other.count = 0;
    }

    /** Makes an element of this heap smaller. O(1) on average over many operations. */
    void decrease(Node *node, const E &value) {
        if (node->value < value) {
            throw std::invalid_argument("the new value is larger than the old one");
        }
        node->value = value;
        Node *above = node->above;
        if (above != nullptr && value < above->value) {
            take_off(node);
            while (above->above != nullptr && above->lost_one) {        /* it loses its second one, so it goes too */
                Node *next = above->above;
                take_off(above);
                above = next;
            }
            above->lost_one = above->above != nullptr;
        }
        if (value < top->value) {
            top = node;
        }
    }

    /** Takes the smallest element out, and tidies up. Average O(log n) over many operations, worst O(n) for one. */
    E remove_first() {
        E smallest = first()->value;
        Node *rest = without_first();
        top = nullptr;
        tidy_up(rest);
        count--;
        return smallest;
    }

private:
    static constexpr int MOST_CHILDREN = 64;    /* more than any heap that fits in memory can need */

    /** Deletes the first node; the ones below it become trees of their own. Returns a node of the ring that is left. */
    Node *without_first() {
        Node *gone = top;
        while (gone->below != nullptr) {
            Node *child = gone->below;
            leave_ring(child);
            child->above = nullptr;
            child->lost_one = false;
            join_ring(gone, child);
        }
        Node *rest = gone->right == gone ? nullptr : gone->right;
        leave_ring(gone);
        delete gone;
        return rest;
    }

    /** Joins trees whose tops have the same number of children, until there are no two alike. */
    void tidy_up(Node *ring) {
        Node *trees[MOST_CHILDREN] = {};        /* the tree whose top has 0, 1, 2, ... children */
        while (ring != nullptr) {
            Node *tree = ring;
            ring = tree->right == tree ? nullptr : tree->right;
            leave_ring(tree);
            while (trees[tree->children] != nullptr) {
                Node *other = trees[tree->children];
                trees[tree->children] = nullptr;
                tree = link(other, tree);
            }
            trees[tree->children] = tree;
        }
        for (Node *tree : trees) {
            if (tree != nullptr) {
                add_tree(tree);
            }
        }
    }

    /** Hangs the larger one of two tops below the smaller one. */
    static Node *link(Node *a, Node *b) {
        Node *upper = b->value < a->value ? b : a;
        Node *under = upper == a ? b : a;
        under->above = upper;
        if (upper->below == nullptr) {
            upper->below = under;
        } else {
            join_ring(upper->below, under);
        }
        upper->children++;
        return upper;
    }

    /** Takes a node away from the one above it, and makes it a tree of the heap. */
    void take_off(Node *node) {
        leave_ring(node);
        node->above = nullptr;
        node->lost_one = false;
        add_tree(node);
    }

    void add_tree(Node *tree) {
        if (top == nullptr) {
            top = tree;
            return;
        }
        join_ring(top, tree);
        if (tree->value < top->value) {
            top = tree;
        }
    }

    /** Puts a single node to the left of another one, which is the end of the ring that begins there. */
    static void join_ring(Node *place, Node *node) {
        node->left = place->left;
        node->right = place;
        place->left->right = node;
        place->left = node;
    }

    /** Takes a node out of its ring. The node above it must not point at it any more. */
    static void leave_ring(Node *node) {
        if (node->above != nullptr) {
            node->above->children--;
            if (node->above->below == node) {
                node->above->below = node->right == node ? nullptr : node->right;
            }
        }
        node->left->right = node->right;
        node->right->left = node->left;
        node->left = node->right = node;
    }

    Node *top = nullptr;                        /* the smallest of the tops */
    int count = 0;
};

#endif

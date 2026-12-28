/**
 * An interval tree: a search tree ordered by the start of each interval, where every node also knows the latest
 * end in its part of the tree.
 *
 * The latest end is what makes it quick. When everything in a part has ended before the time in question, that
 * whole part can be left out. An interval does not include its end, so one that ends at 10 and one that starts at
 * 10 do not clash.
 *
 * This tree does not balance itself, so intervals that arrive in order make a line. The turns of an AVL tree or a
 * red-black tree can be added; a turned node works out its latest end again.
 *
 * Written recursively, one call for each row.
 *
 * The type of the starts and ends needs only <.
 */
#ifndef INTERVAL_TREE_HPP
#define INTERVAL_TREE_HPP

#include <stdexcept>

template <typename K>
class IntervalTree {
public:
    struct Node {
        K start;
        K end;
        K latest;                  /* the latest end of this interval and of all those below it */
        Node *left = nullptr;
        Node *right = nullptr;
    };

    /** Called with each interval found, in order. context is whatever the caller passed in. */
    using Visit = void (*)(const K &start, const K &end, void *context);

    IntervalTree() = default;

    /** Deletes every node with a loop: left nodes are turned up to the top until the top has only a right one. */
    ~IntervalTree() {
        while (top != nullptr) {
            if (top->left != nullptr) {
                Node *left = top->left;
                top->left = left->right;
                left->right = top;
                top = left;
            } else {
                Node *right = top->right;
                delete top;
                top = right;
            }
        }
    }

    IntervalTree(const IntervalTree &) = delete;
    IntervalTree &operator=(const IntervalTree &) = delete;

    const Node *root() const {
        return top;
    }

    int size() const {
        return count;
    }

    /** Adds an interval. False if the same one was there. Average O(log n), worst O(n). */
    bool insert(const K &start, const K &end) {
        check(start, end);
        bool added = insert(top, start, end);
        count += added;
        return added;
    }

    /** Takes an interval out. False if it was not there. Average O(log n), worst O(n). */
    bool remove(const K &start, const K &end) {
        bool removed = remove(top, start, end);
        count -= removed;
        return removed;
    }

    /** Some interval that clashes with this one, or nullptr when the time is free. Average O(log n), worst O(n). */
    const Node *any_clash(const K &start, const K &end) const {
        check(start, end);
        return any_clash(top, start, end);
    }

    /** Visits all intervals that clash with this one, in order. Average O(k x log n) for k of them, worst O(n). */
    void clashes(const K &start, const K &end, Visit visit, void *context) const {
        check(start, end);
        clashes(top, start, end, visit, context);
    }

private:
    Node *top = nullptr;
    int count = 0;

    static void check(const K &start, const K &end) {
        if (!(start < end)) {
            throw std::invalid_argument("an interval must start before it ends");
        }
    }

    /** By start, and by end when the starts are equal. */
    static bool is_before(const K &start, const K &end, const K &other_start, const K &other_end) {
        return start < other_start || (!(other_start < start) && end < other_end);
    }

    static bool ends_after(const Node *node, const K &time) {
        return node != nullptr && time < node->latest;
    }

    static bool clash(const Node *node, const K &start, const K &end) {
        return node->start < end && start < node->end;
    }

    /** Works out a node's latest end from its own and those of the two nodes below it. */
    static void tidy(Node *node) {
        node->latest = node->end;
        if (ends_after(node->left, node->latest)) {
            node->latest = node->left->latest;
        }
        if (ends_after(node->right, node->latest)) {
            node->latest = node->right->latest;
        }
    }

    static bool insert(Node *&place, const K &start, const K &end) {
        if (place == nullptr) {                 /* base case: an empty place takes the new node */
            place = new Node{start, end, end};
            return true;
        }
        bool added = false;
        if (is_before(start, end, place->start, place->end)) {
            added = insert(place->left, start, end);
        } else if (is_before(place->start, place->end, start, end)) {
            added = insert(place->right, start, end);
        }
        tidy(place);
        return added;
    }

    static bool remove(Node *&place, const K &start, const K &end) {
        Node *node = place;
        if (node == nullptr) {
            return false;
        }
        bool removed = true;
        if (is_before(start, end, node->start, node->end)) {
            removed = remove(node->left, start, end);
        } else if (is_before(node->start, node->end, start, end)) {
            removed = remove(node->right, start, end);
        } else if (node->left == nullptr || node->right == nullptr) {
            place = node->left == nullptr ? node->right : node->left;
            delete node;
            return true;
        } else {                                /* two sides: the next interval takes this place */
            const Node *next = node->right;
            while (next->left != nullptr) {
                next = next->left;
            }
            node->start = next->start;
            node->end = next->end;
            remove(node->right, node->start, node->end);
        }
        tidy(node);
        return removed;
    }

    static const Node *any_clash(const Node *node, const K &start, const K &end) {
        if (node == nullptr || clash(node, start, end)) {
            return node;
        }
        return any_clash(ends_after(node->left, start) ? node->left : node->right, start, end);
    }

    static void clashes(const Node *node, const K &start, const K &end, Visit visit, void *context) {
        if (!ends_after(node, start)) {         /* base case: everything here has ended by then */
            return;
        }
        clashes(node->left, start, end, visit, context);
        if (node->start < end) {
            if (clash(node, start, end)) {
                visit(node->start, node->end, context);
            }
            clashes(node->right, start, end, visit, context);
        }
    }
};

#endif

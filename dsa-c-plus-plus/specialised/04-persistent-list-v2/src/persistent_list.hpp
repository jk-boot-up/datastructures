/**
 * A list that never changes. Each change gives a new list, and the old one stays as it was.
 *
 * The two share all nodes behind the change. Only the nodes in front of it have to be made again, because the first
 * of them has to lead to something new, and so has the one before it, up to the front. A node counts who leads to it,
 * and goes when nobody does any more.
 *
 * The changes are written recursively: each call makes one node, and leaves the rest of the list to the next call.
 */
#ifndef PERSISTENT_LIST_HPP
#define PERSISTENT_LIST_HPP

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

class PersistentList {
public:
    struct Node {
        std::string value;
        std::shared_ptr<Node> next;             /* it counts how many lead to the next node */
    };

    PersistentList() = default;
    PersistentList(const PersistentList &other) = default;      /* the copy leads to the same nodes */

    PersistentList &operator=(PersistentList other) {
        std::swap(first, other.first);
        std::swap(count, other.count);
        return *this;
    }

    /** Lets go of the nodes in a loop, for one inside the other would be too deep for a long list. */
    ~PersistentList() {
        while (first != nullptr && first.use_count() == 1) {
            std::shared_ptr<Node> next = std::move(first->next);
            first = std::move(next);
        }
    }

    int size() const {
        return count;
    }

    const Node *head() const {
        return first.get();
    }

    /** O(1) at the front, O(n) at the end. */
    const std::string &get(int place) const {
        check(place, count - 1);
        const Node *node = first.get();
        for (int i = 0; i < place; i++) {
            node = node->next.get();
        }
        return node->value;
    }

    /** A list with one more value at the front. Always O(1): one new node, and all others are shared. */
    PersistentList with_first(const std::string &value) const {
        return PersistentList(new_node(value, first), count + 1);
    }

    /** The list behind the first value. Always O(1), and nothing is made. */
    PersistentList without_first() const {
        if (count == 0) {
            throw std::underflow_error("the list is empty");
        }
        return PersistentList(first->next, count - 1);
    }

    /** A list with another value at a place. Best O(1), average and worst O(n). */
    PersistentList with(int place, const std::string &value) const {
        check(place, count - 1);
        return PersistentList(changed(first, place, value), count);
    }

    /** A list with one more value at a place, and all from there on come behind it. Best O(1), average and worst O(n). */
    PersistentList with_inserted(int place, const std::string &value) const {
        check(place, count);
        return PersistentList(inserted(first, place, value), count + 1);
    }

    /** A list without the value at a place. Best O(1), average and worst O(n). */
    PersistentList without(int place) const {
        check(place, count - 1);
        return PersistentList(taken_out(first, place), count - 1);
    }

private:
    using Link = std::shared_ptr<Node>;

    PersistentList(Link first, int count) : first(std::move(first)), count(count) {
    }

    static Link new_node(const std::string &value, Link next) {
        return std::make_shared<Node>(Node{value, std::move(next)});
    }

    static Link changed(const Link &node, int place, const std::string &value) {
        return place == 0 ? new_node(value, node->next) : new_node(node->value, changed(node->next, place - 1, value));
    }

    static Link inserted(const Link &node, int place, const std::string &value) {
        return place == 0 ? new_node(value, node) : new_node(node->value, inserted(node->next, place - 1, value));
    }

    static Link taken_out(const Link &node, int place) {
        return place == 0 ? node->next : new_node(node->value, taken_out(node->next, place - 1));
    }

    void check(int place, int last) const {
        if (place < 0 || place > last) {
            throw std::out_of_range("no such place in the list");
        }
    }

    Link first;
    int count = 0;
};

#endif

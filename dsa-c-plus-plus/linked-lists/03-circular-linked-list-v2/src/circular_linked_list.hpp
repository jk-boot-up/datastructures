/**
 * A circular linked list of strings: the last node's next points back at the first, so there is no end.
 *
 * The list keeps one pointer, tail, to the last node: the first is one step on, at tail->next, so
 * both ends are within reach. No next is ever nullptr, so a walk must stop when it is back where it
 * began, not when it runs out of nodes.
 *
 * The walks are written recursively. The base case is reaching tail, the last node of the lap; each
 * waiting call keeps a frame on the call stack, so a lap of n nodes needs O(n) extra space.
 */
#ifndef CIRCULAR_LINKED_LIST_HPP
#define CIRCULAR_LINKED_LIST_HPP

#include <ostream>
#include <stdexcept>
#include <string>

class CircularLinkedList {
public:
    CircularLinkedList() = default;

    ~CircularLinkedList() {
        while (!is_empty()) {
            delete_at_beginning();
        }
    }

    CircularLinkedList(const CircularLinkedList &) = delete;
    CircularLinkedList &operator=(const CircularLinkedList &) = delete;

    bool is_empty() const {
        return tail == nullptr;
    }

    /** The first element: whose turn it is. O(1). */
    const std::string &first() const {
        check_not_empty();
        return tail->next->data;
    }

    /** Moves the turn on: the first node becomes the last. One pointer changes. O(1). */
    void rotate() {
        check_not_empty();
        tail = tail->next;
    }

    /** Count: one lap. O(n). */
    int count() const {
        return is_empty() ? 0 : count(tail->next);
    }

    /** Insertion at the beginning: between the last node and the first. O(1) in every case. */
    void insert_at_beginning(const std::string &value) {
        if (is_empty()) {
            tail = new Node{value, nullptr};
            tail->next = tail;                      /* a list of one points at itself */
        } else {
            tail->next = new Node{value, tail->next};
        }
    }

    /** Insertion at the end: the same place in the circle; then the new node becomes tail. O(1). */
    void insert_at_end(const std::string &value) {
        insert_at_beginning(value);
        tail = tail->next;
    }

    /** Deletion at the beginning. O(1) in every case. */
    std::string delete_at_beginning() {
        check_not_empty();
        return delete_after(tail);
    }

    /** Deletion at the end: a lap to find the node before tail. O(n). */
    std::string delete_at_end() {
        check_not_empty();
        return delete_after(before_tail(tail->next));
    }

    /** Deletes the first element equal to key. Best O(1), average and worst O(n). Returns false if absent. */
    bool delete_by_key(const std::string &key) {
        if (is_empty()) {
            return false;
        }
        return delete_by_key(tail, key);
    }

    /** Search: how many turns until key, or -1. Best O(1), average and worst O(n). */
    int search(const std::string &key) const {
        if (is_empty()) {
            return -1;
        }
        return search(tail->next, key, 0);
    }

    /** Display: one lap, and back to where it began. O(n). */
    void display(std::ostream &out) const {
        if (is_empty()) {
            out << "(empty)";
            return;
        }
        display(tail->next, out);
        out << "(back to " << first() << ')';
    }

private:
    struct Node {
        std::string data;
        Node *next;
    };

    void check_not_empty() const {
        if (is_empty()) {
            throw std::underflow_error("underflow: the list is empty");
        }
    }

    /** Unlinks and deletes the node after this one. The only node is the node after itself. */
    std::string delete_after(Node *before) {
        Node *old = before->next;
        std::string value = old->data;
        if (old == before) {
            tail = nullptr;
        } else {
            before->next = old->next;
            if (old == tail) {
                tail = before;
            }
        }
        delete old;
        return value;
    }

    int count(const Node *node) const {
        return node == tail ? 1 : 1 + count(node->next);
    }

    Node *before_tail(Node *node) const {
        return node->next == tail ? node : before_tail(node->next);
    }

    bool delete_by_key(Node *before, const std::string &key) {
        if (before->next->data == key) {
            delete_after(before);
            return true;
        }
        return before->next == tail ? false : delete_by_key(before->next, key);
    }

    int search(const Node *node, const std::string &key, int pos) const {
        if (node->data == key) {
            return pos;
        }
        return node == tail ? -1 : search(node->next, key, pos + 1);
    }

    void display(const Node *node, std::ostream &out) const {
        out << node->data << " -> ";
        if (node != tail) {
            display(node->next, out);
        }
    }

    Node *tail = nullptr;
};

#endif

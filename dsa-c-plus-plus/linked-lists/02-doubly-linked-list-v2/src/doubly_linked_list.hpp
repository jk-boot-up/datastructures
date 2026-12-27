/**
 * A doubly linked list of strings: each node points at the node after it and the node before it.
 *
 * The list keeps head, the first node, and tail, the last. The second pointer in each node costs
 * memory and one more change per operation, and buys two things: the list can be walked backwards, and
 * the last node can be deleted in one step.
 *
 * The walks are written recursively: deal with one node, then call the same function for the rest.
 * Each waiting call keeps a frame on the call stack, so a walk over n nodes needs O(n) extra space.
 */
#ifndef DOUBLY_LINKED_LIST_HPP
#define DOUBLY_LINKED_LIST_HPP

#include <ostream>
#include <stdexcept>
#include <string>

class DoublyLinkedList {
public:
    struct Node {
        std::string data;
        Node *prev;
        Node *next;
    };

    DoublyLinkedList() = default;

    /* A loop in every version: a list too long for recursion must still be freed. */
    ~DoublyLinkedList() {
        while (head != nullptr) {
            Node *old = head;
            head = head->next;
            delete old;
        }
    }

    DoublyLinkedList(const DoublyLinkedList &) = delete;
    DoublyLinkedList &operator=(const DoublyLinkedList &) = delete;

    bool is_empty() const {
        return head == nullptr;
    }

    /** The first node, or nullptr: a viewer walks on from it with next, and back with prev. */
    const Node *first() const {
        return head;
    }

    /** The last node, or nullptr. */
    const Node *last() const {
        return tail;
    }

    /** Count: visits every node once. O(n). */
    int count() const {
        return count(head);
    }

    /** Insertion at the beginning. O(1) in every case. */
    void insert_at_beginning(const std::string &value) {
        insert_between(nullptr, head, value);
    }

    /** Insertion at the end: tail is already known, so there is no walk. O(1) in every case. */
    void insert_at_end(const std::string &value) {
        insert_between(tail, nullptr, value);
    }

    /** Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). */
    void insert_at_position(int pos, const std::string &value) {
        if (pos < 0) {
            throw std::out_of_range("no such position");
        }
        insert_at_position(nullptr, head, pos, value);
    }

    /** Deletion at the beginning. O(1) in every case. */
    std::string delete_at_beginning() {
        return unlink(head);
    }

    /** Deletion at the end: tail->prev is the new tail, with no walk. O(1) in every case. */
    std::string delete_at_end() {
        return unlink(tail);
    }

    /** Deletes the first element equal to key. Best O(1), average and worst O(n). Returns false if absent. */
    bool delete_by_key(const std::string &key) {
        Node *node = find(key);
        if (node == nullptr) {
            return false;
        }
        unlink(node);
        return true;
    }

    /** Search: the position of the first element equal to key, or -1. Best O(1), average and worst O(n). */
    int search(const std::string &key) const {
        return search(head, key, 0);
    }

    /** Reverse: each node's two pointers change places, and so do head and tail. O(n). */
    void reverse() {
        swap_pointers(head);
        Node *t = head;
        head = tail;
        tail = t;
    }

    /** Display from head to tail. O(n). */
    void display(std::ostream &out) const {
        out << "null";
        display_forward(head, out);
        out << " -> null";
    }

    /** Display from tail to head, along the prev pointers. O(n). */
    void display_backward(std::ostream &out) const {
        display_backward(tail, out);
    }

private:
    /** Links a new node between two neighbours; nullptr on a side means that end of the list. */
    void insert_between(Node *before, Node *after, const std::string &value) {
        Node *node = new Node{value, before, after};
        (before == nullptr ? head : before->next) = node;
        (after == nullptr ? tail : after->prev) = node;
    }

    /** Makes a node's neighbours point past it, then deletes it. O(1): both neighbours are known. */
    std::string unlink(Node *node) {
        if (node == nullptr) {
            throw std::underflow_error("underflow: the list is empty");
        }
        (node->prev == nullptr ? head : node->prev->next) = node->next;
        (node->next == nullptr ? tail : node->next->prev) = node->prev;
        std::string value = node->data;
        delete node;
        return value;
    }

    Node *find(const std::string &key) const {
        return find(head, key);
    }

    static int count(const Node *node) {
        return node == nullptr ? 0 : 1 + count(node->next);
    }

    void insert_at_position(Node *before, Node *after, int pos, const std::string &value) {
        if (pos == 0) {
            insert_between(before, after, value);
            return;
        }
        if (after == nullptr) {
            throw std::out_of_range("no such position");
        }
        insert_at_position(after, after->next, pos - 1, value);
    }

    static Node *find(Node *node, const std::string &key) {
        return node == nullptr || node->data == key ? node : find(node->next, key);
    }

    static int search(const Node *node, const std::string &key, int pos) {
        if (node == nullptr) {
            return -1;
        }
        return node->data == key ? pos : search(node->next, key, pos + 1);
    }

    static void swap_pointers(Node *node) {
        if (node == nullptr) {
            return;
        }
        Node *rest = node->next;
        node->next = node->prev;
        node->prev = rest;
        swap_pointers(rest);
    }

    void display_forward(const Node *node, std::ostream &out) const {
        if (node == nullptr) {
            return;
        }
        out << (node == head ? " <- " : " <-> ") << node->data;
        display_forward(node->next, out);
    }

    void display_backward(const Node *node, std::ostream &out) const {
        if (node == nullptr) {
            return;
        }
        out << (node == tail ? "" : ", ") << node->data;
        display_backward(node->prev, out);
    }

    Node *head = nullptr;
    Node *tail = nullptr;
};

#endif

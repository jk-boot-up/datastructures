/**
 * A singly linked list of strings: each node holds one element and a pointer to the next node.
 *
 * The list keeps one pointer, head, to the first node; the last node's next is nullptr. Inserting or
 * deleting at a known place changes one or two pointers and shifts nothing, but reaching a place means
 * walking there from head.
 */
#ifndef SINGLY_LINKED_LIST_HPP
#define SINGLY_LINKED_LIST_HPP

#include <ostream>
#include <stdexcept>
#include <string>

class SinglyLinkedList {
public:
    SinglyLinkedList() = default;

    /* The destructor is a loop in every version: a list too long for recursion must still be freed. */
    ~SinglyLinkedList() {
        while (head != nullptr) {
            Node *old = head;
            head = head->next;
            delete old;
        }
    }

    SinglyLinkedList(const SinglyLinkedList &) = delete;
    SinglyLinkedList &operator=(const SinglyLinkedList &) = delete;

    bool is_empty() const {
        return head == nullptr;
    }

    /** The first element. O(1). */
    const std::string &first() const {
        if (is_empty()) {
            throw std::underflow_error("underflow: the list is empty");
        }
        return head->data;
    }

    /** Count: visits every node once. O(n) time. */
    int count() const {
        int n = 0;
        for (const Node *node = head; node != nullptr; node = node->next) {
            n++;
        }
        return n;
    }

    /** Insertion at the beginning: the new node points at the old head. O(1) in every case. */
    void insert_at_beginning(const std::string &value) {
        head = new Node{value, head};
    }

    /** Insertion at the end: walk to the last node, then link one more. O(n). */
    void insert_at_end(const std::string &value) {
        Node **link = &head;                /* the pointer that will point at the new node */
        while (*link != nullptr) {
            link = &(*link)->next;
        }
        *link = new Node{value, nullptr};
    }

    /** Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). */
    void insert_at_position(int pos, const std::string &value) {
        Node **link = link_at(pos);
        *link = new Node{value, *link};
    }

    /** Deletion at the beginning: head moves on to the second node. O(1) in every case. */
    std::string delete_at_beginning() {
        return remove(head);
    }

    /** Deletion at the end: walk to the last node. O(n): nothing points backwards. */
    std::string delete_at_end() {
        Node **link = &head;
        while (*link != nullptr && (*link)->next != nullptr) {
            link = &(*link)->next;
        }
        return remove(*link);
    }

    /** Deletes the first element equal to key. Best O(1), average and worst O(n). Returns false if absent. */
    bool delete_by_key(const std::string &key) {
        for (Node **link = &head; *link != nullptr; link = &(*link)->next) {
            if ((*link)->data == key) {
                remove(*link);
                return true;
            }
        }
        return false;
    }

    /** Search: the position of the first element equal to key, or -1. Best O(1), average and worst O(n). */
    int search(const std::string &key) const {
        int pos = 0;
        for (const Node *node = head; node != nullptr; node = node->next) {
            if (node->data == key) {
                return pos;
            }
            pos++;
        }
        return -1;
    }

    /** Reverse: every next pointer is turned round to point at the node before. O(n). */
    void reverse() {
        Node *previous = nullptr;
        while (head != nullptr) {
            Node *rest = head->next;        /* remember the rest before the link to it is overwritten */
            head->next = previous;
            previous = head;
            head = rest;
        }
        head = previous;
    }

    /** Display: every element in order. O(n). */
    void display(std::ostream &out) const {
        for (const Node *node = head; node != nullptr; node = node->next) {
            out << node->data << " -> ";
        }
        out << "null";
    }

private:
    struct Node {
        std::string data;
        Node *next;
    };

    /** Unlinks and deletes the node that link points at, and returns its element. */
    static std::string remove(Node *&link) {
        if (link == nullptr) {
            throw std::underflow_error("underflow: the list is empty");
        }
        Node *old = link;
        std::string value = old->data;
        link = old->next;
        delete old;
        return value;
    }

    /** The pointer that points at position pos: head itself, or some node's next. */
    Node **link_at(int pos) {
        if (pos < 0) {
            throw std::out_of_range("no such position");
        }
        Node **link = &head;
        for (int i = 0; i < pos; i++) {
            if (*link == nullptr) {
                throw std::out_of_range("no such position");
            }
            link = &(*link)->next;
        }
        return link;
    }

    Node *head = nullptr;
};

#endif

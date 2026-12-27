/**
 * A singly linked list of strings: each node holds one element and a pointer to the next node.
 *
 * The list keeps one pointer, head, to the first node; the last node's next is nullptr. Inserting or
 * deleting at a known place changes one or two pointers and shifts nothing, but reaching a place means
 * walking there from head.
 *
 * Every walk here is written recursively: deal with one node, then call the same function for the rest
 * of the list, until the rest is nullptr. Each waiting call keeps a frame on the call stack, so a walk
 * over n nodes needs O(n) extra space, and a very long list overflows the stack.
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

    /** Count: visits every node once. O(n) time, O(n) call-stack space. */
    int count() const {
        return count_from(head);
    }

    /** Insertion at the beginning: the new node points at the old head. O(1) in every case. */
    void insert_at_beginning(const std::string &value) {
        head = new Node{value, head};
    }

    /** Insertion at the end: walk to the last node, then link one more. O(n). */
    void insert_at_end(const std::string &value) {
        insert_at_end(head, value);
    }

    /** Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). */
    void insert_at_position(int pos, const std::string &value) {
        insert_at_position(head, pos, value);
    }

    /** Deletion at the beginning: head moves on to the second node. O(1) in every case. */
    std::string delete_at_beginning() {
        return remove(head);
    }

    /** Deletion at the end: walk to the last node. O(n): nothing points backwards. */
    std::string delete_at_end() {
        return delete_at_end(head);
    }

    /** Deletes the first element equal to key. Best O(1), average and worst O(n). Returns false if absent. */
    bool delete_by_key(const std::string &key) {
        return delete_by_key(head, key);
    }

    /** Search: the position of the first element equal to key, or -1. Best O(1), average and worst O(n). */
    int search(const std::string &key) const {
        return search(head, key, 0);
    }

    /** Reverse: every next pointer is turned round to point at the node before. O(n). */
    void reverse() {
        head = reverse(head, nullptr);
    }

    /** Display: every element in order. O(n). */
    void display(std::ostream &out) const {
        display(head, out);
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

    static int count_from(const Node *node) {
        if (node == nullptr) {              /* base case: no nodes left */
            return 0;
        }
        return 1 + count_from(node->next);  /* this node, and the rest of the list */
    }

    /* Node *&link is a reference to the pointer itself, so assigning to it changes the list. */
    static void insert_at_end(Node *&link, const std::string &value) {
        if (link == nullptr) {
            link = new Node{value, nullptr};
            return;
        }
        insert_at_end(link->next, value);
    }

    static void insert_at_position(Node *&link, int pos, const std::string &value) {
        if (pos == 0) {
            link = new Node{value, link};
            return;
        }
        if (pos < 0 || link == nullptr) {
            throw std::out_of_range("no such position");
        }
        insert_at_position(link->next, pos - 1, value);
    }

    static std::string delete_at_end(Node *&link) {
        if (link == nullptr || link->next == nullptr) {
            return remove(link);
        }
        return delete_at_end(link->next);
    }

    static bool delete_by_key(Node *&link, const std::string &key) {
        if (link == nullptr) {
            return false;
        }
        if (link->data == key) {
            remove(link);
            return true;
        }
        return delete_by_key(link->next, key);
    }

    static int search(const Node *node, const std::string &key, int pos) {
        if (node == nullptr) {
            return -1;
        }
        return node->data == key ? pos : search(node->next, key, pos + 1);
    }

    static Node *reverse(Node *node, Node *previous) {
        if (node == nullptr) {
            return previous;                /* the old last node is the new head */
        }
        Node *rest = node->next;
        node->next = previous;
        return reverse(rest, node);
    }

    static void display(const Node *node, std::ostream &out) {
        if (node == nullptr) {
            out << "null";
            return;
        }
        out << node->data << " -> ";
        display(node->next, out);
    }

    Node *head = nullptr;
};

#endif

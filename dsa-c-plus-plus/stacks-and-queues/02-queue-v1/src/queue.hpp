/**
 * A queue of strings on a linked list: elements join at the rear and leave from the front.
 *
 * front is the node that leaves next and rear is the node that joined last. Enqueue links a new node
 * after rear; dequeue moves front on to the next node. Neither walks along the line, so both take one
 * step whatever the length. The first element in is the first out (FIFO).
 */
#ifndef QUEUE_HPP
#define QUEUE_HPP

#include <ostream>
#include <stdexcept>
#include <string>

class Queue {
public:
    Queue() = default;

    ~Queue() {
        while (!is_empty()) {
            dequeue();
        }
    }

    /* The queue owns its nodes, so it is not copied: two owners would both delete them. */
    Queue(const Queue &) = delete;
    Queue &operator=(const Queue &) = delete;

    int size() const {
        return count;
    }

    bool is_empty() const {
        return front_node == nullptr;
    }

    /** Enqueue: a new node joins after rear and becomes rear. O(1) in every case. */
    void enqueue(const std::string &value) {
        Node *node = new Node{value, nullptr};
        if (rear_node == nullptr) {
            front_node = node;          /* the first in an empty queue is both front and rear */
        } else {
            rear_node->next = node;
        }
        rear_node = node;
        count++;
    }

    /** Dequeue: takes the front element, and the node behind it becomes front. O(1) in every case. */
    std::string dequeue() {
        check_not_empty();
        Node *old = front_node;
        std::string value = old->data;
        front_node = old->next;
        if (front_node == nullptr) {
            rear_node = nullptr;        /* rear must not point at a deleted node */
        }
        delete old;
        count--;
        return value;
    }

    /** The element that leaves next, left where it is. O(1). */
    const std::string &front() const {
        check_not_empty();
        return front_node->data;
    }

    /** The element that joined last, left where it is. O(1). */
    const std::string &rear() const {
        check_not_empty();
        return rear_node->data;
    }

    /** Search: how many are ahead of the first match, or -1. Best O(1), average and worst O(n). */
    int search(const std::string &key) const {
        int ahead = 0;
        for (const Node *node = front_node; node != nullptr; node = node->next) {
            if (node->data == key) {
                return ahead;
            }
            ahead++;
        }
        return -1;
    }

    /** Display: every element from the front to the rear. O(n). */
    void display(std::ostream &out) const {
        out << "front";
        for (const Node *node = front_node; node != nullptr; node = node->next) {
            out << " -> " << node->data;
        }
        out << (is_empty() ? " and rear: empty" : " <- rear");
    }

private:
    struct Node {
        std::string data;
        Node *next;                     /* the node behind this one, or nullptr for the last in line */
    };

    void check_not_empty() const {
        if (is_empty()) {
            throw std::underflow_error("underflow: the queue is empty");
        }
    }

    Node *front_node = nullptr;
    Node *rear_node = nullptr;
    int count = 0;
};

#endif

package com.jk.explore.queue;

/**
 * A queue of strings on a linked list: elements join at the rear and leave from the front.
 *
 * <p>The queue keeps two pointers. {@code front} is the node that leaves next, and {@code rear} is
 * the node that joined last. Enqueue links a new node after rear; dequeue moves front on to the next
 * node. Neither walks along the line, so both take one step whatever the length. The first element
 * in is the first out (FIFO), and the queue is never full while there is memory.
 */
public class Queue {

    private Node front;
    private Node rear;
    private int size;
    private final StepCounter steps = new StepCounter();

    public int size() {
        return size;
    }

    public boolean isEmpty() {
        return front == null;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Enqueue: a new node joins after rear and becomes rear. O(1) in every case. */
    public void enqueue(String value) {
        Node node = new Node(value);
        if (rear == null) {
            front = node;           // the first in an empty queue is both front and rear
        } else {
            rear.next = node;
        }
        rear = node;
        size++;
        steps.step();
    }

    /**
     * Dequeue: takes the front element, and the node behind it becomes front. O(1) in every case.
     *
     * @throws IllegalStateException "underflow" when the queue is empty
     */
    public String dequeue() {
        checkNotEmpty();
        String value = front.data;
        front = front.next;
        if (front == null) {
            rear = null;            // the queue is empty: rear must not keep the old node
        }
        size--;
        steps.step();
        return value;
    }

    /** The element that leaves next, left where it is. O(1). */
    public String front() {
        checkNotEmpty();
        steps.step();
        return front.data;
    }

    /** The element that joined last, left where it is. O(1). */
    public String rear() {
        checkNotEmpty();
        steps.step();
        return rear.data;
    }

    /** Search: how many are ahead of the first element equal to {@code key}, or -1. Best O(1), average and worst O(n). */
    public int search(String key) {
        int ahead = 0;
        for (Node node = front; node != null; node = node.next) {
            steps.step();
            if (node.data.equals(key)) {
                return ahead;
            }
            ahead++;
        }
        return -1;
    }

    /** Display: every element from the front to the rear. O(n). */
    public String display() {
        StringBuilder s = new StringBuilder("front");
        for (Node node = front; node != null; node = node.next) {
            steps.step();
            s.append(" -> ").append(node.data);
        }
        return s.append(isEmpty() ? " and rear: empty" : " <- rear").toString();
    }

    private void checkNotEmpty() {
        if (isEmpty()) {
            throw new IllegalStateException("underflow: the queue is empty");
        }
    }
}

package com.jk.explore.queue;

/** Follows an office printer through a morning: documents arrive, wait their turn, and print. */
public final class QueueDemo {

    static final String[] JOBS = {"report", "poster", "invoice"};

    private QueueDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A line where everyone keeps moving up");
        ArrayLine line = new ArrayLine(1000);
        for (int i = 0; i < 1000; i++) {
            line.join("document " + i);
        }
        line.leave();
        out.add("  1,000 documents in an array, and the first one prints: " + Costs.number(line.shifts()) + " shifts");
        while (line.shifts() < 499_500) {
            line.leave();
        }
        out.add("  by the time all have printed: " + Costs.number(line.shifts()) + " shifts");

        out.heading("Documents joining at the rear");
        Queue printer = new Queue();
        for (int i = 0; i < JOBS.length; i++) {
            printer.enqueue(JOBS[i]);
        }
        out.add("  enqueue, three times: " + printer.steps().steps() + " steps");
        out.add("  " + printer.display());
        out.add("  front() = " + printer.front() + ", rear() = " + printer.rear());

        out.heading("Printing from the front");
        printer.steps().reset();
        out.add("  dequeue() = " + printer.dequeue() + ": " + printer.steps().steps() + " step, and nobody shifts");
        printer.enqueue("ticket");
        out.add("  a ticket arrives and waits its turn: " + printer.display());

        out.heading("How long until mine?");
        printer.steps().reset();
        int ahead = printer.search("ticket");
        out.add("  search(ticket): " + ahead + " ahead of it, " + printer.steps().steps() + " nodes visited");

        out.heading("The last document prints");
        while (!printer.isEmpty()) {
            out.add("  dequeue() = " + printer.dequeue());
        }
        out.add("  " + printer.display() + ", and both pointers are null");
        try {
            printer.dequeue();
            throw new AssertionError("an empty queue gave an element");
        } catch (IllegalStateException e) {
            out.add("  dequeue() again: " + e.getMessage());
        }

        out.heading("Good days and bad days");
        int n = 1000;
        long[] enqueue = new long[n];
        long[] dequeue = new long[n];
        long[] search = new long[n];
        Queue big = new Queue();
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.enqueue("document " + i);
            enqueue[i] = big.steps().steps();
        }
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.search("document " + i);
            search[i] = big.steps().steps();
        }
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.dequeue();
            dequeue[i] = big.steps().steps();
        }
        out.add("  with up to 1,000 documents waiting");
        out.add("  enqueue: " + Costs.bestAverageWorst(enqueue) + " step");
        out.add("  dequeue: " + Costs.bestAverageWorst(dequeue) + " step");
        out.add("  search: " + Costs.bestAverageWorst(search) + " steps");
        out.add("  space: one node for each document waiting, O(n), and nothing kept in reserve");
        out.add("  already in Java: the java.util.Queue interface; ArrayDeque is the usual class behind it");
        return out.text();
    }
}

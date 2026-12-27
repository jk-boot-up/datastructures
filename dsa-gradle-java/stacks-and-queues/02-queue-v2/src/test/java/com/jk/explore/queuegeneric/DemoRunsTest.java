package com.jk.explore.queuegeneric;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericQueueDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aLineWhereEveryoneKeepsMovingUp() {
        prints("  1,000 documents in an array, and the first one prints: 999 shifts");
        prints("  by the time all have printed: 499,500 shifts");
    }

    @Test
    void documentsJoiningAtTheRear() {
        prints("  enqueue, three times: 3 steps");
        prints("  front -> report (12p) -> poster (1p) -> invoice (2p) <- rear");
        prints("  front() = report (12p), rear() = invoice (2p)");
    }

    @Test
    void printingFromTheFront() {
        prints("  dequeue() = report (12p): 1 step, and nobody shifts");
        prints("  a ticket arrives and waits its turn: front -> poster (1p) -> invoice (2p) -> ticket (1p) <- rear");
    }

    @Test
    void howLongUntilMine() {
        prints("  search(ticket): 2 ahead of it, 3 nodes visited");
    }

    @Test
    void theLastDocumentPrints() {
        prints("  dequeue() = poster (1p)");
        prints("  dequeue() = invoice (2p)");
        prints("  dequeue() = ticket (1p)");
        prints("  front and rear: empty, and both pointers are null");
        prints("  dequeue() again: underflow: the queue is empty");
    }

    @Test
    void oneQueueAnyType() {
        prints("  GenericQueue<Integer> for the ticket machine: front -> 41 -> 42 -> 43 <- rear");
        prints("  the same enqueue and dequeue; only the type written in the angle brackets changes");
        prints("  a PrintJob put on the ticket queue does not compile");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  with up to 1,000 documents waiting");
        prints("  enqueue: best 1, average 1.0, worst 1 step");
        prints("  dequeue: best 1, average 1.0, worst 1 step");
        prints("  search: best 1, average 500.5, worst 1,000 steps");
        prints("  space: one node for each document waiting, O(n), and nothing kept in reserve");
        prints("  already in Java: the java.util.Queue interface; ArrayDeque is the usual class behind it");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A line where everyone keeps moving up",
            "Documents joining at the rear",
            "Printing from the front",
            "How long until mine?",
            "The last document prints",
            "One queue, any type",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}

package com.jk.explore.deque;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = DequeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void someoneUrgentArrives() {
        prints("  waiting: Ann, Ben, Cara; then Dev arrives and cannot wait");
        prints("  a queue only lets people join at the rear: Dev would be seen last");
        prints("  in a plain array, Dev at index 0 shifts everyone: 3 shifts here, 1,000 in a room of 1,000");
    }

    @Test
    void aLineWithTwoOpenEnds() {
        prints("  three join at the rear: | Ann | Ben | Cara | - |, front at index 0");
        prints("  Dev joins at the front: | Ann | Ben | Cara | Dev |, front at index 3");
        prints("  1 write and no shifts: the place before index 0 is the last place");
        prints("  in order: [Dev, Ann, Ben, Cara]");
    }

    @Test
    void theRoomIsFull() {
        prints("  Eve needs a fifth place: 4 copies into an array of 8");
        prints("  | Dev | Ann | Ben | Cara | Eve | - | - | - |");
    }

    @Test
    void seenAndGoneHome() {
        prints("  deleteFront() = Dev: the doctor calls the next patient");
        prints("  deleteRear() = Eve: the last to arrive decides to go home");
        prints("  front() = Ann, rear() = Cara, 3 still waiting");
        prints("  deleteRear() when nobody is left: underflow: the deque is empty");
    }

    @Test
    void aStackAndAQueueInOne() {
        prints("  insertRear with deleteRear is a stack: 1, 2, 3 go in and 3 comes out");
        prints("  insertRear with deleteFront is a queue: now 1 comes out");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,024 inserts at both ends, starting from room for 1");
        prints("  insert: best 1, average 2.0, worst 513 writes and copies");
        prints("  the worst one doubled the array; doubling is so rare that the average stays about 2");
        prints("  delete, front and rear: 1 step in the best, average and worst case");
        prints("  space: O(n), with at most about half of the places empty while it only grows");
        prints("  already in Java: java.util.ArrayDeque, a circular array that grows");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Someone urgent arrives",
            "A line with two open ends",
            "The room is full",
            "Seen, and gone home",
            "A stack and a queue in one",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}

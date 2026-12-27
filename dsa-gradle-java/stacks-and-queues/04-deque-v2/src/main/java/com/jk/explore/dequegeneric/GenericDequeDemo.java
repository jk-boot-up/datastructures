package com.jk.explore.dequegeneric;

/** Follows a hospital waiting room through an evening: most people join at the back, urgent cases at the front. */
public final class GenericDequeDemo {

    private GenericDequeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    static Patient patient(String name, int age) {
        return new Patient(name, age);
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Someone urgent arrives");
        out.add("  waiting: Ann, Ben, Cara; then Dev arrives and cannot wait");
        out.add("  a queue only lets people join at the rear: Dev would be seen last");
        out.add("  in a plain array, Dev at index 0 shifts everyone: 3 shifts here, 1,000 in a room of 1,000");

        out.heading("A line with two open ends");
        GenericDeque<Patient> room = new GenericDeque<>(4);
        room.insertRear(patient("Ann", 34));
        room.insertRear(patient("Ben", 61));
        room.insertRear(patient("Cara", 8));
        out.add("  three join at the rear: " + room.places() + ", front at index " + room.frontIndex());
        room.steps().reset();
        room.insertFront(patient("Dev", 70));
        out.add("  Dev joins at the front: " + room.places() + ", front at index " + room.frontIndex());
        out.add("  " + room.steps().writes() + " write and no shifts: the place before index 0 is the last place");
        out.add("  in order: " + room.display());

        out.heading("The room is full");
        room.steps().reset();
        room.insertRear(patient("Eve", 45));
        out.add("  Eve needs a fifth place: " + room.steps().copies() + " copies into an array of " + room.capacity());
        out.add("  " + room.places());

        out.heading("Seen, and gone home");
        out.add("  deleteFront() = " + room.deleteFront() + ": the doctor calls the next patient");
        out.add("  deleteRear() = " + room.deleteRear() + ": the last to arrive decides to go home");
        out.add("  front() = " + room.front() + ", rear() = " + room.rear() + ", " + room.size() + " still waiting");
        while (!room.isEmpty()) {
            room.deleteFront();
        }
        try {
            room.deleteRear();
            throw new AssertionError("an empty deque gave an element");
        } catch (IllegalStateException e) {
            out.add("  deleteRear() when nobody is left: " + e.getMessage());
        }

        out.heading("A stack and a queue in one");
        GenericDeque<Integer> both = new GenericDeque<>(4);
        for (int i = 1; i <= 3; i++) {
            both.insertRear(i);
        }
        out.add("  insertRear with deleteRear is a stack: 1, 2, 3 go in and " + both.deleteRear() + " comes out");
        out.add("  insertRear with deleteFront is a queue: now " + both.deleteFront() + " comes out");
        out.add("  that one was a GenericDeque<Integer>; the room was a GenericDeque<Patient>: one class for both");

        out.heading("Good days and bad days");
        int n = 1024;
        long[] insert = new long[n];
        GenericDeque<Integer> big = new GenericDeque<>(1);
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            if (i % 2 == 0) {
                big.insertFront(i);
            } else {
                big.insertRear(i);
            }
            insert[i] = big.steps().writes() + big.steps().copies();
        }
        out.add("  1,024 inserts at both ends, starting from room for 1");
        out.add("  insert: " + Costs.bestAverageWorst(insert) + " writes and copies");
        out.add("  the worst one doubled the array; doubling is so rare that the average stays about 2");
        out.add("  delete, front and rear: 1 step in the best, average and worst case");
        out.add("  space: O(n), with at most about half of the places empty while it only grows");
        out.add("  already in Java: java.util.ArrayDeque, a circular array that grows");
        return out.text();
    }
}

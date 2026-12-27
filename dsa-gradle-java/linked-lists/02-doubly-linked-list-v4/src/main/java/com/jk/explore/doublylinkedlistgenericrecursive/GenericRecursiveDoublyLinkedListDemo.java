package com.jk.explore.doublylinkedlistgenericrecursive;

/** Follows someone looking through holiday photos: next, previous, and deleting the bad ones. */
public final class GenericRecursiveDoublyLinkedListDemo {

    private GenericRecursiveDoublyLinkedListDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    static Photo photo(String name, int kilobytes) {
        return new Photo(name, kilobytes);
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A viewer that can only go forwards");
        out.add("  beach, harbour, blurry, sunset: next is one step");
        out.add("  with next pointers only, previous means walking again from the first photo");

        out.heading("A pointer each way");
        GenericRecursiveDoublyLinkedList<Photo> album = new GenericRecursiveDoublyLinkedList<>();
        album.insertAtEnd(photo("beach", 400));
        album.insertAtEnd(photo("harbour", 520));
        album.insertAtEnd(photo("blurry", 310));
        album.insertAtEnd(photo("sunset", 640));
        out.add("  " + album.displayForward());
        Node<Photo> shown = album.head();
        out.add("  showing " + shown.data() + "; next is " + shown.next().data() + "; previous is "
                + shown.next().prev().data() + " again: 1 step each");
        out.add("  from the last photo back: " + album.displayBackward());

        out.heading("The bad photo goes");
        album.steps().reset();
        album.deleteByKey(photo("blurry", 310));
        out.add("  deleteByKey(blurry): " + album.steps().compares() + " comparisons, then " + album.steps().pointerChanges()
                + " pointers changed: harbour and sunset now point at each other");
        album.steps().reset();
        out.add("  deleteAtEnd() = " + album.deleteAtEnd() + ": " + album.steps().steps() + " steps, because tail knows the node before it");
        out.add("  " + album);

        out.heading("Photos added anywhere");
        album.insertAtBeginning(photo("airport", 210));
        album.steps().reset();
        album.insertAtPosition(2, photo("lunch", 150));
        out.add("  insertAtPosition(2, lunch): " + album.steps().pointerChanges() + " pointers set, two of them in the neighbours");
        out.add("  " + album);
        out.add("  search(lunch) = " + album.search(photo("lunch", 150)) + ", search(blurry) = " + album.search(photo("blurry", 310)));
        album.reverse();
        out.add("  newest first, with every pair of pointers swapped: " + album);

        out.heading("The last photo");
        while (album.head() != album.tail()) {
            album.deleteAtBeginning();
        }
        out.add("  one photo is both head and tail: " + album);
        album.deleteAtEnd();
        try {
            album.deleteAtEnd();
            throw new AssertionError("an empty album gave a photo");
        } catch (IllegalStateException e) {
            out.add("  deleteAtEnd() on an empty album: " + e.getMessage());
        }

        out.heading("One list, any type");
        GenericRecursiveDoublyLinkedList<Integer> sizes = new GenericRecursiveDoublyLinkedList<>();
        sizes.insertAtEnd(400);
        sizes.insertAtEnd(520);
        out.add("  GenericRecursiveDoublyLinkedList<Integer> for the sizes: " + sizes);
        out.add("  adding a String to it does not compile; search and deleteByKey call equals");

        out.heading("How deep the calls go");
        GenericRecursiveDoublyLinkedList<Integer> deep = new GenericRecursiveDoublyLinkedList<>();
        for (int i = 0; i < 1_000_000; i++) {
            deep.insertAtEnd(i);
        }
        try {
            deep.count();
            throw new AssertionError("a million calls fitted on the stack");
        } catch (StackOverflowError e) {
            out.add("  counting a list of 1,000,000: StackOverflowError, one waiting call for each node");
        }
        out.add("  inserting and deleting at the ends makes no recursive calls, so those still work");

        out.heading("Good days and bad days");
        int n = 1000;
        GenericRecursiveDoublyLinkedList<Integer> big = new GenericRecursiveDoublyLinkedList<>();
        for (int i = 0; i < n; i++) {
            big.insertAtEnd(i);
        }
        long[] search = new long[n];
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.search(i);
            search[i] = big.steps().compares();
        }
        out.add("  insert or delete at either end: 1 step in the best, average and worst case");
        out.add("  search, and delete by key, among 1,000: " + Costs.bestAverageWorst(search) + " comparisons");
        out.add("  space: two pointers for each element instead of one, O(n); and O(n) of call stack for each walk");
        out.add("  already in Java: java.util.LinkedList");
        return out.text();
    }
}

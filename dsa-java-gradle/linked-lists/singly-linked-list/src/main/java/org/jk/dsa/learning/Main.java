package org.jk.dsa.learning;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.NoSuchElementException;

import lombok.AllArgsConstructor;
import lombok.Getter;
import lombok.Setter;

/**
 * Console demo of every operation {@link SinglyLinkedList} offers.
 *
 * <p>Run it with:</p>
 * <pre>
 *   ./gradlew demo         (macOS / Linux)
 *   gradlew.bat demo       (Windows)
 * </pre>
 *
 * <p>Every section prints what it is about to do, so you can read the output
 * side by side with the source file. To watch it happen one step at a time, put
 * a breakpoint on the first statement of {@link #main(String[])} and debug it --
 * see README.md, section "Debugging".</p>
 */
public final class Main {

    /** Utility class: never instantiated. */
    private Main() {
    }

    /**
     * Entry point. Runs the demos in order.
     *
     * @param args ignored
     */
    public static void main(String[] args) {
        demoBuilding();
        demoReading();
        demoRemoving();
        demoTraversal();
        demoAlgorithms();
        demoGenerics();
        demoAgainstArrayList();
        demoEdgeCases();
    }

    /** Every way of getting elements into the list. */
    private static void demoBuilding() {
        banner("Building a list");

        SinglyLinkedList<String> list = new SinglyLinkedList<>();
        System.out.println("new SinglyLinkedList<>()  : " + list + "   size=" + list.size());

        list.addLast("C");                                  // O(1)
        list.addLast("D");                                  // O(1)
        System.out.println("addLast(\"C\"), addLast(\"D\") : " + list);

        list.addFirst("A");                                 // O(1)
        System.out.println("addFirst(\"A\")             : " + list
                + "   <- no shifting, unlike an array");

        list.insertAt(1, "B");                              // O(index)
        System.out.println("insertAt(1, \"B\")          : " + list);

        list.addAll(List.of("E", "F"));                     // O(k)
        System.out.println("addAll([E, F])            : " + list);

        System.out.println("of(1, 2, 3)               : " + SinglyLinkedList.of(1, 2, 3));
        System.out.println("copyOf(a java List)       : "
                + SinglyLinkedList.copyOf(List.of("x", "y", "z")));
    }

    /** Every way of looking at the list without changing it. */
    private static void demoReading() {
        banner("Reading from a list");

        SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C", "B", "D");
        System.out.println("list          : " + list);
        System.out.println("size()        : " + list.size() + "        O(1), the count is cached");
        System.out.println("isEmpty()     : " + list.isEmpty());
        System.out.println("first()       : " + list.first() + "        O(1), head is right there");
        System.out.println("last()        : " + list.last() + "        O(1), only because tail is cached");
        System.out.println("get(2)        : " + list.get(2) + "        O(index): two arrows were followed");
        System.out.println("indexOf(\"B\")  : " + list.indexOf("B") + "        the FIRST match");
        System.out.println("lastIndexOf(\"B\") : " + list.lastIndexOf("B") + "     the LAST match");
        System.out.println("contains(\"Z\") : " + list.contains("Z"));

        String replaced = list.set(0, "Z");                 // O(index)
        System.out.println("set(0, \"Z\")   : returned " + replaced + " -> " + list);
    }

    /** Every way of taking elements out. */
    private static void demoRemoving() {
        banner("Removing from a list");

        SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C", "D", "E", "F");
        System.out.println("start                 : " + list);

        System.out.println("removeFirst()         : returned " + list.removeFirst()
                + "  -> " + list + "   O(1)");
        System.out.println("removeLast()          : returned " + list.removeLast()
                + "  -> " + list + "   O(n): no back-pointer, so we re-walk");
        System.out.println("removeAt(1)           : returned " + list.removeAt(1)
                + "  -> " + list + "   O(index)");
        System.out.println("remove(\"D\")           : returned " + list.remove("D")
                + "  -> " + list + "   O(n): find, then relink");
        System.out.println("remove(\"nope\")        : returned " + list.remove("nope")
                + "  -> " + list);

        SinglyLinkedList<Integer> numbers = SinglyLinkedList.of(1, 2, 3, 4, 5, 6, 7, 8);
        int dropped = numbers.removeIf(n -> n % 2 == 0);    // O(n), one pass
        System.out.println("removeIf(even)        : dropped " + dropped + " -> " + numbers);

        list.clear();                                       // O(1)
        System.out.println("clear()               : " + list + "   isEmpty=" + list.isEmpty());
    }

    /** Walking the list, and converting it to other shapes. */
    private static void demoTraversal() {
        banner("Traversing and converting");

        SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");

        System.out.print("enhanced for-loop     : ");
        for (String value : list) {                         // O(n) in total
            System.out.print(value + " ");
        }
        System.out.println("  <- the right way to visit every element");

        System.out.print("get(i) in a loop      : ");
        for (int i = 0; i < list.size(); i++) {             // O(n^2) in total
            System.out.print(list.get(i) + " ");
        }
        System.out.println("  <- same output, but quietly O(n^2)");

        System.out.println("toList()              : " + list.toList());
        System.out.println("toArray()             : " + Arrays.toString(list.toArray()));
        System.out.println("toString()            : " + list);
        System.out.println("equals(of(A, B, C))   : " + list.equals(SinglyLinkedList.of("A", "B", "C")));
        System.out.println("equals(of(C, B, A))   : " + list.equals(SinglyLinkedList.of("C", "B", "A"))
                + "   <- order is part of equality");
    }

    /** The classic interview algorithms, all O(1) in extra memory. */
    private static void demoAlgorithms() {
        banner("The classic algorithms");

        SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C", "D", "E");
        System.out.println("list                  : " + list);
        System.out.println("findMiddle()          : " + list.findMiddle()
                + "   slow/fast pointers, one pass, no length needed");
        System.out.println("nthFromEnd(2)         : " + list.nthFromEnd(2)
                + "   two pointers held two apart");
        System.out.println("hasCycle()            : " + list.hasCycle());

        SinglyLinkedList<String> copy = SinglyLinkedList.copyOf(list);
        copy.reverse();                                     // O(n) time, O(1) space
        System.out.println("reverse() in place    : " + copy
                + "   n arrows rewritten, nothing copied");

        System.out.println("reversed() (a copy)   : " + list.reversed()
                + "   original untouched: " + list);

        SinglyLinkedList<String> even = SinglyLinkedList.of("A", "B", "C", "D");
        System.out.println("findMiddle() on 4     : " + even.findMiddle()
                + "   the SECOND of the two middles, by convention");

        // The only way to build a cycle is the package-private test hook; the
        // public API cannot produce one. Nothing may iterate this list again.
        SinglyLinkedList<String> looped = SinglyLinkedList.of("A", "B", "C", "D");
        looped.corruptIntoCycle(1);                         // tail now points at B
        System.out.println("hasCycle() on a loop  : " + looped.hasCycle()
                + "   (Floyd's tortoise and hare, O(1) memory)");
    }

    /** Any type at all works, including your own. */
    private static void demoGenerics() {
        banner("A list of your own type");

        SinglyLinkedList<Book> shelf = new SinglyLinkedList<>();
        shelf.addLast(new Book("Dune", 412));
        shelf.addLast(new Book("Solaris", 204));
        shelf.addLast(new Book("Ubik", 224));

        System.out.println("shelf            : " + shelf);
        Book middle = shelf.findMiddle();

        // getTitle() was written by Lombok, not by us.
        System.out.println("middle book      : " + middle.getTitle() + " (Lombok getter)");
        middle.setPages(middle.getPages() + 12);
        System.out.println("after +12 pages  : " + shelf + " (Lombok setter)");

        System.out.println();
        System.out.println("The compiler will not let a String onto this shelf, and the value");
        System.out.println("that comes back out already IS a Book -- no cast, no ClassCastException.");
    }

    /** Where each structure wins, measured rather than asserted. */
    private static void demoAgainstArrayList() {
        banner("Linked list against ArrayList");

        final int n = 60_000;

        long startLinked = System.nanoTime();
        SinglyLinkedList<Integer> linked = new SinglyLinkedList<>();
        for (int i = 0; i < n; i++) {
            linked.addFirst(i);                             // O(1) each
        }
        long linkedPrepend = (System.nanoTime() - startLinked) / 1_000_000;

        long startArray = System.nanoTime();
        List<Integer> array = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            array.add(0, i);                                // O(n) each: shifts everything
        }
        long arrayPrepend = (System.nanoTime() - startArray) / 1_000_000;

        System.out.printf("insert %,d items at the FRONT%n", n);
        System.out.printf("  SinglyLinkedList.addFirst : %5d ms   (O(1) per insert)%n", linkedPrepend);
        System.out.printf("  ArrayList.add(0, x)       : %5d ms   (O(n) per insert: shift everything)%n",
                arrayPrepend);

        final int reads = 20_000;

        long startArrayGet = System.nanoTime();
        long sinkArray = 0;
        for (int i = 0; i < reads; i++) {
            sinkArray += array.get(i);                      // O(1) each
        }
        long arrayGet = (System.nanoTime() - startArrayGet) / 1_000_000;

        long startLinkedGet = System.nanoTime();
        long sinkLinked = 0;
        for (int i = 0; i < reads; i++) {
            sinkLinked += linked.get(i);                    // O(i) each
        }
        long linkedGet = (System.nanoTime() - startLinkedGet) / 1_000_000;

        System.out.printf("%nread the first %,d items BY INDEX%n", reads);
        System.out.printf("  ArrayList.get(i)          : %5d ms   (O(1) per read)%n", arrayGet);
        System.out.printf("  SinglyLinkedList.get(i)   : %5d ms   (O(i) per read: walks from the head)%n",
                linkedGet);
        System.out.println("  (checksums " + sinkArray + " and " + sinkLinked + " -- printed only so");
        System.out.println("   the just-in-time compiler cannot delete the loops)");

        System.out.println();
        System.out.println("Neither structure is 'faster'. They fail in opposite directions, and the");
        System.out.println("choice is entirely about which of the two loops above your program runs.");
    }

    /** The empty list, the one-element list, and the exceptions. */
    private static void demoEdgeCases() {
        banner("Edge cases and exceptions");

        SinglyLinkedList<String> empty = new SinglyLinkedList<>();
        System.out.println("empty list        : " + empty + "  size=" + empty.size()
                + "  isEmpty=" + empty.isEmpty());
        try {
            empty.first();
        } catch (NoSuchElementException ex) {
            System.out.println("empty.first()     : throws " + ex.getClass().getSimpleName()
                    + " -- \"" + ex.getMessage() + "\"");
        }

        SinglyLinkedList<String> one = SinglyLinkedList.of("A");
        one.reverse();
        System.out.println("one-element list  : reverse() -> " + one
                + "   findMiddle() -> " + one.findMiddle());

        SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B");
        try {
            list.get(5);
        } catch (IndexOutOfBoundsException ex) {
            System.out.println("get(5) on size 2  : throws " + ex.getClass().getSimpleName()
                    + " -- \"" + ex.getMessage() + "\"");
        }

        SinglyLinkedList<String> nullable = SinglyLinkedList.of("A", null, "C");
        System.out.println("nulls are allowed : " + nullable
                + "   indexOf(null) -> " + nullable.indexOf(null));
    }

    // -----------------------------------------------------------------------
    // Small printing helpers
    // -----------------------------------------------------------------------

    /** Prints a section title so the console output stays readable. */
    private static void banner(String title) {
        System.out.println();
        System.out.println("=".repeat(72));
        System.out.println(title);
        System.out.println("=".repeat(72));
    }

    /**
     * A tiny domain type used to prove the list really is generic.
     *
     * <p>Written with <b>Lombok</b>: the three annotations below replace the
     * constructor, two getters and two setters. Run
     * {@code ./gradlew showGenerated} to print what Lombok actually wrote. If
     * your IDE underlines {@code getTitle()} in red while Gradle builds
     * happily, you are missing the Lombok IDE plugin -- see the troubleshooting
     * table in README.md.</p>
     */
    @Getter
    @Setter
    @AllArgsConstructor
    static class Book {

        private String title;
        private int pages;

        /** Hand-written on purpose: Lombok's version would print every field. */
        @Override
        public String toString() {
            return title + "(" + pages + "p)";
        }
    }
}

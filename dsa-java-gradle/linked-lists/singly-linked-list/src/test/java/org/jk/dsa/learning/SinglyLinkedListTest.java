package org.jk.dsa.learning;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotEquals;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.Iterator;
import java.util.List;
import java.util.NoSuchElementException;

import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Nested;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;

/**
 * The full test suite for {@link SinglyLinkedList}.
 *
 * <p>Read as documentation, not just as verification: every operation has a
 * block below showing what it does in the normal case, what it does at the two
 * ends of the list, and what it throws when asked for something impossible.</p>
 *
 * <p>Run it with {@code ./gradlew test}, or one block at a time with
 * {@code ./gradlew test --tests '*Removing*'}.</p>
 */
@DisplayName("SinglyLinkedList")
class SinglyLinkedListTest {

    // -----------------------------------------------------------------------
    @Nested
    @DisplayName("Construction")
    class Construction {

        @Test
        @DisplayName("a new list is empty")
        void newListIsEmpty() {
            SinglyLinkedList<String> list = new SinglyLinkedList<>();
            assertEquals(0, list.size());
            assertTrue(list.isEmpty());
            assertEquals("[]", list.toString());
        }

        @Test
        @DisplayName("of(...) keeps the argument order")
        void ofKeepsOrder() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");
            assertEquals(List.of("A", "B", "C"), list.toList());
            assertEquals(3, list.size());
        }

        @Test
        @DisplayName("of() with no arguments builds an empty list")
        void ofNothing() {
            assertTrue(SinglyLinkedList.of().isEmpty());
        }

        @Test
        @DisplayName("copyOf copies any Iterable, in order")
        void copyOfAnyIterable() {
            SinglyLinkedList<Integer> list = SinglyLinkedList.copyOf(List.of(1, 2, 3));
            assertEquals(List.of(1, 2, 3), list.toList());
        }

        @Test
        @DisplayName("copyOf of another linked list is an independent copy")
        void copyOfIsIndependent() {
            SinglyLinkedList<String> original = SinglyLinkedList.of("A", "B");
            SinglyLinkedList<String> copy = SinglyLinkedList.copyOf(original);

            copy.addLast("C");

            assertEquals(2, original.size());
            assertEquals(3, copy.size());
        }

        @Test
        @DisplayName("copyOf(null) is rejected")
        void copyOfNull() {
            assertThrows(NullPointerException.class, () -> SinglyLinkedList.copyOf(null));
        }
    }

    // -----------------------------------------------------------------------
    @Nested
    @DisplayName("Adding")
    class Adding {

        @Test
        @DisplayName("addFirst puts the value at the front")
        void addFirstPrepends() {
            SinglyLinkedList<String> list = new SinglyLinkedList<>();
            list.addFirst("B");
            list.addFirst("A");
            assertEquals(List.of("A", "B"), list.toList());
        }

        @Test
        @DisplayName("addFirst on an empty list sets both ends")
        void addFirstOnEmptySetsBothEnds() {
            SinglyLinkedList<String> list = new SinglyLinkedList<>();
            list.addFirst("A");
            assertEquals("A", list.first());
            assertEquals("A", list.last());
            assertEquals(1, list.size());
        }

        @Test
        @DisplayName("addLast appends")
        void addLastAppends() {
            SinglyLinkedList<String> list = new SinglyLinkedList<>();
            list.addLast("A");
            list.addLast("B");
            assertEquals(List.of("A", "B"), list.toList());
            assertEquals("B", list.last());
        }

        @Test
        @DisplayName("add is an alias for addLast")
        void addIsAddLast() {
            SinglyLinkedList<String> list = new SinglyLinkedList<>();
            list.add("A");
            list.add("B");
            assertEquals(List.of("A", "B"), list.toList());
        }

        @Test
        @DisplayName("insertAt in the middle relinks correctly")
        void insertInMiddle() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "C");
            list.insertAt(1, "B");
            assertEquals(List.of("A", "B", "C"), list.toList());
        }

        @Test
        @DisplayName("insertAt(0) behaves like addFirst")
        void insertAtZero() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("B");
            list.insertAt(0, "A");
            assertEquals(List.of("A", "B"), list.toList());
            assertEquals("A", list.first());
        }

        @Test
        @DisplayName("insertAt(size) appends and keeps the tail correct")
        void insertAtEnd() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A");
            list.insertAt(1, "B");
            assertEquals(List.of("A", "B"), list.toList());
            assertEquals("B", list.last());

            list.addLast("C");   // proves the tail pointer survived the insert
            assertEquals(List.of("A", "B", "C"), list.toList());
        }

        @ParameterizedTest(name = "insertAt({0}) on a list of 2 is rejected")
        @ValueSource(ints = {-1, 3, 99})
        void insertAtBadIndex(int index) {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B");
            assertThrows(IndexOutOfBoundsException.class, () -> list.insertAt(index, "X"));
        }

        @Test
        @DisplayName("addAll appends every element and reports whether it changed anything")
        void addAll() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A");
            assertTrue(list.addAll(List.of("B", "C")));
            assertEquals(List.of("A", "B", "C"), list.toList());
            assertFalse(list.addAll(List.of()));
            assertEquals(3, list.size());
        }

        @Test
        @DisplayName("null elements are allowed")
        void nullsAllowed() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", null, "C");
            assertNull(list.get(1));
            assertEquals(3, list.size());
        }
    }

    // -----------------------------------------------------------------------
    @Nested
    @DisplayName("Reading")
    class Reading {

        @Test
        @DisplayName("get returns the element at each position")
        void getByIndex() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");
            assertEquals("A", list.get(0));
            assertEquals("B", list.get(1));
            assertEquals("C", list.get(2));
        }

        @ParameterizedTest(name = "get({0}) on a list of 3 is rejected")
        @ValueSource(ints = {-1, 3, 100})
        void getBadIndex(int index) {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");
            assertThrows(IndexOutOfBoundsException.class, () -> list.get(index));
        }

        @Test
        @DisplayName("set overwrites and returns the previous value")
        void setReturnsOldValue() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B");
            assertEquals("B", list.set(1, "Z"));
            assertEquals(List.of("A", "Z"), list.toList());
        }

        @Test
        @DisplayName("first and last read the two ends")
        void firstAndLast() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");
            assertEquals("A", list.first());
            assertEquals("C", list.last());
        }

        @Test
        @DisplayName("first and last reject an empty list")
        void endsOfEmptyList() {
            SinglyLinkedList<String> empty = new SinglyLinkedList<>();
            assertThrows(NoSuchElementException.class, empty::first);
            assertThrows(NoSuchElementException.class, empty::last);
        }

        @Test
        @DisplayName("indexOf finds the first match, lastIndexOf the last")
        void indexOfBothDirections() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C", "B");
            assertEquals(1, list.indexOf("B"));
            assertEquals(3, list.lastIndexOf("B"));
        }

        @Test
        @DisplayName("indexOf and lastIndexOf return -1 when absent")
        void indexOfMissing() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B");
            assertEquals(-1, list.indexOf("Z"));
            assertEquals(-1, list.lastIndexOf("Z"));
        }

        @Test
        @DisplayName("searching for null does not blow up")
        void indexOfNull() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", null, "C");
            assertEquals(1, list.indexOf(null));
            assertTrue(list.contains(null));
        }

        @Test
        @DisplayName("contains agrees with indexOf")
        void contains() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B");
            assertTrue(list.contains("A"));
            assertFalse(list.contains("Z"));
        }
    }

    // -----------------------------------------------------------------------
    @Nested
    @DisplayName("Removing")
    class Removing {

        @Test
        @DisplayName("removeFirst returns the value and moves the head")
        void removeFirst() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");
            assertEquals("A", list.removeFirst());
            assertEquals(List.of("B", "C"), list.toList());
            assertEquals("B", list.first());
        }

        @Test
        @DisplayName("removing the only element clears both ends")
        void removeTheOnlyElement() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A");
            assertEquals("A", list.removeFirst());
            assertTrue(list.isEmpty());

            list.addLast("B");   // proves the tail pointer was reset, not left dangling
            assertEquals(List.of("B"), list.toList());
        }

        @Test
        @DisplayName("removeLast returns the value and moves the tail back")
        void removeLast() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");
            assertEquals("C", list.removeLast());
            assertEquals(List.of("A", "B"), list.toList());
            assertEquals("B", list.last());

            list.addLast("D");
            assertEquals(List.of("A", "B", "D"), list.toList());
        }

        @Test
        @DisplayName("removeAt in the middle skips the node")
        void removeInMiddle() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");
            assertEquals("B", list.removeAt(1));
            assertEquals(List.of("A", "C"), list.toList());
        }

        @Test
        @DisplayName("removeAt(size - 1) keeps the tail usable")
        void removeAtEnd() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");
            assertEquals("C", list.removeAt(2));
            assertEquals("B", list.last());

            list.addLast("D");
            assertEquals(List.of("A", "B", "D"), list.toList());
        }

        @ParameterizedTest(name = "removeAt({0}) on a list of 2 is rejected")
        @ValueSource(ints = {-1, 2, 42})
        void removeAtBadIndex(int index) {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B");
            assertThrows(IndexOutOfBoundsException.class, () -> list.removeAt(index));
        }

        @Test
        @DisplayName("remove(value) deletes the first match only")
        void removeFirstMatchOnly() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "A");
            assertTrue(list.remove("A"));
            assertEquals(List.of("B", "A"), list.toList());
        }

        @Test
        @DisplayName("remove(value) reports false when nothing matched")
        void removeMissingValue() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A");
            assertFalse(list.remove("Z"));
            assertEquals(1, list.size());
        }

        @Test
        @DisplayName("removeFirst and removeLast reject an empty list")
        void removeFromEmpty() {
            SinglyLinkedList<String> empty = new SinglyLinkedList<>();
            assertThrows(NoSuchElementException.class, empty::removeFirst);
            assertThrows(NoSuchElementException.class, empty::removeLast);
        }

        @Test
        @DisplayName("removeIf drops the matching elements in one pass")
        void removeIfMatching() {
            SinglyLinkedList<Integer> list = SinglyLinkedList.of(1, 2, 3, 4, 5, 6);
            assertEquals(3, list.removeIf(n -> n % 2 == 0));
            assertEquals(List.of(1, 3, 5), list.toList());
        }

        @Test
        @DisplayName("removeIf can empty the list and leave it reusable")
        void removeIfEverything() {
            SinglyLinkedList<Integer> list = SinglyLinkedList.of(1, 2, 3);
            assertEquals(3, list.removeIf(n -> true));
            assertTrue(list.isEmpty());
            assertEquals("[]", list.toString());

            list.addLast(9);
            assertEquals(List.of(9), list.toList());
        }

        @Test
        @DisplayName("removeIf that matches the head and the tail keeps both ends correct")
        void removeIfAtBothEnds() {
            SinglyLinkedList<Integer> list = SinglyLinkedList.of(1, 2, 3);
            assertEquals(2, list.removeIf(n -> n != 2));
            assertEquals(2, list.first());
            assertEquals(2, list.last());

            list.addLast(4);
            assertEquals(List.of(2, 4), list.toList());
        }

        @Test
        @DisplayName("removeIf that matches nothing changes nothing")
        void removeIfNothing() {
            SinglyLinkedList<Integer> list = SinglyLinkedList.of(1, 2, 3);
            assertEquals(0, list.removeIf(n -> n > 100));
            assertEquals(List.of(1, 2, 3), list.toList());
        }

        @Test
        @DisplayName("clear empties the list and leaves it reusable")
        void clear() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B");
            list.clear();
            assertTrue(list.isEmpty());
            assertEquals(0, list.size());

            list.addLast("C");
            assertEquals(List.of("C"), list.toList());
        }
    }

    // -----------------------------------------------------------------------
    @Nested
    @DisplayName("Reversing")
    class Reversing {

        @Test
        @DisplayName("reverse turns the list around in place")
        void reverseInPlace() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C", "D");
            list.reverse();
            assertEquals(List.of("D", "C", "B", "A"), list.toList());
        }

        @Test
        @DisplayName("reverse repairs both ends")
        void reverseFixesHeadAndTail() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");
            list.reverse();
            assertEquals("C", list.first());
            assertEquals("A", list.last());

            list.addLast("Z");   // only passes if the tail really moved
            assertEquals(List.of("C", "B", "A", "Z"), list.toList());
        }

        @Test
        @DisplayName("reversing twice gives the original back")
        void reverseTwice() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C", "D", "E");
            list.reverse();
            list.reverse();
            assertEquals(List.of("A", "B", "C", "D", "E"), list.toList());
        }

        @Test
        @DisplayName("reversing an empty or single-element list is harmless")
        void reverseTinyLists() {
            SinglyLinkedList<String> empty = new SinglyLinkedList<>();
            empty.reverse();
            assertTrue(empty.isEmpty());

            SinglyLinkedList<String> one = SinglyLinkedList.of("A");
            one.reverse();
            assertEquals(List.of("A"), one.toList());
            assertEquals("A", one.first());
            assertEquals("A", one.last());
        }

        @Test
        @DisplayName("reversed returns a copy and leaves the original alone")
        void reversedIsNonDestructive() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");
            SinglyLinkedList<String> flipped = list.reversed();

            assertEquals(List.of("C", "B", "A"), flipped.toList());
            assertEquals(List.of("A", "B", "C"), list.toList());
        }
    }

    // -----------------------------------------------------------------------
    @Nested
    @DisplayName("Two-pointer algorithms")
    class TwoPointerAlgorithms {

        @ParameterizedTest(name = "findMiddle of a list of {0} elements is {1}")
        @CsvSource({
                "1, A",
                "2, B",
                "3, B",
                "4, C",
                "5, C",
                "6, D",
                "7, D",
                "8, E"
        })
        void findMiddleForEveryLength(int length, String expected) {
            String[] letters = {"A", "B", "C", "D", "E", "F", "G", "H"};
            SinglyLinkedList<String> list = new SinglyLinkedList<>();
            for (int i = 0; i < length; i++) {
                list.addLast(letters[i]);
            }
            assertEquals(expected, list.findMiddle());
        }

        @Test
        @DisplayName("findMiddle rejects an empty list")
        void findMiddleOfEmpty() {
            assertThrows(NoSuchElementException.class,
                    () -> new SinglyLinkedList<String>().findMiddle());
        }

        @ParameterizedTest(name = "nthFromEnd({0}) of A B C D E is {1}")
        @CsvSource({"1, E", "2, D", "3, C", "4, B", "5, A"})
        void nthFromEnd(int n, String expected) {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C", "D", "E");
            assertEquals(expected, list.nthFromEnd(n));
        }

        @Test
        @DisplayName("nthFromEnd rejects n below 1")
        void nthFromEndRejectsZero() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A");
            assertThrows(IllegalArgumentException.class, () -> list.nthFromEnd(0));
            assertThrows(IllegalArgumentException.class, () -> list.nthFromEnd(-3));
        }

        @Test
        @DisplayName("nthFromEnd rejects n larger than the list")
        void nthFromEndPastTheStart() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B");
            assertThrows(NoSuchElementException.class, () -> list.nthFromEnd(3));
            assertThrows(NoSuchElementException.class,
                    () -> new SinglyLinkedList<String>().nthFromEnd(1));
        }

        @Test
        @DisplayName("hasCycle is false for any list the public API can build")
        void noCycleNormally() {
            assertFalse(new SinglyLinkedList<String>().hasCycle());
            assertFalse(SinglyLinkedList.of("A").hasCycle());
            assertFalse(SinglyLinkedList.of("A", "B", "C", "D").hasCycle());
        }

        @Test
        @DisplayName("hasCycle finds a loop back into the middle of the chain")
        void cycleIntoTheMiddle() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C", "D");
            list.corruptIntoCycle(1);
            assertTrue(list.hasCycle());
        }

        @Test
        @DisplayName("hasCycle finds a single node pointing at itself")
        void selfLoop() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A");
            list.corruptIntoCycle(0);
            assertTrue(list.hasCycle());
        }
    }

    // -----------------------------------------------------------------------
    @Nested
    @DisplayName("Traversal and conversion")
    class TraversalAndConversion {

        @Test
        @DisplayName("the enhanced for-loop visits every element in order")
        void iterateInOrder() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");
            List<String> seen = new ArrayList<>();
            for (String value : list) {
                seen.add(value);
            }
            assertEquals(List.of("A", "B", "C"), seen);
        }

        @Test
        @DisplayName("an iterator on an empty list has nothing to give")
        void iterateEmpty() {
            Iterator<String> it = new SinglyLinkedList<String>().iterator();
            assertFalse(it.hasNext());
            assertThrows(NoSuchElementException.class, it::next);
        }

        @Test
        @DisplayName("next past the end throws")
        void iterateTooFar() {
            Iterator<String> it = SinglyLinkedList.of("A").iterator();
            assertEquals("A", it.next());
            assertThrows(NoSuchElementException.class, it::next);
        }

        @Test
        @DisplayName("toList produces an independent copy")
        void toListIsACopy() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B");
            List<String> copy = list.toList();
            copy.add("C");
            assertEquals(2, list.size());
        }

        @Test
        @DisplayName("toArray holds the elements in order")
        void toArrayInOrder() {
            Object[] array = SinglyLinkedList.of("A", "B", "C").toArray();
            assertEquals(3, array.length);
            assertEquals("A", array[0]);
            assertEquals("C", array[2]);
        }

        @Test
        @DisplayName("toString renders the chain with arrows")
        void toStringRendersArrows() {
            assertEquals("[A -> B -> C]", SinglyLinkedList.of("A", "B", "C").toString());
            assertEquals("[]", new SinglyLinkedList<String>().toString());
            assertEquals("[A -> null]", SinglyLinkedList.of("A", null).toString());
        }

        @Test
        @DisplayName("equal contents in the same order means equal lists")
        void equalityByContent() {
            assertEquals(SinglyLinkedList.of("A", "B"), SinglyLinkedList.of("A", "B"));
            assertEquals(SinglyLinkedList.of("A", "B").hashCode(),
                    SinglyLinkedList.of("A", "B").hashCode());
        }

        @Test
        @DisplayName("order and length are both part of equality")
        void inequality() {
            assertNotEquals(SinglyLinkedList.of("A", "B"), SinglyLinkedList.of("B", "A"));
            assertNotEquals(SinglyLinkedList.of("A"), SinglyLinkedList.of("A", "B"));
            assertNotEquals(SinglyLinkedList.of("A"), "A");
        }
    }

    // -----------------------------------------------------------------------
    @Nested
    @DisplayName("Generics")
    class Generics {

        @Test
        @DisplayName("the list works with any element type")
        void anyType() {
            SinglyLinkedList<Integer> numbers = SinglyLinkedList.of(1, 2, 3);
            assertEquals(2, numbers.findMiddle());

            SinglyLinkedList<Double> doubles = SinglyLinkedList.of(1.5, 2.5);
            assertEquals(2.5, doubles.last());

            SinglyLinkedList<List<String>> nested =
                    SinglyLinkedList.of(List.of("a"), List.of("b"));
            assertEquals(List.of("b"), nested.get(1));
        }

        @Test
        @DisplayName("values come back already typed, with no cast")
        void noCastNeeded() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("hello", "world");
            // No cast on the next line: that is what the type parameter buys.
            int length = list.first().length();
            assertEquals(5, length);
        }
    }

    // -----------------------------------------------------------------------
    @Nested
    @DisplayName("Behaviour under a long sequence of operations")
    class Mixed {

        @Test
        @DisplayName("size stays correct through a hundred mixed operations")
        void sizeStaysHonest() {
            SinglyLinkedList<Integer> list = new SinglyLinkedList<>();
            List<Integer> reference = new ArrayList<>();

            for (int i = 0; i < 100; i++) {
                if (i % 3 == 0) {
                    list.addFirst(i);
                    reference.add(0, i);
                } else {
                    list.addLast(i);
                    reference.add(i);
                }
            }
            for (int i = 0; i < 30; i++) {
                list.removeFirst();
                reference.remove(0);
            }
            for (int i = 0; i < 20; i++) {
                list.removeLast();
                reference.remove(reference.size() - 1);
            }

            assertEquals(reference.size(), list.size());
            assertEquals(reference, list.toList());
        }

        @Test
        @DisplayName("the list survives being emptied and refilled")
        void emptyAndRefill() {
            SinglyLinkedList<String> list = SinglyLinkedList.of("A", "B", "C");
            while (!list.isEmpty()) {
                list.removeLast();
            }
            assertEquals("[]", list.toString());

            list.addFirst("X");
            list.addLast("Y");
            list.insertAt(1, "W");
            assertEquals(List.of("X", "W", "Y"), list.toList());
            assertEquals("X", list.first());
            assertEquals("Y", list.last());
        }
    }
}

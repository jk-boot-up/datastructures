package org.jk.dsa.learning;

import java.util.ArrayList;
import java.util.Iterator;
import java.util.List;
import java.util.NoSuchElementException;
import java.util.Objects;
import java.util.StringJoiner;
import java.util.function.Predicate;

/**
 * A complete, heavily commented, <b>generic singly linked list</b>, written to
 * be read rather than to be fast.
 *
 * <h2>What a singly linked list is</h2>
 * <p>A chain of small objects called {@link Node nodes}. Each node holds one
 * element and one arrow ({@code next}) to the node after it. The list itself
 * holds nothing but a reference to the first node:</p>
 * <pre>
 *   head                                            tail
 *    |                                               |
 *    v                                               v
 *  +-----+---+   +-----+---+   +-----+---+   +-----+------+
 *  |  A  | --+-->|  B  | --+-->|  C  | --+-->|  D  | null |
 *  +-----+---+   +-----+---+   +-----+---+   +-----+------+
 * </pre>
 * <p>Nothing is contiguous, nothing is indexed. The <em>only</em> way to reach
 * the fifth element is to start at {@code head} and follow four arrows. That
 * one fact explains every complexity number in this class: anything that
 * happens at a known node is O(1), and anything that has to <em>find</em> a
 * node first is O(n).</p>
 *
 * <h2>What "generic" means here</h2>
 * <p>The {@code <T>} after the class name is a type placeholder. You pick the
 * real type when you create the list:</p>
 * <pre>{@code
 * SinglyLinkedList<String>  names   = new SinglyLinkedList<>();
 * SinglyLinkedList<Integer> numbers = new SinglyLinkedList<>();
 * SinglyLinkedList<Book>    shelf   = new SinglyLinkedList<>();
 * }</pre>
 * <p>The compiler then guarantees you cannot put a {@code Book} into
 * {@code names}, and {@code names.get(0)} already <em>is</em> a {@code String}
 * -- no casting needed. Without generics this class would store {@code Object}
 * and every read would need a cast that could fail at runtime.</p>
 *
 * <h2>Internal shape</h2>
 * <p>Three fields do all the work:</p>
 * <ul>
 *   <li>{@code head} -- first node, or {@code null} when the list is empty.</li>
 *   <li>{@code tail} -- last node. A cache, kept only so {@link #addLast(Object)}
 *       and {@link #last()} can be O(1) instead of O(n).</li>
 *   <li>{@code size} -- cached element count, so {@link #size()} is O(1).</li>
 * </ul>
 * <p>Both caches are conveniences, not part of the textbook definition of the
 * structure. Wherever one of them changes the complexity story, the method's
 * documentation says so out loud instead of quietly taking the credit.</p>
 *
 * <h2>Complexity cheat-sheet</h2>
 * <pre>
 *   OPERATION            TIME      SPACE   WHY
 *   size / isEmpty       O(1)      O(1)    cached counter
 *   first                O(1)      O(1)    head is right there
 *   last                 O(1)      O(1)    only because tail is cached
 *   get(i) / set(i)      O(i)      O(1)    must walk i arrows
 *   indexOf / contains   O(n)      O(1)    linear scan
 *   lastIndexOf          O(n)      O(1)    scans on, remembering the last hit
 *   addFirst             O(1)      O(1)    no walking, no shifting
 *   addLast              O(1)      O(1)    only because tail is cached
 *   insertAt(i)          O(i)      O(1)    walk to i-1, then relink
 *   addAll(k elements)   O(k)      O(k)    k O(1) appends, k new nodes
 *   removeFirst          O(1)      O(1)    move head one along
 *   removeLast           O(n)      O(1)    no back-pointer: must re-walk
 *   removeAt(i)          O(i)      O(1)    walk to i-1, then relink
 *   remove(value)        O(n)      O(1)    find, then relink
 *   removeIf             O(n)      O(1)    single pass
 *   clear                O(1)      O(1)    drop head, let the GC do the rest
 *   reverse              O(n)      O(1)    in place, three-pointer walk
 *   findMiddle           O(n)      O(1)    slow/fast pointers, one pass
 *   nthFromEnd           O(n)      O(1)    two pointers n apart, one pass
 *   hasCycle             O(n)      O(1)    Floyd's tortoise and hare
 *   iterator / toString  O(n)      O(1)/O(n)
 *   toList / toArray     O(n)      O(n)    a copy is made
 * </pre>
 *
 * <h2>Against {@code ArrayList}, in one paragraph</h2>
 * <p>An {@code ArrayList} keeps its elements side by side in one block of
 * memory. That buys O(1) random access and excellent cache behaviour, and costs
 * O(n) shifting whenever you insert or delete anywhere but the end. A linked
 * list is the mirror image: O(1) insert and delete <em>once you are standing at
 * the right node</em>, no shifting and no resizing ever, but O(n) to reach a
 * position and a separate heap object per element. Pick the linked list when
 * you mostly add and remove at the front, when you already hold a cursor into
 * the sequence, or when you need stable, predictable per-operation cost with no
 * occasional "grow the array and copy everything" spike. Pick the
 * {@code ArrayList} for almost everything else. The full comparison is in
 * README.md and in {@code docs/animation.html}.</p>
 *
 * <p>This class is deliberately <b>not</b> thread-safe and does not implement
 * {@code java.util.List}: implementing that interface would drag in twenty
 * methods that teach nothing and would bury the ones that do.</p>
 *
 * @param <T> type of the elements stored in this list
 */
public class SinglyLinkedList<T> implements Iterable<T> {

    /** First node of the chain, or {@code null} if the list is empty. */
    private Node<T> head;

    /** Last node of the chain, or {@code null} if the list is empty. */
    private Node<T> tail;

    /** How many elements the list currently holds. */
    private int size;

    // -----------------------------------------------------------------------
    // Construction
    // -----------------------------------------------------------------------

    /**
     * Creates an empty list.
     *
     * <p>Time: O(1). Space: O(1).</p>
     */
    public SinglyLinkedList() {
        this.head = null;
        this.tail = null;
        this.size = 0;
    }

    /**
     * Convenience factory that builds a list from plain values, handy in tests
     * and demos: {@code SinglyLinkedList.of("A", "B", "C")}.
     *
     * <p>Time: O(n) -- one O(1) {@link #addLast(Object)} per value.<br>
     * Space: O(n) -- one node per value.</p>
     *
     * @param values the values to append, in order
     * @param <E>    element type, inferred from the arguments
     * @return a new list containing {@code values} in the given order
     */
    @SafeVarargs
    public static <E> SinglyLinkedList<E> of(E... values) {
        SinglyLinkedList<E> list = new SinglyLinkedList<>();
        for (E value : values) {
            list.addLast(value);
        }
        return list;
    }

    /**
     * Builds a list holding the same elements, in the same order, as any
     * {@link Iterable} -- another linked list, an {@code ArrayList}, a
     * {@code Set}, anything.
     *
     * <p>Time: O(n). Space: O(n).</p>
     *
     * @param source the elements to copy (must not be {@code null} itself,
     *               though it may contain {@code null} elements)
     * @param <E>    element type
     * @return a new list holding a copy of {@code source}
     */
    public static <E> SinglyLinkedList<E> copyOf(Iterable<? extends E> source) {
        Objects.requireNonNull(source, "source");
        SinglyLinkedList<E> list = new SinglyLinkedList<>();
        for (E value : source) {
            list.addLast(value);
        }
        return list;
    }

    // -----------------------------------------------------------------------
    // Queries
    // -----------------------------------------------------------------------

    /**
     * Number of elements currently stored.
     *
     * <p>Time: O(1) -- we keep a running counter instead of walking the chain.
     * A textbook singly linked list without that counter would need O(n) here.
     * <br>Space: O(1).</p>
     *
     * @return the element count
     */
    public int size() {
        return size;
    }

    /**
     * Whether the list holds no elements.
     *
     * <p>Time: O(1). Space: O(1).</p>
     *
     * @return {@code true} when the list is empty
     */
    public boolean isEmpty() {
        return size == 0;
    }

    /**
     * Returns the element at {@code index}, counting from 0.
     *
     * <p>Unlike an array, a linked list cannot jump straight to a position: the
     * only way in is through {@code head}, following {@code next} arrows one at
     * a time. That walk is what makes this O(index) rather than O(1), and it is
     * the single biggest reason not to write
     * {@code for (int i = 0; i < list.size(); i++) list.get(i);} -- that loop
     * is quietly O(n&sup2;). Use the iterator (an enhanced for-loop) instead,
     * which is O(n) in total.</p>
     *
     * <p>Time: O(index), worst case O(n).<br>
     * Space: O(1) -- a single cursor variable.</p>
     *
     * @param index zero-based position
     * @return the element stored at that position
     * @throws IndexOutOfBoundsException if {@code index < 0 || index >= size()}
     */
    public T get(int index) {
        return nodeAt(index).value;
    }

    /**
     * Overwrites the element at {@code index} and returns the old value.
     *
     * <p>Time: O(index) -- the walk costs; the overwrite itself is O(1).<br>
     * Space: O(1).</p>
     *
     * @param index zero-based position
     * @param value the new value
     * @return the value that was previously stored there
     * @throws IndexOutOfBoundsException if {@code index < 0 || index >= size()}
     */
    public T set(int index, T value) {
        Node<T> node = nodeAt(index);
        T previous = node.value;
        node.value = value;
        return previous;
    }

    /**
     * First element of the list.
     *
     * <p>Time: O(1). Space: O(1).</p>
     *
     * @return the head value
     * @throws NoSuchElementException if the list is empty
     */
    public T first() {
        requireNonEmpty();
        return head.value;
    }

    /**
     * Last element of the list.
     *
     * <p>Time: O(1) -- only because we cache {@code tail}. Without that field
     * this would be an O(n) walk.<br>
     * Space: O(1).</p>
     *
     * @return the tail value
     * @throws NoSuchElementException if the list is empty
     */
    public T last() {
        requireNonEmpty();
        return tail.value;
    }

    /**
     * Position of the <b>first</b> node whose value equals {@code value}, or -1.
     *
     * <p>{@link Objects#equals(Object, Object)} is used so that {@code null}
     * elements are handled without a {@code NullPointerException}.</p>
     *
     * <p>Time: O(n) -- in the worst case every node is compared.<br>
     * Space: O(1).</p>
     *
     * @param value the value to look for (may be {@code null})
     * @return the zero-based index, or -1 when not present
     */
    public int indexOf(T value) {
        int index = 0;
        for (Node<T> cursor = head; cursor != null; cursor = cursor.next) {
            if (Objects.equals(cursor.value, value)) {
                return index;
            }
            index++;
        }
        return -1;
    }

    /**
     * Position of the <b>last</b> node whose value equals {@code value}, or -1.
     *
     * <p>An {@code ArrayList} can search backwards from the end; this list
     * cannot, because no node knows its predecessor. So we scan forwards all
     * the way and simply remember the most recent match. Same O(n), but note
     * that unlike {@code indexOf} it can never stop early.</p>
     *
     * <p>Time: O(n), always the full list. Space: O(1).</p>
     *
     * @param value the value to look for (may be {@code null})
     * @return the zero-based index of the last match, or -1 when not present
     */
    public int lastIndexOf(T value) {
        int index = 0;
        int found = -1;
        for (Node<T> cursor = head; cursor != null; cursor = cursor.next) {
            if (Objects.equals(cursor.value, value)) {
                found = index;
            }
            index++;
        }
        return found;
    }

    /**
     * Whether {@code value} appears anywhere in the list.
     *
     * <p>Time: O(n). Space: O(1).</p>
     *
     * @param value the value to look for (may be {@code null})
     * @return {@code true} when the value is present
     */
    public boolean contains(T value) {
        return indexOf(value) >= 0;
    }

    // -----------------------------------------------------------------------
    // Insertions
    // -----------------------------------------------------------------------

    /**
     * Inserts {@code value} at the very front of the list.
     *
     * <p>Three statements, no walking: make a node, point it at the old head,
     * then call it the new head. This is the operation a linked list wins
     * outright -- an {@code ArrayList} must shift every single element one slot
     * to the right to make room at index 0, which is O(n).</p>
     *
     * <p>Time: O(1). Space: O(1) -- one new node.</p>
     *
     * @param value the value to prepend (may be {@code null})
     */
    public void addFirst(T value) {
        Node<T> fresh = new Node<>(value);
        fresh.next = head;      // new node points at the old first node
        head = fresh;           // ... and becomes the new first node
        if (tail == null) {     // list was empty: the one node is also the tail
            tail = fresh;
        }
        size++;
    }

    /**
     * Appends {@code value} to the end of the list.
     *
     * <p>Time: O(1) because {@code tail} tells us where the end is. If we had
     * no tail pointer we would have to walk the whole chain: O(n).<br>
     * Space: O(1) -- one new node.</p>
     *
     * @param value the value to append (may be {@code null})
     */
    public void addLast(T value) {
        Node<T> fresh = new Node<>(value);
        if (tail == null) {     // empty list: the new node is both head and tail
            head = fresh;
        } else {
            tail.next = fresh;  // old last node now points at the new node
        }
        tail = fresh;
        size++;
    }

    /**
     * Alias for {@link #addLast(Object)}, so that {@code list.add(x)} reads the
     * way it does on {@code java.util.List}.
     *
     * <p>Time: O(1). Space: O(1).</p>
     *
     * @param value the value to append (may be {@code null})
     */
    public void add(T value) {
        addLast(value);
    }

    /**
     * Inserts {@code value} so that it ends up at position {@code index}.
     *
     * <p>{@code index == size()} is allowed and means "append".</p>
     *
     * <p>The relinking itself is two assignments and would be O(1) if somebody
     * handed us the preceding node. The cost is entirely in <em>finding</em>
     * that node, and no amount of cleverness avoids the walk.</p>
     *
     * <p>Time: O(index) -- we walk to the node just before the target slot.<br>
     * Space: O(1).</p>
     *
     * @param index where the value should land, 0..size()
     * @param value the value to insert (may be {@code null})
     * @throws IndexOutOfBoundsException if {@code index < 0 || index > size()}
     */
    public void insertAt(int index, T value) {
        if (index < 0 || index > size) {
            throw new IndexOutOfBoundsException(
                    "insertAt index " + index + " is outside 0.." + size);
        }
        if (index == 0) {
            addFirst(value);
            return;
        }
        if (index == size) {
            addLast(value);
            return;
        }
        Node<T> previous = nodeAt(index - 1);
        Node<T> fresh = new Node<>(value);
        fresh.next = previous.next;   // new node takes over the rest of the chain
        previous.next = fresh;        // ... and gets hooked in after `previous`
        size++;
    }

    /**
     * Appends every element of {@code values}, in order.
     *
     * <p>Time: O(k) for k appended elements -- each append is O(1).<br>
     * Space: O(k) -- one new node per element.</p>
     *
     * @param values the elements to append
     * @return {@code true} if the list changed (that is, if {@code values} was
     *         not empty)
     */
    public boolean addAll(Iterable<? extends T> values) {
        Objects.requireNonNull(values, "values");
        int before = size;
        for (T value : values) {
            addLast(value);
        }
        return size != before;
    }

    // -----------------------------------------------------------------------
    // Removals
    // -----------------------------------------------------------------------

    /**
     * Removes and returns the first element.
     *
     * <p>The counterpart to {@link #addFirst(Object)}, and equally cheap: move
     * {@code head} one node along. This pair is what makes a singly linked list
     * a perfectly good stack, and (with {@link #addLast(Object)}) a perfectly
     * good queue.</p>
     *
     * <p>Time: O(1). Space: O(1).</p>
     *
     * @return the removed value
     * @throws NoSuchElementException if the list is empty
     */
    public T removeFirst() {
        requireNonEmpty();
        Node<T> removed = head;
        head = removed.next;    // second node becomes the first
        removed.next = null;    // unlink so the garbage collector can reclaim it
        if (head == null) {     // we removed the only node
            tail = null;
        }
        size--;
        return removed.value;
    }

    /**
     * Removes and returns the last element.
     *
     * <p>This is the operation a singly linked list is bad at, and it is worth
     * understanding exactly why. We know where the last node is -- {@code tail}
     * points at it. What we need, though, is the node <em>before</em> it, so
     * that it can become the new tail, and no node carries a backward arrow. So
     * we walk from the head until we find the node whose {@code next} is the
     * tail. A <em>doubly</em> linked list stores that backward arrow and does
     * this in O(1); that is the main thing the extra pointer per node buys.</p>
     *
     * <p>Time: O(n). Space: O(1).</p>
     *
     * @return the removed value
     * @throws NoSuchElementException if the list is empty
     */
    public T removeLast() {
        requireNonEmpty();
        if (head == tail) {           // exactly one node
            return removeFirst();
        }
        Node<T> cursor = head;
        while (cursor.next != tail) { // stop on the node before the tail
            cursor = cursor.next;
        }
        T value = tail.value;
        cursor.next = null;           // new end of chain
        tail = cursor;
        size--;
        return value;
    }

    /**
     * Removes and returns the element at {@code index}.
     *
     * <p>Time: O(index). Space: O(1).</p>
     *
     * @param index zero-based position
     * @return the removed value
     * @throws IndexOutOfBoundsException if {@code index < 0 || index >= size()}
     */
    public T removeAt(int index) {
        checkElementIndex(index);
        if (index == 0) {
            return removeFirst();
        }
        Node<T> previous = nodeAt(index - 1);
        Node<T> removed = previous.next;
        previous.next = removed.next;   // skip over the removed node
        if (removed == tail) {          // we deleted the last node
            tail = previous;
        }
        removed.next = null;
        size--;
        return removed.value;
    }

    /**
     * Removes the first node whose value equals {@code value}.
     *
     * <p>Time: O(n). Space: O(1).</p>
     *
     * @param value the value to remove (may be {@code null})
     * @return {@code true} if something was removed
     */
    public boolean remove(T value) {
        int index = indexOf(value);
        if (index < 0) {
            return false;
        }
        removeAt(index);
        return true;
    }

    /**
     * Removes every element for which {@code predicate} returns {@code true}.
     *
     * <p>Done in a single pass, keeping one cursor on the node before the one
     * being examined -- the standard "previous/current" idiom for editing a
     * singly linked list in place. Compare that with the naive alternative of
     * calling {@link #remove(Object)} in a loop, which would be O(n&sup2;).</p>
     *
     * <p>Time: O(n). Space: O(1).</p>
     *
     * @param predicate test applied to every element
     * @return the number of elements removed
     */
    public int removeIf(Predicate<? super T> predicate) {
        Objects.requireNonNull(predicate, "predicate");
        int removed = 0;
        Node<T> previous = null;
        Node<T> current = head;
        while (current != null) {
            Node<T> next = current.next;
            if (predicate.test(current.value)) {
                if (previous == null) {
                    head = next;        // dropping the very first node
                } else {
                    previous.next = next;
                }
                if (current == tail) {  // dropping the last node
                    tail = previous;
                }
                current.next = null;    // help the garbage collector
                size--;
                removed++;
            } else {
                previous = current;     // only advance when we kept the node
            }
            current = next;
        }
        return removed;
    }

    /**
     * Empties the list.
     *
     * <p>Dropping {@code head} is enough: nothing references the first node any
     * more, so the whole chain becomes garbage-collectible in one go. There is
     * no array to null out element by element.</p>
     *
     * <p>Time: O(1). Space: O(1).</p>
     */
    public void clear() {
        head = null;
        tail = null;
        size = 0;
    }

    // -----------------------------------------------------------------------
    // Classic linked-list algorithms
    // -----------------------------------------------------------------------

    /**
     * Reverses the list <b>in place</b>, so that the old last element becomes
     * the first.
     *
     * <p>Three cursors walk the chain once, and each node's arrow is turned
     * around as it is passed. {@code next} has to be saved <em>before</em> the
     * arrow is flipped, because flipping it destroys the only route to the rest
     * of the list:</p>
     * <pre>
     *   previous = null, current = A
     *   save next=B  ·  A.next = null      ·  previous=A, current=B
     *   save next=C  ·  B.next = A         ·  previous=B, current=C
     *   save next=null · C.next = B        ·  previous=C, current=null
     *   head = previous = C
     * </pre>
     * <p>Note that no node is created or copied: reversing an array means
     * moving n values around, while reversing a linked list means rewriting n
     * arrows and swapping two fields.</p>
     *
     * <p>Time: O(n) -- one pass.<br>
     * Space: O(1) -- three reference variables, regardless of length.</p>
     */
    public void reverse() {
        Node<T> previous = null;
        Node<T> current = head;
        while (current != null) {
            Node<T> next = current.next;  // save the rest of the chain first
            current.next = previous;      // flip this node's arrow backwards
            previous = current;           // step both cursors forward
            current = next;
        }
        Node<T> oldHead = head;
        head = previous;                  // the last node visited is the new head
        tail = oldHead;                   // ... and the old head is the new tail
    }

    /**
     * Returns a <b>new</b> list holding the same elements in reverse order,
     * leaving this list untouched.
     *
     * <p>Time: O(n). Space: O(n) -- a fresh node per element. That extra space
     * is the price of not mutating the original; use {@link #reverse()} when
     * you do not need the original to survive.</p>
     *
     * @return a reversed copy
     */
    public SinglyLinkedList<T> reversed() {
        SinglyLinkedList<T> out = new SinglyLinkedList<>();
        for (T value : this) {
            out.addFirst(value);   // prepending each element reverses the order
        }
        return out;
    }

    /**
     * Returns the value of the <b>middle node</b>, walking the list exactly
     * once using two pointers that move at different speeds -- the "tortoise
     * and hare", or slow/fast pointer, technique.
     *
     * <p>{@code slow} takes one step per iteration; {@code fast} takes two.
     * When {@code fast} runs out of room, it has covered twice the ground, so
     * {@code slow} is standing on the middle. For an even-length list there are
     * two middles and this returns the second, matching the usual convention:
     * for {@code A,B,C,D} the answer is {@code C}.</p>
     *
     * <p>This deliberately ignores the cached {@link #size} field. Plenty of
     * sequences cannot be measured for free -- a network stream, a file read a
     * line at a time -- and the slow/fast race needs no length at all.</p>
     *
     * <p>Time: O(n). Space: O(1).</p>
     *
     * @return the value stored in the middle node
     * @throws NoSuchElementException if the list is empty
     */
    public T findMiddle() {
        requireNonEmpty();
        Node<T> slow = head;
        Node<T> fast = head;
        while (fast != null && fast.next != null) {
            slow = slow.next;           // tortoise: one step
            fast = fast.next.next;      // hare: two steps
        }
        return slow.value;
    }

    /**
     * Returns the value {@code n} places from the end, where {@code n == 1} is
     * the last element.
     *
     * <p>Same trick, different spacing: send one pointer {@code n} steps ahead,
     * then move both together. When the leader falls off the end, the follower
     * is exactly {@code n} from it. One pass, no length arithmetic.</p>
     *
     * <p>Time: O(n). Space: O(1).</p>
     *
     * @param n how far from the end, counting the last element as 1
     * @return the value at that position
     * @throws IllegalArgumentException  if {@code n < 1}
     * @throws NoSuchElementException    if the list is shorter than {@code n}
     */
    public T nthFromEnd(int n) {
        if (n < 1) {
            throw new IllegalArgumentException("n must be at least 1, got " + n);
        }
        Node<T> leader = head;
        for (int i = 0; i < n; i++) {
            if (leader == null) {
                throw new NoSuchElementException(
                        "list has only " + size + " elements, cannot take "
                                + n + " from the end");
            }
            leader = leader.next;
        }
        Node<T> follower = head;
        while (leader != null) {
            leader = leader.next;
            follower = follower.next;
        }
        return follower.value;
    }

    /**
     * Whether the chain loops back on itself, using Floyd's cycle-detection
     * algorithm (again the tortoise and hare, but asking a different question).
     *
     * <p>If there is a loop, the fast pointer keeps lapping the slow one inside
     * it and the two must eventually land on the same node. If there is no
     * loop, the fast pointer simply falls off the end.</p>
     *
     * <p>Nothing in this class's public API can create a cycle -- it is here
     * because a corrupted or hand-built chain can, and because the check costs
     * only constant memory. Marking a suspect list before you print it can save
     * a very long afternoon: {@link #toString()} and the iterator both loop
     * forever on a cyclic chain.</p>
     *
     * <p>Time: O(n). Space: O(1) -- note the contrast with the obvious
     * alternative, remembering every node visited in a {@code HashSet}, which
     * is also O(n) time but O(n) space.</p>
     *
     * @return {@code true} if a node is reachable from itself
     */
    public boolean hasCycle() {
        Node<T> slow = head;
        Node<T> fast = head;
        while (fast != null && fast.next != null) {
            slow = slow.next;
            fast = fast.next.next;
            if (slow == fast) {
                return true;
            }
        }
        return false;
    }

    // -----------------------------------------------------------------------
    // Conversion / iteration
    // -----------------------------------------------------------------------

    /**
     * Copies the elements into a {@link List}, in list order.
     *
     * <p>Time: O(n). Space: O(n).</p>
     *
     * @return a new {@code ArrayList} with the same elements
     */
    public List<T> toList() {
        List<T> out = new ArrayList<>(size);
        for (T value : this) {
            out.add(value);
        }
        return out;
    }

    /**
     * Copies the elements into a plain array, in list order.
     *
     * <p>The return type is {@code Object[]} rather than {@code T[]} because
     * Java erases generic types at compile time: at run time this class has no
     * idea what {@code T} was, so it cannot create an array of it. That is a
     * genuine limitation of Java generics, not of linked lists.</p>
     *
     * <p>Time: O(n). Space: O(n).</p>
     *
     * @return a new array with the same elements
     */
    public Object[] toArray() {
        Object[] out = new Object[size];
        int i = 0;
        for (T value : this) {
            out[i++] = value;
        }
        return out;
    }

    /**
     * Lets the list be used in an enhanced for-loop:
     * {@code for (String s : list) { ... }}.
     *
     * <p>The returned iterator walks the chain lazily -- it holds one cursor and
     * follows {@code next} arrows. Iterating is the right way to visit every
     * element; a counted loop over {@link #get(int)} would restart the walk from
     * the head every time and turn an O(n) job into O(n&sup2;).</p>
     *
     * <p>Time: O(1) to create, O(n) to walk fully. Space: O(1).</p>
     *
     * @return an iterator over the elements, front to back
     */
    @Override
    public Iterator<T> iterator() {
        return new Iterator<>() {
            private Node<T> cursor = head;

            @Override
            public boolean hasNext() {
                return cursor != null;
            }

            @Override
            public T next() {
                if (cursor == null) {
                    throw new NoSuchElementException("iterator moved past the end");
                }
                T value = cursor.value;
                cursor = cursor.next;
                return value;
            }
        };
    }

    /**
     * Two lists are equal when they hold equal elements in the same order.
     *
     * <p>Time: O(n). Space: O(1).</p>
     *
     * @param other the object to compare with
     * @return {@code true} when {@code other} is a list with the same contents
     */
    @Override
    public boolean equals(Object other) {
        if (this == other) {
            return true;
        }
        if (!(other instanceof SinglyLinkedList<?> that) || this.size != that.size) {
            return false;
        }
        Node<T> mine = this.head;
        Node<?> theirs = that.head;
        while (mine != null) {
            if (!Objects.equals(mine.value, theirs.value)) {
                return false;
            }
            mine = mine.next;
            theirs = theirs.next;
        }
        return true;
    }

    /**
     * Hash code consistent with {@link #equals(Object)}, computed the same way
     * {@code java.util.List} defines it.
     *
     * <p>Time: O(n). Space: O(1).</p>
     *
     * @return a hash code derived from the elements and their order
     */
    @Override
    public int hashCode() {
        int hash = 1;
        for (T value : this) {
            hash = 31 * hash + Objects.hashCode(value);
        }
        return hash;
    }

    /**
     * Human-readable form such as {@code [A -> B -> C]}, or {@code []} when
     * empty. Handy for {@code System.out.println(list)} while learning.
     *
     * <p>Time: O(n). Space: O(n) for the produced string.</p>
     *
     * @return the rendered list
     */
    @Override
    public String toString() {
        StringJoiner joiner = new StringJoiner(" -> ", "[", "]");
        for (T value : this) {
            joiner.add(String.valueOf(value));
        }
        return joiner.toString();
    }

    // -----------------------------------------------------------------------
    // Internal helpers
    // -----------------------------------------------------------------------

    /**
     * Walks to the node at {@code index}.
     *
     * <p>Time: O(index). Space: O(1).</p>
     *
     * @param index zero-based position
     * @return the node living at that position
     * @throws IndexOutOfBoundsException if the index is not a valid element slot
     */
    private Node<T> nodeAt(int index) {
        checkElementIndex(index);
        Node<T> cursor = head;
        for (int i = 0; i < index; i++) {
            cursor = cursor.next;
        }
        return cursor;
    }

    /**
     * Guards against indexes that do not point at an existing element.
     *
     * <p>Time: O(1). Space: O(1).</p>
     *
     * @param index the index to validate
     * @throws IndexOutOfBoundsException if {@code index < 0 || index >= size()}
     */
    private void checkElementIndex(int index) {
        if (index < 0 || index >= size) {
            throw new IndexOutOfBoundsException(
                    "index " + index + " is outside 0.." + (size - 1)
                            + " (size = " + size + ")");
        }
    }

    /**
     * Guards operations that make no sense on an empty list.
     *
     * <p>Time: O(1). Space: O(1).</p>
     *
     * @throws NoSuchElementException if the list is empty
     */
    private void requireNonEmpty() {
        if (head == null) {
            throw new NoSuchElementException("the list is empty");
        }
    }

    /**
     * Deliberately corrupts the chain by pointing the last node back at the
     * node at {@code index}, creating a cycle.
     *
     * <p>This exists <b>only</b> so that {@link #hasCycle()} can be
     * demonstrated and tested: no public operation can produce a cycle. It is
     * package-private so it cannot be reached from outside this package, and
     * once it has been called the list must not be printed, iterated,
     * measured or otherwise used -- every walk over it runs forever.</p>
     *
     * <p>Time: O(index). Space: O(1).</p>
     *
     * @param index the node the tail should point back at
     * @throws IndexOutOfBoundsException if the index is not a valid element slot
     */
    void corruptIntoCycle(int index) {
        Node<T> target = nodeAt(index);
        tail.next = target;
    }
}

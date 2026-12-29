# Circular Linked List in Java

**Friends around a table take turns: the last one points back at the first, so the game never has to start again.**

![Circular Linked List](docs/images/structure.svg)

A circular singly linked list of any element type: the last node's next pointer points back to the first node, so the list has no end and no `null`.

Written the way a C textbook writes it, keeping a single pointer, `last`. The first node is then `last.next`, so both ends are one step away: insertion at the beginning and at the end are O(1) from one pointer. Every traversal starts at `last.next` and stops when it comes back round to it (a do-while loop), because there is no `null` to stop at. An empty list has `last == null`; a list of one node points to itself.

The element type is a type parameter, so the list holds any type of object: a node stores a reference to its element, and elements are compared with `equals`.

## The example

Taking turns in a board game, round and round. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| After the last player | Ann, Ben, Cat, Dan; and after Dan it is Ann's turn again |
| Joining the two ends | a table for one points back at itself: Ann 7 -> (back to Ann 7) |
| Joining and leaving the game | insertAtEnd(Eve): 0 steps, 3 pointers set |
| Going home | deleteAtBeginning() = Ben 4: 0 steps |
| Last one standing | five players, and every third one is out: Ann 0 -> Ben 0 -> Cat 0 -> Dan 0 -> Eve 0 -> (back to Ann 0) |
| One list, any type | GenericCircularLinkedList&lt;Character> for a traffic light: R -> G -> Y -> (back to R) |
| Good days and bad days | next turn, insert at either end, delete at the beginning: 1 step in every case |

- **[The story, step by step](docs/circular-linked-list-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `display` | Display: from the first node round to the last, then back to the first. O(n). |
| `count` | Count: go round once from the first node. O(n). |
| `insertAtBeginning` | Insertion at the beginning: the new node goes between last and the old first node. O(1). In an empty list, the new node points to itself and becomes last. |
| `insertAtEnd` | Insertion at the end: insert at the beginning, then move last on to the new node. O(1). |
| `insertAtPosition` | Insertion at position `pos` (0 = before the first node): walk to the node before the position, then change two pointers. O(pos). |
| `deleteAtBeginning` | Deletion at the beginning: last points past the first node. O(1). |
| `deleteAtEnd` | Deletion at the end: walk round to the node before last, point it at the first node, and make it last. O(n): the node before last can only be found by walking. |
| `deleteByKey` | Deletion by key: go round once with prev and current; point prev past the node holding the key. O(n). |
| `search` | Search: the position of the first node holding `key`, going round once, or -1. O(n). |

The demo measures it, and prints:

```text
search, and delete by key, among 1,000: best 1, average 500.5, worst 1,000 comparisons
delete at the end: a whole lap to find the node before the last, O(n), every time
space: one node and one pointer for each element, O(n)
```

## The operations in code

### `display`

```java
/** Display: from the first node round to the last, then back to the first. O(n). */
public String display() {
    if (last == null) {
        return "(empty)";
    }
    StringBuilder s = new StringBuilder();
    Node<T> current = last.next;
    do {
        s.append(current.data).append(" -> ");
        current = current.next;
        steps.step();
    } while (current != last.next);     // stop when back at the first node
    return s.append("(back to ").append(last.next.data).append(')').toString();
}
```

From [GenericCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgeneric/GenericCircularLinkedList.java).

### `count`

```java
/** Count: go round once from the first node. O(n). */
public int count() {
    if (last == null) {
        return 0;
    }
    int c = 0;
    Node<T> current = last.next;
    do {
        c++;
        current = current.next;
        steps.step();
    } while (current != last.next);
    return c;
}
```

From [GenericCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgeneric/GenericCircularLinkedList.java).

### `insertAtBeginning`

```java
/**
 * Insertion at the beginning: the new node goes between last and the old first node. O(1).
 * In an empty list, the new node points to itself and becomes last.
 */
public void insertAtBeginning(T data) {
    Node<T> newNode = new Node<>(data);
    if (last == null) {
        newNode.next = newNode;     // a list of one node points to itself
        last = newNode;
        steps.pointer(2);
        return;
    }
    newNode.next = last.next;       // the new node points to the old first node
    last.next = newNode;            // last points to the new first node
    steps.pointer(2);
}
```

From [GenericCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgeneric/GenericCircularLinkedList.java).

### `insertAtEnd`

```java
/** Insertion at the end: insert at the beginning, then move last on to the new node. O(1). */
public void insertAtEnd(T data) {
    insertAtBeginning(data);
    last = last.next;               // the new node, now after last, becomes last
    steps.pointer(1);
}
```

From [GenericCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgeneric/GenericCircularLinkedList.java).

### `insertAtPosition`

```java
/**
 * Insertion at position {@code pos} (0 = before the first node): walk to the node before the
 * position, then change two pointers. O(pos).
 *
 * @throws IndexOutOfBoundsException when pos is negative or past the end
 */
public void insertAtPosition(int pos, T data) {
    if (pos < 0) {
        throw new IndexOutOfBoundsException("no position " + pos);
    }
    if (pos == 0) {
        insertAtBeginning(data);
        return;
    }
    if (last == null) {
        throw new IndexOutOfBoundsException("no position " + pos + " in an empty list");
    }
    Node<T> prev = last.next;
    for (int i = 0; i < pos - 1; i++) {
        prev = prev.next;
        steps.step();
        if (prev == last.next) {
            throw new IndexOutOfBoundsException("no position " + pos + " in this list");
        }
    }
    Node<T> newNode = new Node<>(data);
    newNode.next = prev.next;
    prev.next = newNode;
    steps.pointer(2);
    if (prev == last) {
        last = newNode;             // inserted after the last node: it is the new last
        steps.pointer(1);
    }
}
```

From [GenericCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgeneric/GenericCircularLinkedList.java).

### `deleteAtBeginning`

```java
/**
 * Deletion at the beginning: last points past the first node. O(1).
 *
 * @throws IllegalStateException "underflow" when the list is empty
 */
public T deleteAtBeginning() {
    if (last == null) {
        throw new IllegalStateException("underflow: the list is empty");
    }
    Node<T> first = last.next;
    if (first == last) {            // the only node
        last = null;
    } else {
        last.next = first.next;
    }
    steps.pointer(1);
    return first.data;
}
```

From [GenericCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgeneric/GenericCircularLinkedList.java).

### The functions they use

```java
/** The data of the next {@code n} turns, starting from the first node and going round as often as needed. */
public String turns(int n) {
    StringBuilder s = new StringBuilder();
    Node<T> current = last.next;
    for (int i = 0; i < n; i++) {
        s.append(i > 0 ? ", " : "").append(current.data);
        current = current.next;
        steps.step();
    }
    return s.toString();
}
```

```java
/**
 * A loop written for a straight list, {@code while (current != null)}: on a circular list it
 * never ends, so it is stopped after {@code limit} steps. Returns the steps walked.
 */
public int walkUntilNull(int limit) {
    int n = 0;
    Node<T> current = last == null ? null : last.next;
    while (current != null && n < limit) {
        current = current.next;
        n++;
    }
    return n;
}
```

```java
/**
 * The counting-out game: starting from the first node, count {@code k} players round the
 * circle and delete the k-th, again and again, until one is left. Returns the players in the
 * order they left, then the winner.
 */
public String countOut(int k) {
    StringBuilder out = new StringBuilder();
    Node<T> prev = last;
    while (last != null && last.next != last) {
        for (int i = 1; i < k; i++) {
            prev = prev.next;
            steps.step();
        }
        Node<T> gone = prev.next;
        prev.next = gone.next;              // the player before points past the one who is out
        steps.pointer(1);
        if (gone == last) {
            last = prev;
        }
        out.append(out.length() > 0 ? ", " : "").append(gone.data);
    }
    return "out: " + out + "; winner " + (last == null ? "none" : last.data);
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/circularlinkedlistgeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgeneric/GenericCircularLinkedList.java) | A circular singly linked list of any element type: the last node's next pointer points back to the first node, so the list has no end and no `null`. |
| [GenericCircularLinkedListDemo.java](src/main/java/com/jk/explore/circularlinkedlistgeneric/GenericCircularLinkedListDemo.java) | Follows a board game from the first turn to the last player left, round and round the table. |
| [Lines.java](src/main/java/com/jk/explore/circularlinkedlistgeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/circularlinkedlistgeneric/Node.java) | A node of a circular linked list: the data it holds and a pointer to the next node. |
| [Player.java](src/main/java/com/jk/explore/circularlinkedlistgeneric/Player.java) | Someone at the table: a type of our own, to show that the list holds any type of object. |
| [StepCounter.java](src/main/java/com/jk/explore/circularlinkedlistgeneric/StepCounter.java) | Counts what a circular-linked-list operation costs: traversal steps (following one next pointer), comparisons (checking one node's data against a key), and pointer changes (setting one last or next pointer). |
| [DemoRunsTest.java](src/test/java/com/jk/explore/circularlinkedlistgeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericCircularLinkedListTest.java](src/test/java/com/jk/explore/circularlinkedlistgeneric/GenericCircularLinkedListTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-circular-linked-list-v1](../03-circular-linked-list-v1) | with loops, for one type of element |
| [03-circular-linked-list-v2](../03-circular-linked-list-v2) | recursively, for one type of element |
| **03-circular-linked-list-v3** | with loops, for any type of element (this project) |
| [03-circular-linked-list-v4](../03-circular-linked-list-v4) | recursively, for any type of element |

---

Linked lists. Before this: [Doubly Linked List](../../linked-lists/02-doubly-linked-list-v1) · Next: [Skip List](../../linked-lists/04-skip-list-v1) · [All projects](../../index.md)

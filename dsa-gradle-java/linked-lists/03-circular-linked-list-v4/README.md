# Circular Linked List in Java

**Friends around a table take turns: the last one points back at the first, so the game never has to start again.**

![Circular Linked List](docs/images/structure.svg)

A circular singly linked list of any element type whose walks are written recursively.

The same structure as the circular-linked-list-v1 project: the last node points back to the first, and the list keeps only `last`, with the first node at `last.next`. A recursion over a circular list cannot stop at `null`, because there is none: its base case is reaching `last`, the end of one lap. Work at the beginning and at the end needs no recursion; finding a node (to search, to insert at a position, to delete by key, or to find the node before last) is recursive. Each call still waiting keeps a call-stack frame, so a recursive lap of n nodes uses O(n) extra space.

The element type is a type parameter, so the list holds any type of object: a node stores a reference to its element, and elements are compared with `equals`.

## The example

Taking turns in a board game, round and round. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| After the last player | Ann, Ben, Cat, Dan; and after Dan it is Ann's turn again |
| Joining the two ends | a table for one points back at itself: Ann 7 -> (back to Ann 7) |
| Joining and leaving the game | insertAtEnd(Eve): 0 steps, 3 pointers set |
| Going home | deleteAtBeginning() = Ben 4: 0 steps |
| Last one standing | five players, and every third one is out: who is left? |
| One list, any type | GenericRecursiveCircularLinkedList&lt;Character> for a traffic light: R -> G -> Y -> (back to R) |
| How deep the calls go | there is no null to stop at: the base case is the last node of the lap |
| Good days and bad days | next turn, insert at either end, delete at the beginning: 1 step in every case |

- **[The story, step by step](docs/circular-linked-list-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `display` | Display: this node, then the rest of the lap, stopping at last. O(n) time and stack. |
| `count` | Count: 1 for last, otherwise 1 + the count of the rest of the lap. O(n) time and stack. |
| `insertAtBeginning` | Insertion at the beginning: between last and the old first node. O(1), no recursion. |
| `insertAtEnd` | Insertion at the end: insert at the beginning, then move last on. O(1), no recursion. |
| `insertAtPosition` | Insertion at position `pos`: find the node before it recursively, then two pointers. O(pos) time and stack. |
| `deleteAtBeginning` | Deletion at the beginning: last points past the first node. O(1). |
| `deleteAtEnd` | Deletion at the end: find the node before last recursively; it points to the first node and becomes last. O(n) time and stack. |
| `deleteByKey` | Deletion by key: find the node before the one holding `key`, recursively round one lap, then point it past. O(n) time and stack. |
| `search` | Search: the position of the first node holding `key` in one lap, or -1. O(n) time and stack. |
| `winnerPosition` | The counting-out game worked out without the list: the winner's position (from 0) among `n` players when every `k`-th leaves, by the recursive formula J(1) = 0, J(n) = (J(n - 1) + k) mod n. O(n) time and stack. |

The demo measures it, and prints:

```text
search, and delete by key, among 1,000: best 1, average 500.5, worst 1,000 comparisons
delete at the end: a whole lap to find the node before the last, O(n), every time
space: one node and one pointer for each element, O(n); and O(n) of call stack for each lap
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `display`

```java
/** Display: this node, then the rest of the lap, stopping at last. O(n) time and stack. */
public String display() {
    if (last == null) {
        return "(empty)";
    }
    StringBuilder s = new StringBuilder();
    display(last.next, s);
    return s.append("(back to ").append(last.next.data).append(')').toString();
}
```

From [GenericRecursiveCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgenericrecursive/GenericRecursiveCircularLinkedList.java).

### `count`

```java
/** Count: 1 for last, otherwise 1 + the count of the rest of the lap. O(n) time and stack. */
public int count() {
    return last == null ? 0 : count(last.next);
}
```

From [GenericRecursiveCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgenericrecursive/GenericRecursiveCircularLinkedList.java).

### `insertAtBeginning`

```java
/** Insertion at the beginning: between last and the old first node. O(1), no recursion. */
public void insertAtBeginning(T data) {
    Node<T> newNode = new Node<>(data);
    if (last == null) {
        newNode.next = newNode;
        last = newNode;
        steps.pointer(2);
        return;
    }
    newNode.next = last.next;
    last.next = newNode;
    steps.pointer(2);
}
```

From [GenericRecursiveCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgenericrecursive/GenericRecursiveCircularLinkedList.java).

### `insertAtEnd`

```java
/** Insertion at the end: insert at the beginning, then move last on. O(1), no recursion. */
public void insertAtEnd(T data) {
    insertAtBeginning(data);
    last = last.next;
    steps.pointer(1);
}
```

From [GenericRecursiveCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgenericrecursive/GenericRecursiveCircularLinkedList.java).

### `insertAtPosition`

```java
/**
 * Insertion at position {@code pos}: find the node before it recursively, then two pointers.
 * O(pos) time and stack.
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
    Node<T> prev = nodeAt(last.next, pos - 1);
    Node<T> newNode = new Node<>(data);
    newNode.next = prev.next;
    prev.next = newNode;
    steps.pointer(2);
    if (prev == last) {
        last = newNode;
        steps.pointer(1);
    }
}
```

From [GenericRecursiveCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgenericrecursive/GenericRecursiveCircularLinkedList.java).

### `deleteAtBeginning`

```java
/** Deletion at the beginning: last points past the first node. O(1). */
public T deleteAtBeginning() {
    if (last == null) {
        throw new IllegalStateException("underflow: the list is empty");
    }
    Node<T> first = last.next;
    if (first == last) {
        last = null;
    } else {
        last.next = first.next;
    }
    steps.pointer(1);
    return first.data;
}
```

From [GenericRecursiveCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgenericrecursive/GenericRecursiveCircularLinkedList.java).

### The functions they use

```java
/** The node {@code pos} places after {@code node}, not going past last. */
private Node<T> nodeAt(Node<T> node, int pos) {
    if (pos == 0) {
        return node;               // base case
    }
    if (node == last) {
        throw new IndexOutOfBoundsException("no such position in this list");
    }
    steps.enter();
    steps.step();
    Node<T> result = nodeAt(node.next, pos - 1);
    steps.exit();
    return result;
}
```

```java
/** The node whose next holds {@code key}, starting from {@code prev}, or null after one lap. */
private Node<T> beforeKey(Node<T> prev, T key) {
    steps.enter();
    steps.compare();
    Node<T> result;
    if (prev.next.data.equals(key)) {
        result = prev;             // base case: found
    } else if (prev.next == last) {
        result = null;             // base case: a whole lap, not found
    } else {
        result = beforeKey(prev.next, key);
    }
    steps.exit();
    return result;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/circularlinkedlistgenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveCircularLinkedList.java](src/main/java/com/jk/explore/circularlinkedlistgenericrecursive/GenericRecursiveCircularLinkedList.java) | A circular singly linked list of any element type whose walks are written recursively. |
| [GenericRecursiveCircularLinkedListDemo.java](src/main/java/com/jk/explore/circularlinkedlistgenericrecursive/GenericRecursiveCircularLinkedListDemo.java) | Follows a board game from the first turn to the last player left, round and round the table. |
| [Lines.java](src/main/java/com/jk/explore/circularlinkedlistgenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/circularlinkedlistgenericrecursive/Node.java) | A node of a circular linked list: the data it holds and a pointer to the next node. |
| [Player.java](src/main/java/com/jk/explore/circularlinkedlistgenericrecursive/Player.java) | Someone at the table: a type of our own, to show that the list holds any type of object. |
| [StepCounter.java](src/main/java/com/jk/explore/circularlinkedlistgenericrecursive/StepCounter.java) | Counts what a circular-linked-list operation costs: traversal steps (following one next pointer), comparisons (checking one node's data against a key), and pointer changes (setting one last or next pointer), and the deepest recursion reached: the most call-stack frames alive at once, which is the extra space a recursive operation uses. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/circularlinkedlistgenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveCircularLinkedListTest.java](src/test/java/com/jk/explore/circularlinkedlistgenericrecursive/GenericRecursiveCircularLinkedListTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-circular-linked-list-v1](../03-circular-linked-list-v1) | with loops, for one type of element |
| [03-circular-linked-list-v2](../03-circular-linked-list-v2) | recursively, for one type of element |
| [03-circular-linked-list-v3](../03-circular-linked-list-v3) | with loops, for any type of element |
| **03-circular-linked-list-v4** | recursively, for any type of element (this project) |

---

Linked lists. Before this: [Doubly Linked List](../../linked-lists/02-doubly-linked-list-v1) · Next: [Skip List](../../linked-lists/04-skip-list-v1) · [All projects](../../index.md)

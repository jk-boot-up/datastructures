# Circular Linked List, Explained

## In one sentence

A circular linked list points its last node back to its first and keeps only last, so both ends are one step away, turns need no special case, and traversals stop when they come back round rather than at null.

## The picture

![The last node points back to the first; the list keeps only last, and last.next is the first node](images/structure.png)

*The last node points back to the first; the list keeps only last, and last.next is the first node*

## The everyday idea

Picture friends sitting round a table playing a board game. When your turn ends, you pass the dice to your left. After the last person, the dice simply carry on to the first person again, because a circle has no last seat. A newcomer squeezes in between two players; someone who is out leaves their seat, and the person before them passes straight to the person after. Nobody ever has to say "we have reached the end, go back to the start".

## The story

### After the last player

![A straight list ends, but the game goes on](images/story-1-1.png)

**A straight list ends, but the game goes on** Four friends play a card game: Ann, Ben, Cat and Dan. After Dan, it is Ann's turn again. A straight list ends at Dan, with a pointer to nothing. So at every turn the program must ask whether the list is at its end, and jump back to the start.

What the demo printed:

```
Ann, Ben, Cat, Dan; and after Dan it is Ann's turn again
a straight list ends at Dan: every turn needs a check for null, and a jump back to the start
```

### Joining the two ends

![The last one points at the first](images/story-2-1.png)

**The last one points at the first** At a round table there is no end. So let the last node point back at the first. This is a circular linked list. There is no null in it anywhere. The list remembers the last node, because the first is just one step behind it. That way both ends are close at hand.

What the demo printed:

```
a table for one points back at itself: Ann -> (back to Ann)
Ann -> Ben -> Cat -> Dan -> (back to Ann)
```

### Taking turns

![Each turn moves one pointer](images/story-3-1.png)

**Each turn moves one pointer** Now a turn is only one step along the circle. Six turns are Ann, Ben, Cat, Dan, and then Ann and Ben again. Nothing special happens after Dan, and there is nothing to check.

What the demo printed:

```
six turns: Ann, Ben, Cat, Dan, Ann, Ben: 1 step each, and nothing special happens after Dan
```

### Eve joins

![One more chair at the end of the round](images/story-4-1.png)

**One more chair at the end of the round** Eve wants to play too, and will be the last of the round. Eve is placed between Dan, who was last, and Ann, who is first. Eve points at Ann, Dan points at Eve, and the list remembers Eve as its last node. That is three pointers, and nobody has to move.

What the demo printed:

```
insertAtEnd(Eve): 0 steps, 3 pointers set
```

### Fay joins, and Ann leaves

![Eve points past Ann](images/story-5-1.png)

**Eve points past Ann** Fay sits down between Ben and Cat, and Ann has to go home. Eve sits before Ann, so Eve now points at Ben. The circle is closed again. Finding somebody means asking one player after another, one round at most.

What the demo printed:

```
Fay sits down at position 2, and Ann leaves: 1 pointer changed
Ben -> Fay -> Cat -> Dan -> Eve -> (back to Ben)
search(Dan) = 3: that many turns to wait, 4 comparisons
search(Ann) = -1: one whole lap, 5 comparisons
```

### Every third one is out

![The winner is Dan](images/story-6-1.png)

**The winner is Dan** Here is an old counting game. Five players stand in a circle, and every third one is out, until a single one is left. With a circle this is very simple: go two steps on, take the next one out, and go on counting from there. Cat is out first, then Ann, Eve and Ben. Dan wins.

What the demo printed:

```
five players, and every third one is out: Ann -> Ben -> Cat -> Dan -> Eve -> (back to Ann)
out: Cat, Ann, Eve, Ben; winner Dan, after 8 steps round the table
```

### What is quick

![O(1) for a turn](images/story-7-1.png)

**O(1) for a turn** What does it cost? The next turn, a new player at either end, and taking the first one away are one step in every case: O of one. Only the last player is hard to take away. The whole circle must be walked to find the one before, which is O of n.

What the demo printed:

```
next turn, insert at either end, delete at the beginning: 1 step in every case
delete at the end: a whole lap to find the node before the last, O(n), every time
```

### What is slow

![O(n) to search](images/story-8-1.png)

**O(n) to search** Searching among one thousand players takes one step at best, five hundred on average, and a thousand at worst: O of n. The space is one pointer for each player. To sum up: when something goes round and round, let the data go round too. Computers use such circles to give each running program its turn.

What the demo printed:

```
search, and delete by key, among 1,000: best 1, average 500.5, worst 1,000 comparisons
space: one node and one pointer for each element, O(n)
already in Java: nothing circular in java.util; games usually keep an index and use % size
```

## The operations in code

### Insertion at the beginning

```java
/**
 * Insertion at the beginning: the new node goes between last and the old first node. O(1).
 * In an empty list, the new node points to itself and becomes last.
 */
public void insertAtBeginning(String data) {
    Node newNode = new Node(data);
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

The new node goes between `last` and the old first node: it points to `last.next`, and `last` points to it. An empty list is the special case: the new node points to itself and becomes `last`.

### Insertion at the end

```java
/** Insertion at the end: insert at the beginning, then move last on to the new node. O(1). */
public void insertAtEnd(String data) {
    insertAtBeginning(data);
    last = last.next;               // the new node, now after last, becomes last
    steps.pointer(1);
}
```

The textbook trick: in a circle, the beginning and the end are the same place. Insert at the beginning, then move `last` on one node, and the new node is last instead of first. O(1).

### Display

```java
/** Display: from the first node round to the last, then back to the first. O(n). */
public String display() {
    if (last == null) {
        return "(empty)";
    }
    StringBuilder s = new StringBuilder();
    Node current = last.next;
    do {
        s.append(current.data).append(" -> ");
        current = current.next;
        steps.step();
    } while (current != last.next);     // stop when back at the first node
    return s.append("(back to ").append(last.next.data).append(')').toString();
}
```

There is no `null` to stop at, so the traversal is a do-while that starts at `last.next` and stops when it comes back to it. The body runs before the check, so a list of one node is displayed once.

### Deletion at the end

```java
/**
 * Deletion at the end: walk round to the node before last, point it at the first node, and make
 * it last. O(n): the node before last can only be found by walking.
 *
 * @throws IllegalStateException "underflow" when the list is empty
 */
public String deleteAtEnd() {
    if (last == null) {
        throw new IllegalStateException("underflow: the list is empty");
    }
    String data = last.data;
    if (last.next == last) {
        last = null;
        steps.pointer(1);
        return data;
    }
    Node prev = last.next;
    while (prev.next != last) {
        prev = prev.next;
        steps.step();
    }
    prev.next = last.next;
    last = prev;
    steps.pointer(2);
    return data;
}
```

The one end operation that is not O(1): the node before `last` must point to the first node and become `last`, and in a singly linked circle it can only be found by walking round.

### The counting-out game

```java
/**
 * The counting-out game: starting from the first node, count {@code k} players round the
 * circle and delete the k-th, again and again, until one is left. Returns the players in the
 * order they left, then the winner.
 */
public String countOut(int k) {
    StringBuilder out = new StringBuilder();
    Node prev = last;
    while (last != null && last.next != last) {
        for (int i = 1; i < k; i++) {
            prev = prev.next;
            steps.step();
        }
        Node gone = prev.next;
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

`prev` counts k - 1 steps round the circle; the node after it is out, and `prev.next = gone.next` removes it. The circle never ends, so counting simply carries on past the last player.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space | Steps, counted on the example |
| --- | --- | --- | --- | --- |
| Display / count | do-while from last.next until back at last.next | O(n) / O(n) / O(n) | O(1) | 4 steps for 4 players |
| Next turn | current = current.next, always, with no special case | O(1) / O(1) / O(1) | O(1) | 6 turns in 6 steps |
| Insert at beginning | newNode.next = last.next; last.next = newNode | O(1) / O(1) / O(1) | O(1) | 0 steps, 2 pointer changes |
| Insert at end | Insert at the beginning, then last = the new node | O(1) / O(1) / O(1) | O(1) | 0 steps, 3 pointer changes |
| Insert at position | Walk to the node before, then 2 pointers | O(1) at 0 / O(n) / O(n) | O(1) | 2 steps, 2 pointer changes |
| Delete at beginning | last.next = last.next.next | O(1) / O(1) / O(1) | O(1) | 1 pointer change |
| Delete at end | Walk round to the node before last; it points to the first and becomes last | O(n) / O(n) / O(n) | O(1) | 4 steps on 6 nodes |
| Delete by key / search | Go round once with prev and current | O(1) / O(n) / O(n) | O(1) | 4 comparisons, 1 pointer change |
| Counting out (k) | Count k round the circle, unlink, repeat until one is left | O(n k) / O(n k) / O(n k) | O(1) | 8 steps, 4 pointer changes for 5 players, k = 3 |

## Compared with related structures

How a circular linked list compares with its neighbours (n nodes):

| Operation | Circular list (last pointer) | Singly list (head only) | Doubly list (head, tail) |
| --- | --- | --- | --- |
| Insert at the beginning | O(1) | O(1) | O(1) |
| Insert at the end | O(1) | O(n) | O(1) |
| Delete at the beginning | O(1) | O(1) | O(1) |
| Delete at the end | O(n) | O(n) | O(1) |
| Next after the last node | the first node | null | null |
| Loop end condition | back at the start (do-while) | null | null |
| Pointers per node | 1 | 1 | 2 |

## The verdict

Use a circular list for anything that goes round: turns, round-robin scheduling, a looping playlist. When there is a real beginning and end, a straight list is clearer; when deletion at the end matters, a doubly linked circle.

## How to recognise it in code you did not write

- A list class holding only `last`, with `last.next` used as the first node.
- `do { ...; current = current.next; } while (current != last.next);`.
- `newNode.next = newNode` for a list of one.

## Where you have already met this

- Players taking turns, a carousel, the hands of a clock.
- Operating systems giving each program a turn of the processor (round-robin scheduling).
- `java.util.ArrayDeque` and circular buffers use the same wrap-around idea on an array.

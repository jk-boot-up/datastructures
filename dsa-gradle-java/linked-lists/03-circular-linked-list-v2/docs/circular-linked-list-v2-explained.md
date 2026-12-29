# Circular Linked List (Recursive), Explained

## In one sentence

A recursive circular linked list stops each recursion at last, the end of one lap, because a circle has no null; it works at both ends without recursion and finds the counting-out winner by the formula J(n) = (J(n - 1) + k) mod n.

## The picture

![count(Ann) waits for count(Ben) ... count(Dan) is 1: Dan is last, the lap is over](images/structure.png)

*count(Ann) waits for count(Ben) ... count(Dan) is 1: Dan is last, the lap is over*

## The everyday idea

Picture the players round the table, and the dealer wants to know how many are playing. The dealer asks the player on the left, "how many from you round to me?", and waits. Each player asks the next and waits. The player just before the dealer, the last one, answers "one: just me", and does not ask further: that is the base case. If the players waited for someone with nobody to their left, the question would go round for ever.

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
search(Dan) = 3: that many turns to wait, 4 comparisons, depth 4
search(Ann) = -1: one whole lap, 5 comparisons
```

### Every third one is out

![The fourth player wins](images/story-6-1.png)

**The fourth player wins** Here is an old counting game. Five players stand in a circle, and every third one is out, until a single one is left. Who is it? A function that calls itself can answer without any list. With one player, it is the one in place zero. With one player more, the winner is three places further round the circle. Five calls, and the answer is place three. Counted from zero, that is the fourth player.

What the demo printed:

```
five players, and every third one is out: who is left?
one player: position 0 wins; n players: (the winner among n - 1, plus 3) mod n
winnerPosition(5, 3) = 3, the fourth player, in 5 calls and without a list
```

### Where does it stop?

![One waiting call for each player](images/story-7-1.png)

**One waiting call for each player** A function that walks round the table by calling itself has a problem: there is no null to stop at. So it stops when it has reached the last node of the round. Without that check it would go round for ever. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped.

What the demo printed:

```
there is no null to stop at: the base case is the last node of the lap
counting a table of 1,000,000: StackOverflowError, one waiting call for each node
```

### What is quick

![O(1) for a turn](images/story-8-1.png)

**O(1) for a turn** What does it cost? The next turn, a new player at either end, and taking the first one away are one step in every case: O of one. Only the last player is hard to take away. The whole circle must be walked to find the one before, which is O of n.

What the demo printed:

```
next turn, insert at either end, delete at the beginning: 1 step in every case
delete at the end: a whole lap to find the node before the last, O(n), every time
```

### What is slow

![O(n) to search](images/story-9-1.png)

**O(n) to search** Searching among one thousand players takes one step at best, five hundred on average, and a thousand at worst: O of n. The space is one pointer for each player. The recursive walks also need one waiting call for each player. To sum up: when something goes round and round, let the data go round too. Computers use such circles to give each running program its turn.

What the demo printed:

```
search, and delete by key, among 1,000: best 1, average 500.5, worst 1,000 comparisons
space: one node and one pointer for each element, O(n); and O(n) of call stack for each lap
already in Java: nothing circular in java.util; games usually keep an index and use % size
```

## The operations in code

### Count

```java
/** Count: 1 for last, otherwise 1 + the count of the rest of the lap. O(n) time and stack. */
public int count() {
    return last == null ? 0 : count(last.next);
}

private int count(Node node) {
    steps.enter();
    steps.step();
    int c = node == last ? 1 : 1 + count(node.next);
    steps.exit();
    return c;
}
```

`count(last)` is 1: the end of the lap. Every other node counts 1 plus the rest of the lap. Writing `if (node == null)` instead would never be true, and the recursion would go round until the call stack overflowed.

### Search

```java
/** Search: the position of the first node holding {@code key} in one lap, or -1. O(n) time and stack. */
public int search(String key) {
    return last == null ? -1 : search(last.next, key, 0);
}

private int search(Node node, String key, int pos) {
    steps.enter();
    steps.compare();
    int result;
    if (node.data.equals(key)) {
        result = pos;
    } else if (node == last) {
        result = -1;               // base case: the lap is over
    } else {
        result = search(node.next, key, pos + 1);
    }
    steps.exit();
    return result;
}
```

Two base cases: a match, and reaching `last` without one. The lap is searched once.

### Deletion at the end

```java
/**
 * Deletion at the end: find the node before last recursively; it points to the first node and
 * becomes last. O(n) time and stack.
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
    Node prev = nodeBeforeLast(last.next);
    prev.next = last.next;
    last = prev;
    steps.pointer(2);
    return data;
}

private Node nodeBeforeLast(Node node) {
    if (node.next == last) {
        return node;               // base case: the next node is last
    }
    steps.enter();
    steps.step();
    Node result = nodeBeforeLast(node.next);
    steps.exit();
    return result;
}
```

`nodeBeforeLast` recurses until the next node is `last`. That node points to the first node and becomes the new `last`: O(n), because a singly linked circle cannot step back.

### The Josephus formula

```java
/**
 * The counting-out game worked out without the list: the winner's position (from 0) among
 * {@code n} players when every {@code k}-th leaves, by the recursive formula
 * J(1) = 0, J(n) = (J(n - 1) + k) mod n. O(n) time and stack.
 */
public int winnerPosition(int n, int k) {
    steps.enter();
    int result = n == 1 ? 0 : (winnerPosition(n - 1, k) + k) % n;
    steps.exit();
    return result;
}
```

With one player, the winner is at position 0. With n players, the first to leave is at position k - 1; the game then continues with n - 1 players starting just after, so the winner is J(n - 1) positions further on, wrapped round with mod n. No list is needed, and the recursion is n deep.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space (call stack) | Same operation as a loop | Steps, counted on the example |
| --- | --- | --- | --- | --- | --- |
| Display / count | This node, then the rest of the lap; stop at last | O(n) / O(n) / O(n) | O(n) | O(1) | depth 4 for 4 players |
| Insert at beginning / end, delete at beginning | Through last and last.next; no recursion | O(1) / O(1) / O(1) | O(1) | O(1) | depth 0 |
| Insert at position | Find the node before recursively, then 2 pointers | O(1) at 0 / O(n) / O(n) | O(pos) | O(1) | depth 2 |
| Delete at end | Find the node before last recursively; it becomes last | O(n) / O(n) / O(n) | O(n) | O(1) | depth 4 |
| Delete by key / search | Recurse round one lap; stop at a match or at last | O(1) / O(n) / O(n) | O(n) | O(1) | 5 comparisons, depth 5 |
| Counting-out winner (formula) | J(n) = (J(n - 1) + k) mod n, J(1) = 0 | O(n) / O(n) / O(n) | O(n) | O(1) as a loop | depth 5 for 5 players, 41 for 41 |

## Compared with related structures

The recursive circular list against the loop version and the recursive singly list (n nodes):

| Property | Recursive circular list | Circular list (loops) | Recursive singly list |
| --- | --- | --- | --- |
| Base case of a walk | reaching last | do-while back at the start | null |
| Insert at both ends | O(1), no recursion | O(1) | O(1) at the beginning, O(n) at the end |
| Delete at the end | O(n) time and stack | O(n) time, O(1) space | O(n) time and stack |
| Search, display, count | O(n) time and stack | O(n) time, O(1) space | O(n) time and stack |
| A million nodes | StackOverflowError | fine | StackOverflowError |

## The verdict

Use it to learn how to choose a base case; in real code, go round with do-while loops.

## How to recognise it in code you did not write

- `if (node == last) return ...;` in a recursive method on a circular list.
- `(winner(n - 1, k) + k) % n`.

## Where you have already met this

- `circular-linked-list-v1`: the same structure with do-while loops.
- The Josephus problem, from recreational mathematics.

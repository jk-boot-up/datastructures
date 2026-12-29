# Singly Linked List (Generic, Recursive), Explained

## In one sentence

The generic recursive singly linked list matches Node<T> data with equals and walks by calling itself on node.next, so it holds any type, keeps the loop version's time, and uses a frame per node visited.

## The picture

![search(new Clue("the red gate", 60)): each call asks equals, then passes the rest on](images/structure.png)

*search(new Clue("the red gate", 60)): each call asks equals, then passes the rest on*

## The everyday idea

Picture the line of finders from the recursive list, one per clue, but now each holds a card that could be anything: a place, a number, a photograph. You hand the first finder a card and ask where the matching one is. They compare their card with yours; if it does not match, they pass the question to the next finder and wait. Each finder only needs to know how to compare two cards of that kind.

## The story

### A treasure hunt

![In an array, every clue moves](images/story-1-1.png)

**In an array, every clue moves** Somebody prepares a treasure hunt. The clues are hidden at the oak, at the bridge and in the barn. The route is written down in an array, and then a new first clue is wanted. All three clues have to move one place. With a thousand clues, all one thousand would move, for a single new one.

What the demo printed:

```
the clues are at the oak, the bridge and the barn, in that order
in an array, a new first clue shifts all 3; in a route of 1,000 clues, all 1,000
```

### Each clue points at the next

![The nodes may lie anywhere in memory](images/story-2-1.png)

**The nodes may lie anywhere in memory** In a real treasure hunt it is much easier. Each clue only says where the next one is. A linked list works in the same way. Each element is a node, which holds a value and a pointer to the next node. The last one points at nothing, which is called null. The list itself only remembers the first node, the head. Here each clue also holds how far it is to walk.

What the demo printed:

```
head -> oak (40 m) -> bridge (120 m) -> barn (75 m) -> null
the list itself keeps only the first pointer, head, to oak (40 m)
count() = 3: 3 steps, depth 3: one node, plus the count of the rest
```

### Walking along the list

![Count = 3](images/story-3-1.png)

**Count = 3** How many clues are there? This is written with a function that calls itself. The number of clues from here is one, plus the number of clues from the next node on. When there is no next node, the answer is zero, and the waiting calls add up their ones.

What the demo printed:

```
count() = 3: 3 steps, depth 3: one node, plus the count of the rest
```

### A new first clue

![Two pointers, and nothing moves](images/story-4-1.png)

**Two pointers, and nothing moves** Now the gate becomes the first clue. The gate points at the oak, and the head points at the gate. Two pointers are set, and nothing moves. It would be just as quick in a list of a million clues.

What the demo printed:

```
insertAtBeginning(gate): 2 pointers set, 0 steps, nothing shifted
```

### A clue in between

![Walk there, then set two pointers](images/story-5-1.png)

**Walk there, then set two pointers** The well goes in between the oak and the bridge. First we walk to the oak. Then the well points at the bridge, and the oak points at the well. The change itself is quick again. What takes time is the walk to the right place.

What the demo printed:

```
insertAtPosition(2, well): steps along 2, then 2 pointers set
```

### Where is the barn?

![Five nodes looked at](images/story-6-1.png)

**Five nodes looked at** To find the barn, we start at the head and look at one node after another. It is the fifth. If a place is not in the list at all, we only know it after every node has been looked at.

What the demo printed:

```
search(barn) = 4: 5 comparisons, depth 5
search(pond) = -1: 5 comparisons, every node
```

### A clue is taken away

![The well points past the bridge](images/story-7-1.png)

**The well points past the bridge** The bridge is closed, so its clue must go. The well simply points past it, at the barn. The bridge is not on the route any more, and its memory is given back. To take the first clue away, the head moves on. The last one is harder: we must walk to the node before it, because a node does not know who points at it.

What the demo printed:

```
deleteByKey(bridge): the well now points past it, 1 pointer changed
deleteAtBeginning() = gate (10 m): 0 steps
deleteAtEnd() = barn (75 m): 2 steps to reach the node before it
[oak (40 m) -> well (60 m) -> null]
```

### The hunt in reverse

![Every pointer is turned round](images/story-8-1.png)

**Every pointer is turned round** Next year the hunt runs the other way. No node moves. We walk along the list once, and turn each pointer round, so that it points at the node before. At the end, the old last node is the new head.

What the demo printed:

```
every pointer turned round: [barn (75 m) -> well (60 m) -> oak (40 m) -> null]
```

### How deep the calls go

![One waiting call for each node](images/story-9-1.png)

**One waiting call for each node** A function that calls itself for each node is short and easy to read. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped. A loop needs one pointer, however long the list is. So real programs walk long lists with loops.

What the demo printed:

```
counting a list of 1,000,000: StackOverflowError, one waiting call for each node
a loop needs one pointer for any length, so long lists are walked with loops
```

### One list, any type

![The same list, now with numbers](images/story-10-1.png)

**The same list, now with numbers** The list never looks into the values, except to compare them. So the same list can hold clues with a name and a distance, or plain numbers. In Java, the type is written in angle brackets, and the compiler refuses to put anything else in.

What the demo printed:

```
GenericRecursiveSinglyLinkedList<Integer> for the distances: [10 -> 60 -> 75 -> null]
adding a String to it does not compile; search and deleteByKey call equals
```

### Fast at the front

![O(1) at the front, O(n) at the end](images/story-11-1.png)

**O(1) at the front, O(n) at the end** What does it all cost? Adding or taking away at the front is one step, in the best, the average and the worst case. That is O of one. At the end, the whole list must be walked every time, which is O of n.

What the demo printed:

```
insert or delete at the beginning: 1 step in the best, average and worst case
insert or delete at the end: the whole walk, O(n), every time
```

### Slow to search

![O(n) to search](images/story-12-1.png)

**O(n) to search** Searching among one thousand nodes takes one step at best, about five hundred on average, and a thousand at worst: O of n. For space, each element needs one more pointer. The functions that call themselves also need one waiting call for each node. To sum up: a linked list is quick to change, and slow to look things up in. An array is the other way round.

What the demo printed:

```
search among 1,000: best 1, average 500.5, worst 1,000 comparisons
space: one node and one pointer for each element, O(n); and O(n) of call stack for each walk
already in Java: java.util.LinkedList, which links both ways
```

## The operations in code

### Search with equals

```java
/** Search: -1 in the empty list, pos if this node holds the key, otherwise search the rest. O(n). */
public int search(T key) {
    return search(head, key, 0);
}

private int search(Node<T> node, T key, int pos) {
    if (node == null) {
        return -1;                 // base case: not found
    }
    steps.enter();
    steps.compare();
    int result = node.data.equals(key) ? pos : search(node.next, key, pos + 1);
    steps.exit();
    return result;
}
```

Two base cases: the empty list (-1) and a match found with `equals`. Otherwise search the rest with position + 1. A separately made `Clue` with the same fields matches.

### Deletion by key

```java
/**
 * Deletion by key: if this node holds the key, the list becomes the rest; otherwise delete from
 * the rest. O(n) time and stack.
 *
 * @return true if a node was deleted
 */
public boolean deleteByKey(T key) {
    boolean[] found = new boolean[1];
    head = deleteByKey(head, key, found);
    return found[0];
}

private Node<T> deleteByKey(Node<T> node, T key, boolean[] found) {
    if (node == null) {            // base case: not found
        return null;
    }
    steps.enter();
    steps.compare();
    Node<T> result;
    if (node.data.equals(key)) {   // base case: skip this node
        found[0] = true;
        steps.pointer();
        result = node.next;
    } else {
        node.next = deleteByKey(node.next, key, found);
        result = node;
    }
    steps.exit();
    return result;
}
```

The call whose node matches returns `node.next` in its place; the caller stores it in its own `next`, and the node is skipped. No `prev` pointer is needed.

### Insertion at the end

```java
/** Insertion at the end: the end of the empty list is a new node; otherwise insert into the rest. O(n). */
public void insertAtEnd(T data) {
    head = insertAtEnd(head, data);
}

private Node<T> insertAtEnd(Node<T> node, T data) {
    if (node == null) {            // base case: reached the end
        steps.pointer();
        return new Node<>(data, null);
    }
    steps.enter();
    steps.step();
    node.next = insertAtEnd(node.next, data);
    steps.exit();
    return node;
}
```

The empty list at the end is replaced by `new Node<>(data, null)`. Each call stores the result in `node.next` and returns `node`.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space (call stack) | Same operation as a loop | Steps, counted on the example |
| --- | --- | --- | --- | --- | --- |
| Display / display in reverse / count | This node and the rest, recursively | O(n) / O(n) / O(n) | O(n) | O(1) | depth 6 for 6 nodes |
| Insert / delete at beginning | Change head; no recursion | O(1) / O(1) / O(1) | O(1) | O(1) | 2 and 1 pointer changes |
| Insert at end / at position | Recurse to the empty list (or position 0 of the rest), return the new node | O(n) / O(n) / O(n) | O(n), O(pos) | O(1) | depth 6; depth 1 for position 1 |
| Delete at end | The last node is replaced by null | O(n) / O(n) / O(n) | O(n) | O(1) | depth 6 on 7 nodes |
| Delete by key | The matching call returns node.next (equals) | O(1) / O(n) / O(n) | O(n) | O(1) | 4 equals calls, depth 4 |
| Search / get | equals here, or search the rest | O(1) / O(n) / O(n) | O(n) | O(1) | 3 equals calls, depth 3 |
| Reverse | Reverse the rest, hang this node on its end | O(n) / O(n) / O(n) | O(n) | O(1) | depth 5 on 6 nodes |

## Compared with related structures

The four singly-linked-list projects side by side (n nodes):

| Property | Generic, recursive (this) | Generic, loops | String, recursive | String, loops |
| --- | --- | --- | --- | --- |
| Element types | any T | any T | String | String |
| Insert / delete at the beginning | O(1) | O(1) | O(1) | O(1) |
| Walks (search, count, at end) | O(n) time and stack | O(n) time, O(1) space | O(n) time and stack | O(n) time, O(1) space |
| Matching | equals | equals | equals | equals |
| A million nodes | StackOverflowError | fine | StackOverflowError | fine |

## The verdict

The bridge to generic recursive trees; for long lists in real code, use loops.

## How to recognise it in code you did not write

- `private int search(Node<T> node, T key, int pos)` calling `search(node.next, key, pos + 1)`.
- `node.data.equals(key)` inside a recursive method.

## Where you have already met this

- `singly-linked-list-v3` and `singly-linked-list-v2`.
- Generic recursive methods such as `<T> int count(Node<T> node)` in textbooks.

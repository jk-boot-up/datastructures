# Singly Linked List, Explained

## In one sentence

A singly linked list is a chain of nodes, each holding data and a next pointer, reached from a head pointer: insertion and deletion change one or two pointers and move no data, but reaching position i takes i steps.

## The picture

![each node holds its data and a next pointer; head points to the first node; the last next is null](images/structure.png)

*each node holds its data and a next pointer; head points to the first node; the last next is null*

## The everyday idea

Think of a treasure hunt. The first clue is handed to you. It says: the next clue is under the oak tree. Under the oak tree, a clue says: the next one is in the old well. Nobody gives you a map of every clue; each one only knows where the next is. To add a clue, you rewrite just one clue to point at the new spot, and the new clue points on to where that one used to lead. To reach the sixth clue, though, you have to walk the whole trail from the start.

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

**The nodes may lie anywhere in memory** In a real treasure hunt it is much easier. Each clue only says where the next one is. A linked list works in the same way. Each element is a node, which holds a value and a pointer to the next node. The last one points at nothing, which is called null. The list itself only remembers the first node, the head.

What the demo printed:

```
head -> oak -> bridge -> barn -> null
the list itself keeps only the first pointer, head, to oak
count() = 3: 3 steps along the next pointers
```

### Walking along the list

![Count = 3](images/story-3-1.png)

**Count = 3** How many clues are there? The only way to know is to walk. Start at the head, follow the pointer to the next node, and count, until the pointer is null. There is no way to jump into the middle.

What the demo printed:

```
count() = 3: 3 steps along the next pointers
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
insertAtPosition(2, well): steps along 1, then 2 pointers set
```

### Where is the barn?

![Five nodes looked at](images/story-6-1.png)

**Five nodes looked at** To find the barn, we start at the head and look at one node after another. It is the fifth. If a place is not in the list at all, we only know it after every node has been looked at.

What the demo printed:

```
search(barn) = 4: 5 comparisons
search(pond) = -1: 5 comparisons, every node
```

### A clue is taken away

![The well points past the bridge](images/story-7-1.png)

**The well points past the bridge** The bridge is closed, so its clue must go. The well simply points past it, at the barn. The bridge is not on the route any more, and its memory is given back. To take the first clue away, the head moves on. The last one is harder: we must walk to the node before it, because a node does not know who points at it.

What the demo printed:

```
deleteByKey(bridge): the well now points past it, 1 pointer changed
deleteAtBeginning() = gate: 0 steps
deleteAtEnd() = barn: 1 steps to reach the node before it
[oak -> well -> null]
```

### The hunt in reverse

![Every pointer is turned round](images/story-8-1.png)

**Every pointer is turned round** Next year the hunt runs the other way. No node moves. We walk along the list once, and turn each pointer round, so that it points at the node before. At the end, the old last node is the new head.

What the demo printed:

```
every pointer turned round: [barn -> well -> oak -> null]
```

### Fast at the front

![O(1) at the front, O(n) at the end](images/story-9-1.png)

**O(1) at the front, O(n) at the end** What does it all cost? Adding or taking away at the front is one step, in the best, the average and the worst case. That is O of one. At the end, the whole list must be walked every time, which is O of n.

What the demo printed:

```
insert or delete at the beginning: 1 step in the best, average and worst case
insert or delete at the end: the whole walk, O(n), every time
```

### Slow to search

![O(n) to search](images/story-10-1.png)

**O(n) to search** Searching among one thousand nodes takes one step at best, about five hundred on average, and a thousand at worst: O of n. For space, each element needs one more pointer. To sum up: a linked list is quick to change, and slow to look things up in. An array is the other way round.

What the demo printed:

```
search among 1,000: best 1, average 500.5, worst 1,000 comparisons
space: one node and one pointer for each element, O(n); a walk needs O(1) more
already in Java: java.util.LinkedList, which links both ways
```

## The operations in code

### Insertion at the beginning

```java
/** Insertion at the beginning: the new node points to the old head, then becomes the head. O(1). */
public void insertAtBeginning(String data) {
    Node newNode = new Node(data, null);
    newNode.next = head;
    steps.pointer();
    head = newNode;
    steps.pointer();
}
```

Two pointer changes: the new node points to the old head, then the head points to the new node. No traversal, so O(1) however long the list is. On an empty list `head` is `null`, and the same two lines still work.

### Insertion at the end

```java
/** Insertion at the end: traverse to the last node, then link the new node after it. O(n). */
public void insertAtEnd(String data) {
    Node newNode = new Node(data, null);
    if (head == null) {
        head = newNode;
        steps.pointer();
        return;
    }
    Node current = head;
    while (current.next != null) {
        current = current.next;
        steps.step();
    }
    current.next = newNode;
    steps.pointer();
}
```

With only a head pointer, the last node must be found by walking: `while (current.next != null) current = current.next;`. That is O(n). Keeping a `tail` pointer makes it O(1); exercise two adds one.

### Insertion at a position

```java
/**
 * Insertion at position {@code pos} (0 = before the head): traverse to the node before the
 * position, {@code prev}, then change two pointers in this order: the new node points to the
 * rest of the list, then {@code prev} points to the new node. O(pos).
 *
 * @throws IndexOutOfBoundsException when pos is negative or past the end of the list
 */
public void insertAtPosition(int pos, String data) {
    if (pos == 0) {
        insertAtBeginning(data);
        return;
    }
    Node prev = nodeBefore(pos);
    Node newNode = new Node(data, null);
    newNode.next = prev.next;   // 1: the new node points to the rest of the list
    steps.pointer();
    prev.next = newNode;        // 2: only now does the list point to the new node
    steps.pointer();
}
```

Walk to `prev`, the node before the position. Then the order of the two pointer changes matters: first the new node points to the rest (`newNode.next = prev.next`), and only then does `prev` point to the new node. The other order loses the rest of the list, as the demo shows.

### Deletion by key

```java
/**
 * Deletion by key: the first node holding {@code key}. Keeps a {@code prev} pointer one node
 * behind {@code current}, because the node before the deleted one must be changed. O(n).
 *
 * @return true if a node was deleted
 */
public boolean deleteByKey(String key) {
    Node prev = null;
    Node current = head;
    while (current != null) {
        steps.compare();
        if (current.data.equals(key)) {
            if (prev == null) {
                head = current.next;      // deleting the head
            } else {
                prev.next = current.next; // point past the deleted node
            }
            steps.pointer();
            return true;
        }
        prev = current;
        current = current.next;
        steps.step();
    }
    return false;
}
```

`prev` follows one node behind `current`. When `current` holds the key, `prev.next = current.next` points past it, and the node is no longer reachable. Deleting the head is the special case: `head = current.next`.

### Reversal

```java
/**
 * Reverses the list in place with three pointers, prev, current and next: each node's next is
 * turned to point backwards. One pointer change per node, O(n) time, O(1) extra space.
 */
public void reverse() {
    Node prev = null;
    Node current = head;
    while (current != null) {
        Node next = current.next;   // save the rest before changing the pointer
        current.next = prev;
        steps.pointer();
        prev = current;
        current = next;
    }
    head = prev;
    steps.pointer();
}
```

The classic three-pointer loop. `next` saves the rest of the list before `current.next` is turned to point backwards at `prev`; then all three move one node on. At the end, `prev` is the old last node, which becomes the head.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space | Steps, counted on the example |
| --- | --- | --- | --- | --- |
| Display (traverse) | Follow next pointers from head to null | O(n) / O(n) / O(n) | O(1) | 6 steps for 6 clues |
| Count | Traverse and count the nodes (only head is stored) | O(n) / O(n) / O(n) | O(1) | 6 steps |
| Insert at beginning | newNode.next = head; head = newNode | O(1) / O(1) / O(1) | O(1) | 2 pointer changes, whatever the length |
| Insert at end | Walk to the last node, link the new node after it | O(n) / O(n) / O(n) | O(1) | 999 steps on 1,000 nodes; O(1) with a tail pointer |
| Insert at position | Walk to prev, then newNode.next = prev.next; prev.next = newNode | O(1) at 0 / O(n) / O(n) | O(1) | 2 pointer changes, 0 data moved |
| Delete at beginning | head = head.next | O(1) / O(1) / O(1) | O(1) | 1 pointer change |
| Delete at end | Walk to the second-to-last node, set its next to null | O(n) / O(n) / O(n) | O(1) | 4 steps on 6 nodes |
| Delete at position / by key | Walk with prev and current, then prev.next = current.next | O(1) at the head / O(n) / O(n) | O(1) | 5 comparisons, 1 pointer change |
| Search | Compare each node's data with the key | O(1) / O(n) / O(n) | O(1) | 5 comparisons to find position 4 |
| Get at position | Follow pos next pointers from head | O(1) / O(n) / O(n) | O(1) | 3 steps for position 3; 999 for 999 |
| Reverse | prev, current, next: turn each next pointer around | O(n) / O(n) / O(n) | O(1) | 6 next pointers and head: 7 changes |

## Compared with related structures

How a singly linked list compares with the structures it is usually weighed against (n nodes):

| Operation | Singly linked list | Doubly linked list | Dynamic array |
| --- | --- | --- | --- |
| Access position i | O(n) | O(n) | O(1) |
| Insert / delete at the beginning | O(1) | O(1) | O(n) shifts |
| Insert at the end | O(n), or O(1) with a tail pointer | O(1) with a tail pointer | O(1) amortised |
| Delete at the end | O(n): needs the second-to-last node | O(1): tail.prev | O(1) |
| Insert / delete in the middle, once reached | O(1) | O(1) | O(n) shifts |
| Search | O(n) | O(n) | O(n); O(log n) if sorted |
| Walk backwards | not possible | yes | yes |
| Extra memory per element | one next pointer and an object header | two pointers and a header | spare capacity |

## The verdict

Use a singly linked list when you insert and delete mostly at the beginning, as in a stack, or once you are already at the right node. For reading by position, use an array; for deleting at the end or walking backwards, a doubly linked list.

## How to recognise it in code you did not write

- A `Node` class with `data` and `next`, and a list class holding only `head`.
- `while (current != null) { ...; current = current.next; }`.
- `newNode.next = prev.next; prev.next = newNode;` and `prev.next = current.next;`.

## Where you have already met this

- A treasure hunt, a chain of emails replying to each other, a train of carriages.
- `java.util.LinkedList` is a linked list that links both ways.
- Every Java object reference is a pointer of this kind; a linked list is just objects pointing at objects.

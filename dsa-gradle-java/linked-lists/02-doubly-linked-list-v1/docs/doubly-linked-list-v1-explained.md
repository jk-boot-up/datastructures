# Doubly Linked List, Explained

## In one sentence

A doubly linked list gives every node prev and next pointers and keeps head and tail, so it walks both ways and inserts and deletes at either end, or at a node already reached, in O(1), at the price of a second pointer per node.

## The picture

![every node has a prev and a next pointer; the list keeps head and tail](images/structure.png)

*every node has a prev and a next pointer; the list keeps head and tail*

## The everyday idea

Think of a train. Every carriage is coupled to the one in front and the one behind. A guard in any carriage can step forwards or backwards one carriage at a time. To take a carriage out of the middle, you uncouple it from both neighbours and couple those neighbours to each other: two couplings, and the rest of the train does not move. To add one, there are four couplings to make, and forgetting one leaves a carriage that can be reached from one direction but not the other.

## The story

### Only forwards

![How do we go back?](images/story-1-1.png)

**How do we go back?** A photo viewer shows an album, one picture after another. If each photo only points at the next one, the next button is easy. But the previous button is not. The viewer would have to start again at the first photo, and walk until it stands one before the photo on the screen.

What the demo printed:

```
beach, harbour, blurry, sunset: next is one step
with next pointers only, previous means walking again from the first photo
```

### A pointer each way

![Next and previous: one step each](images/story-2-1.png)

**Next and previous: one step each** So each photo gets a second pointer, to the one before it. This is a doubly linked list. The list also remembers both ends: the head is the first photo, and the tail is the last. Now next is one step, and previous is one step too. The whole album can be shown from either end.

What the demo printed:

```
head -> beach <-> harbour <-> blurry <-> sunset <- tail
showing beach; next is harbour; previous is beach again: 1 step each
from the last photo back: tail -> sunset <-> blurry <-> harbour <-> beach <- head
```

### The bad photo goes

![The two neighbours point at each other](images/story-3-1.png)

**The two neighbours point at each other** One photo is blurry, and it is deleted. Harbour and sunset are its neighbours, and now they point at each other. Because the blurry photo knows both of them, nobody has to search for the one before it.

What the demo printed:

```
deleteByKey(blurry): 3 comparisons, then 2 pointers changed: harbour and sunset now point at each other
```

### Taking the last one

![One step at the end too](images/story-4-1.png)

**One step at the end too** The last photo is taken away as well. In a list with one pointer, that means walking along the whole album. Here, the tail knows the photo before it, and it is done in one step.

What the demo printed:

```
deleteAtEnd() = sunset: 0 steps, because tail knows the node before it
```

### Photos added anywhere

![Four pointers for one photo in the middle](images/story-5-1.png)

**Four pointers for one photo in the middle** A photo of the airport goes in front, and lunch goes in between. For a new photo in the middle, four pointers are set: two in the new photo, and one in each neighbour. That is the price of the second pointer. There is a little more to keep in order at each change.

What the demo printed:

```
insertAtPosition(2, lunch): 4 pointers set, two of them in the neighbours
search(lunch) = 2, search(blurry) = -1
```

### Newest first

![Every pair of pointers is swapped](images/story-6-1.png)

**Every pair of pointers is swapped** The visitor wants the newest photo first. Each photo swaps its two pointers, so that next becomes previous, and previous becomes next. Head and tail change places. No photo is moved or copied.

What the demo printed:

```
newest first, with every pair of pointers swapped: [harbour <-> lunch <-> beach <-> airport]
```

### The last photo

![Head and tail at the same time](images/story-7-1.png)

**Head and tail at the same time** In the end one photo is left. It is the head and the tail at the same time, and both of its pointers are null. This is where many programs go wrong, so it is worth a test. When that one is gone too, the album is empty, and there is nothing more to delete.

What the demo printed:

```
one photo is both head and tail: [airport]
deleteAtEnd() on an empty album: underflow: the list is empty
```

### Fast at both ends

![O(1) at both ends](images/story-8-1.png)

**O(1) at both ends** What does it cost? Adding or taking away at either end is one step, in the best, the average and the worst case: O of one. That is what the second pointer buys.

What the demo printed:

```
insert or delete at either end: 1 step in the best, average and worst case
```

### Slow to search

![O(n) to search](images/story-9-1.png)

**O(n) to search** Searching is as slow as in any linked list: one step at best, five hundred on average among a thousand, and a thousand at worst. That is O of n. The space is two pointers for each photo instead of one. To sum up: a doubly linked list goes both ways, and is quick at both ends. It is used where things come and go at both sides, such as a browser's history.

What the demo printed:

```
search, and delete by key, among 1,000: best 1, average 500.5, worst 1,000 comparisons
space: two pointers for each element instead of one, O(n)
already in Java: java.util.LinkedList
```

## The operations in code

### Insertion at the end

```java
/** Insertion at the end, through the tail pointer: no traversal. O(1). */
public Node insertAtEnd(String data) {
    Node newNode = new Node(data);
    if (tail == null) {
        head = newNode;
        tail = newNode;
        steps.pointer(2);
    } else {
        newNode.prev = tail;        // the new node's prev is the old last node
        tail.next = newNode;        // the old last node's next is the new node
        tail = newNode;
        steps.pointer(3);
    }
    return newNode;
}
```

Through the `tail` pointer: the new node's `prev` is the old tail, the old tail's `next` is the new node, and `tail` moves. No walking, so O(1). An empty list is the special case: the new node is both head and tail.

### Insertion after a node

```java
/**
 * Inserts a new node after {@code node}. Four pointers: the new node's {@code prev} and
 * {@code next}, then {@code node.next} and the following node's {@code prev}. O(1).
 */
public Node insertAfter(Node node, String data) {
    if (node == tail) {
        return insertAtEnd(data);
    }
    Node following = node.next;
    Node newNode = new Node(data);
    newNode.prev = node;            // 1
    newNode.next = following;       // 2
    node.next = newNode;            // 3
    following.prev = newNode;       // 4
    steps.pointer(4);
    return newNode;
}
```

Four pointers: the new node's `prev` and `next`, then the node before it and the node after it are pointed at the new node. Forgetting the fourth, `following.prev`, leaves a list that looks right walking forwards but skips the new node walking backwards.

### Deletion of a node

```java
/**
 * Deletes a node already reached: its predecessor's {@code next} and its successor's
 * {@code prev} are set past it (or head and tail, at the ends). O(1): the node knows its
 * predecessor, so no search is needed.
 */
public void deleteNode(Node node) {
    if (node.prev == null) {
        head = node.next;           // deleting the first node
    } else {
        node.prev.next = node.next;
    }
    if (node.next == null) {
        tail = node.prev;           // deleting the last node
    } else {
        node.next.prev = node.prev;
    }
    steps.pointer(2);
}
```

The node knows both neighbours, so no search is needed: the one before is pointed past it with `next`, the one after with `prev`. At the ends, `head` or `tail` moves instead. Every deletion, at the beginning, the end, a position or by key, finishes here.

### Display backward

```java
/** Display backward: follow prev pointers from tail to null. O(n); impossible in a singly linked list. */
public String displayBackward() {
    StringBuilder s = new StringBuilder("tail -> ");
    for (Node current = tail; current != null; current = current.prev) {
        s.append(current.data).append(current.prev != null ? " <-> " : "");
        steps.step();
    }
    return s.append(" <- head").toString().replace("tail ->  <- head", "tail -> null <- head");
}
```

Start at `tail` and follow `prev` pointers to `null`. A singly linked list cannot do this without first reversing itself or using a stack.

### Reversal

```java
/**
 * Reverses the list in place: swap every node's prev and next, then swap head and tail. Two
 * pointer changes per node, O(n) time, O(1) extra space.
 */
public void reverse() {
    Node current = head;
    while (current != null) {
        Node t = current.next;
        current.next = current.prev;
        current.prev = t;
        steps.pointer(2);
        current = t;                // the old next, now stored in prev
    }
    Node t = head;
    head = tail;
    tail = t;
    steps.pointer(2);
}
```

Every node already has pointers both ways, so reversing only swaps each node's `prev` and `next`, then swaps `head` and `tail`. Note `current = t`: after the swap, the old next is in `prev`, so the walk continues through the saved value.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space | Steps, counted on the example |
| --- | --- | --- | --- | --- |
| Display forward / backward | Follow next from head, or prev from tail | O(n) / O(n) / O(n) | O(1) | 5 steps each way for 5 photos |
| Count | Traverse and count the nodes | O(n) / O(n) / O(n) | O(1) | one step per node |
| Insert at beginning | newNode.next = head; head.prev = newNode; head = newNode | O(1) / O(1) / O(1) | O(1) | 3 pointer changes |
| Insert at end | newNode.prev = tail; tail.next = newNode; tail = newNode | O(1) / O(1) / O(1) | O(1) | 0 steps, 3 pointer changes |
| Insert at position | Walk to the node before, then set 4 pointers | O(1) at the ends / O(n) / O(n) | O(1) | 2 steps, 4 pointer changes |
| Delete at beginning / at end | Move head on, or tail back; clear the new end's pointer | O(1) / O(1) / O(1) | O(1) | 0 steps, 2 pointer changes |
| Delete a node already reached | node.prev.next = node.next; node.next.prev = node.prev | O(1) / O(1) / O(1) | O(1) | 0 steps, 2 pointer changes |
| Delete by key / at position | Walk to the node, then delete it as above | O(1) at the head / O(n) / O(n) | O(1) | 3 comparisons, 2 pointer changes |
| Search / get | Compare each node's data / follow pos next pointers | O(1) / O(n) / O(n) | O(1) | one comparison per node looked at |
| Reverse | Swap prev and next in every node, then swap head and tail | O(n) / O(n) / O(n) | O(1) | 12 pointer changes for 5 nodes |

## Compared with related structures

How a doubly linked list compares with the structures it is usually weighed against (n nodes):

| Operation | Doubly linked list | Singly linked list | Dynamic array |
| --- | --- | --- | --- |
| Access position i | O(n) | O(n) | O(1) |
| Insert / delete at the beginning | O(1) | O(1) | O(n) shifts |
| Insert at the end | O(1) with tail | O(n) (O(1) with a tail) | O(1) amortised |
| Delete at the end | O(1): tail.prev | O(n): find the second-to-last | O(1) |
| Delete a node already reached | O(1) | O(n): find the node before | O(n) shifts |
| Walk backwards | yes | no | yes |
| Pointers per node | 2 (prev, next) | 1 (next) | none |
| Pointers set by an insertion in the middle | 4 | 2 | none, but O(n) shifts |

## The verdict

Use a doubly linked list when you move both ways, delete nodes you already hold, or work at both ends: browser history, playlists, LRU caches, deques. If you only ever go forwards, a singly linked list is lighter.

## How to recognise it in code you did not write

- A `Node` with `prev` and `next`, and a list with `head` and `tail`.
- `node.prev.next = node.next; node.next.prev = node.prev;`.
- A walk from `tail` following `prev`.

## Where you have already met this

- A browser's Back and Forward history, a photo gallery, a music player's previous and next track.
- `java.util.LinkedList` is a doubly linked list with a head and a tail.
- An LRU cache (later in this course) keeps a doubly linked list so it can move any entry to the front in one step.

# Doubly Linked List (Generic), Explained

## In one sentence

A generic doubly linked list is the doubly linked list with a type parameter: Node<T> with prev, data and next, head and tail, equals for matching, and the same O(1) work at both ends.

## The picture

![GenericDoublyLinkedList<Photo>: each Node<Photo> has prev, data and next; head and tail at the ends](images/structure.png)

*GenericDoublyLinkedList<Photo>: each Node<Photo> has prev, data and next; head and tail at the ends*

## The everyday idea

Picture a train whose carriages are coupled front and back, and can carry any cargo: passengers, coal, cars. The couplings work the same whatever is inside. A guard can walk either way, carriages can be added or removed at either end, and to ask whether a carriage carries "a dog photo of 610 kilobytes" you look at the cargo's description, not at the carriage.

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
head -> beach 400KB <-> harbour 520KB <-> blurry 310KB <-> sunset 640KB <- tail
showing beach 400KB; next is harbour 520KB; previous is beach 400KB again: 1 step each
from the last photo back: tail -> sunset 640KB <-> blurry 310KB <-> harbour 520KB <-> beach 400KB <- head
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
deleteAtEnd() = sunset 640KB: 0 steps, because tail knows the node before it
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
newest first, with every pair of pointers swapped: [harbour 520KB <-> lunch 150KB <-> beach 400KB <-> airport 210KB]
```

### The last photo

![Head and tail at the same time](images/story-7-1.png)

**Head and tail at the same time** In the end one photo is left. It is the head and the tail at the same time, and both of its pointers are null. This is where many programs go wrong, so it is worth a test. When that one is gone too, the album is empty, and there is nothing more to delete.

What the demo printed:

```
one photo is both head and tail: [airport 210KB]
deleteAtEnd() on an empty album: underflow: the list is empty
```

### One list, any type

![The same list, now with numbers](images/story-8-1.png)

**The same list, now with numbers** The list does not know that it holds photos. The same list can hold their sizes, which are plain numbers. In Java, the type is written in angle brackets, and the compiler refuses to put anything else in.

What the demo printed:

```
GenericDoublyLinkedList<Integer> for the sizes: [400 <-> 520]
adding a String to it does not compile; search and deleteByKey call equals
```

### Fast at both ends

![O(1) at both ends](images/story-9-1.png)

**O(1) at both ends** What does it cost? Adding or taking away at either end is one step, in the best, the average and the worst case: O of one. That is what the second pointer buys.

What the demo printed:

```
insert or delete at either end: 1 step in the best, average and worst case
```

### Slow to search

![O(n) to search](images/story-10-1.png)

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
public Node<T> insertAtEnd(T data) {
    Node<T> newNode = new Node<>(data);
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

`new Node<>(data)` needs no cast, unlike a generic array. Then the tail's three pointers, exactly as in the String-only list.

### Deletion by key with equals

```java
/** Deletion by key: search for the first node holding {@code key}, then unlink it. O(n). */
public boolean deleteByKey(T key) {
    for (Node<T> current = head; current != null; current = current.next) {
        steps.compare();
        if (current.data.equals(key)) {
            deleteNode(current);
            return true;
        }
        steps.step();
    }
    return false;
}
```

`current.data.equals(key)` compares contents, so a separately made `Photo("cake", 540)` is found; `deleteNode` then unlinks it with two pointer changes.

### Deletion of a node

```java
/**
 * Deletes a node already reached: its predecessor's {@code next} and its successor's
 * {@code prev} are set past it (or head and tail, at the ends). O(1): the node knows its
 * predecessor, so no search is needed.
 */
public void deleteNode(Node<T> node) {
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

The O(1) unlink every deletion ends in: neighbours pointed at each other, `head` or `tail` moved at the ends.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space | Steps, counted on the example |
| --- | --- | --- | --- | --- |
| Display forward / backward | Follow next from head, or prev from tail | O(n) / O(n) / O(n) | O(1) | 5 steps each way for 5 photos |
| Insert / delete at beginning or end | Through head or tail: 3 pointers to insert, 2 to delete | O(1) / O(1) / O(1) | O(1) | 0 steps |
| Insert at position | Walk to the node before, then set 4 pointers | O(1) at the ends / O(n) / O(n) | O(1) | 4 pointer changes |
| Delete a node already reached | node.prev.next = node.next; node.next.prev = node.prev | O(1) / O(1) / O(1) | O(1) | 2 pointer changes |
| Delete by key / search | Walk comparing with equals, then unlink | O(1) / O(n) / O(n) | O(1) | 3 comparisons, 2 pointer changes |
| Count / get | Walk from head | O(n) / O(n) / O(n) | O(1) | one step per node |
| Reverse | Swap prev and next in every node, then head and tail | O(n) / O(n) / O(n) | O(1) | 12 pointer changes for 5 nodes |

## Compared with related structures

The generic doubly linked list against its neighbours (n nodes):

| Property | Generic doubly list | Doubly list of String | Generic singly list |
| --- | --- | --- | --- |
| Element types | any T | String only | any T |
| Insert / delete at the end | O(1) | O(1) | O(n) |
| Delete a node already reached | O(1) | O(1) | O(n) |
| Walk backwards | yes | yes | no |
| Pointers per node | 2 | 2 | 1 |
| Java's own | LinkedList<E> | LinkedList<String> |  |

## The verdict

This is `java.util.LinkedList<E>`, built by hand; use the library one in real code, and choose it over `ArrayList<E>` only for heavy work at both ends or at nodes already reached.

## How to recognise it in code you did not write

- `class Node<T> { Node<T> prev; T data; Node<T> next; }`.
- `head` and `tail` fields in a generic list class.

## Where you have already met this

- `java.util.LinkedList<E>` and `Deque<E>`.
- Browser history and music playlists holding page or track objects.

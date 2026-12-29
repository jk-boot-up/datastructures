# Singly Linked List (Generic), Explained

## In one sentence

A generic singly linked list is the singly linked list with a type parameter: each Node<T> refers to a T and to the next node, elements are matched with equals, and every operation keeps its cost.

## The picture

![GenericSinglyLinkedList<Clue>: each Node<Clue> refers to a Clue and to the next node](images/structure.png)

*GenericSinglyLinkedList<Clue>: each Node<Clue> refers to a Clue and to the next node*

## The everyday idea

Picture the treasure-hunt trail again, but now each signpost holds a slip that says where the prize for this stop is kept, rather than the prize itself, plus the direction to the next signpost. The trail does not care whether the prizes are coins, books or maps: the signposts work the same for all. To ask whether a stop has "the fountain, 50 metres", you compare what the slip describes, not the slip itself.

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
deleteAtBeginning() = gate (10 m): 0 steps
deleteAtEnd() = barn (75 m): 1 steps to reach the node before it
[oak (40 m) -> well (60 m) -> null]
```

### The hunt in reverse

![Every pointer is turned round](images/story-8-1.png)

**Every pointer is turned round** Next year the hunt runs the other way. No node moves. We walk along the list once, and turn each pointer round, so that it points at the node before. At the end, the old last node is the new head.

What the demo printed:

```
every pointer turned round: [barn (75 m) -> well (60 m) -> oak (40 m) -> null]
```

### One list, any type

![The same list, now with numbers](images/story-9-1.png)

**The same list, now with numbers** The list never looks into the values, except to compare them. So the same list can hold clues with a name and a distance, or plain numbers. In Java, the type is written in angle brackets, and the compiler refuses to put anything else in.

What the demo printed:

```
GenericSinglyLinkedList<Integer> for the distances: [10 -> 60 -> 75 -> null]
adding a String to it does not compile; search and deleteByKey call equals
```

### Fast at the front

![O(1) at the front, O(n) at the end](images/story-10-1.png)

**O(1) at the front, O(n) at the end** What does it all cost? Adding or taking away at the front is one step, in the best, the average and the worst case. That is O of one. At the end, the whole list must be walked every time, which is O of n.

What the demo printed:

```
insert or delete at the beginning: 1 step in the best, average and worst case
insert or delete at the end: the whole walk, O(n), every time
```

### Slow to search

![O(n) to search](images/story-11-1.png)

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
public void insertAtBeginning(T data) {
    Node<T> newNode = new Node<>(data, null);
    newNode.next = head;
    steps.pointer();
    head = newNode;
    steps.pointer();
}
```

`Node<T>` holds `T data` and `Node<T> next`. Unlike an array, a linked list needs no `new T[n]`, so generics fit it with no casts at all: each node is created with `new Node<>(data, null)`, and the two pointer changes are exactly those of the String-only list.

### Search with equals

```java
/** Search: the position of the first node holding {@code key}, or -1. O(n). */
public int search(T key) {
    Node<T> current = head;
    int pos = 0;
    while (current != null) {
        steps.compare();
        if (current.data.equals(key)) {
            return pos;
        }
        current = current.next;
        steps.step();
        pos++;
    }
    return -1;
}
```

`current.data.equals(key)` compares contents, so a separately made `Clue("the fountain", 50)` is found. `current.data == key` would compare references and miss it.

### Deletion by key

```java
/**
 * Deletion by key: the first node holding {@code key}. Keeps a {@code prev} pointer one node
 * behind {@code current}, because the node before the deleted one must be changed. O(n).
 *
 * @return true if a node was deleted
 */
public boolean deleteByKey(T key) {
    Node<T> prev = null;
    Node<T> current = head;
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

The same `prev` and `current` walk as the plain list, matching with `equals`. Once `prev.next` points past the node, nothing refers to it, and the garbage collector frees both the node and, if nothing else refers to it, its data.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space | Steps, counted on the example |
| --- | --- | --- | --- | --- |
| Display / count | Follow next pointers from head to null | O(n) / O(n) / O(n) | O(1) | 6 steps for 6 clues |
| Insert at beginning | newNode.next = head; head = newNode | O(1) / O(1) / O(1) | O(1) | 2 pointer changes |
| Insert at end | Walk to the last node, link after it | O(n) / O(n) / O(n) | O(1) | n - 1 steps |
| Insert at position | Walk to prev; newNode.next = prev.next; prev.next = newNode | O(1) at 0 / O(n) / O(n) | O(1) | 2 pointer changes |
| Delete at beginning | head = head.next | O(1) / O(1) / O(1) | O(1) | 1 pointer change |
| Delete at end | Walk to the second-to-last node, set its next to null | O(n) / O(n) / O(n) | O(1) | 3 steps on 5 nodes |
| Delete by key / at position | Walk with prev and current (equals), then prev.next = current.next | O(1) at the head / O(n) / O(n) | O(1) | 4 comparisons, 1 pointer change |
| Search / get | Compare each node's data with equals / follow pos pointers | O(1) / O(n) / O(n) | O(1) | 5 comparisons to find position 4 |
| Reverse | prev, current, next: turn each next pointer around | O(n) / O(n) / O(n) | O(1) | 7 pointer changes on 6 nodes |

## Compared with related structures

The generic singly linked list against its neighbours (n nodes):

| Property | Generic singly list | Singly list of String | Generic dynamic array |
| --- | --- | --- | --- |
| Element types | any T | String only | any T |
| Access position i | O(n) | O(n) | O(1) |
| Insert / delete at the beginning | O(1) | O(1) | O(n) shifts |
| Insert at the end | O(n) (O(1) with a tail) | O(n) (O(1) with a tail) | O(1) amortised |
| Matches elements with | equals | equals | equals |
| Needs a cast inside | no: nodes are created as Node<T> | no | yes: (T[]) new Object[n] |
| Java's own | LinkedList<E> (doubly linked) |  | ArrayList<E> |

## The verdict

This is how every node-based structure is written in Java; learn it here, then reuse it for stacks, queues and trees. For a ready-made list, `LinkedList<E>` or, usually better, `ArrayList<E>`.

## How to recognise it in code you did not write

- `class Node<T> { T data; Node<T> next; }`.
- `new Node<>(data, null)` with no cast.
- `current.data.equals(key)` in a walk.

## Where you have already met this

- `java.util.LinkedList<E>` and every other generic collection.
- `Node<T>` in almost every textbook's generic list, stack and queue.

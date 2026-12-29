# Doubly Linked List (Recursive), Explained

## In one sentence

The recursive doubly linked list recurses along next or prev to walk and find, links and unlinks in O(1), and works at both ends without recursion; each walk costs a frame per node.

## The picture

![displayBackward: each call prints its node, then recurses on prev, down to null](images/structure.png)

*displayBackward: each call prints its node, then recurses on prev, down to null*

## The everyday idea

Picture a guard on a train asked how many carriages are behind them. They do not walk the train; they ask the guard in the next carriage back and wait, and so on to the last carriage, where the answer is "none behind me". The answers come back up, each guard adding one. The same could be done towards the front. Taking a carriage out, once the right one is found, is still just uncoupling two neighbours.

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

### How deep the calls go

![One waiting call for each photo](images/story-8-1.png)

**One waiting call for each photo** The walks along the album are written with functions that call themselves, one call for each photo. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped. At the two ends there is no walk, and so no waiting calls at all.

What the demo printed:

```
counting a list of 1,000,000: StackOverflowError, one waiting call for each node
inserting and deleting at the ends makes no recursive calls, so those still work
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

**O(n) to search** Searching is as slow as in any linked list: one step at best, five hundred on average among a thousand, and a thousand at worst. That is O of n. The space is two pointers for each photo instead of one. The recursive walks also need one waiting call for each photo. To sum up: a doubly linked list goes both ways, and is quick at both ends. It is used where things come and go at both sides, such as a browser's history.

What the demo printed:

```
search, and delete by key, among 1,000: best 1, average 500.5, worst 1,000 comparisons
space: two pointers for each element instead of one, O(n); and O(n) of call stack for each walk
already in Java: java.util.LinkedList
```

## The operations in code

### Display backward

```java
/** Display backward: the same recursion, starting at the tail and following prev. O(n) time and stack. */
public String displayBackward() {
    StringBuilder s = new StringBuilder("tail -> ");
    if (tail == null) {
        s.append("null");
    }
    displayBackward(tail, s);
    return s.append(" <- head").toString();
}

private void displayBackward(Node node, StringBuilder s) {
    if (node == null) {            // base case: past the head
        return;
    }
    steps.enter();
    steps.step();
    s.append(node.data).append(node.prev != null ? " <-> " : "");
    displayBackward(node.prev, s);
    steps.exit();
}
```

The public method starts at `tail`; the private one appends this node and recurses on `node.prev`. It is `displayForward` with `next` replaced by `prev`: the recursion does not care which way the pointers go.

### Delete by key: find recursively, unlink in O(1)

```java
/** Deletion by key: find the node recursively, then unlink it in O(1). O(n) time and stack. */
public boolean deleteByKey(String key) {
    Node node = find(head, key);
    if (node == null) {
        return false;
    }
    deleteNode(node);
    return true;
}

private Node find(Node node, String key) {
    if (node == null) {
        return null;               // base case: not found
    }
    steps.enter();
    steps.compare();
    Node result = node.data.equals(key) ? node : find(node.next, key);
    steps.exit();
    return result;
}
```

`find` is recursive: the empty list or a match is the base case. Once the node is found, `deleteNode` points its two neighbours at each other, with no predecessor search and no recursion.

### Reversal

```java
/**
 * Reverses the list: swap this node's prev and next, then reverse from the old next; finally
 * swap head and tail. O(n) time and stack.
 */
public void reverse() {
    reverse(head);
    Node t = head;
    head = tail;
    tail = t;
    steps.pointer(2);
}

private void reverse(Node node) {
    if (node == null) {            // base case: past the old tail
        return;
    }
    steps.enter();
    Node oldNext = node.next;
    node.next = node.prev;
    node.prev = oldNext;
    steps.pointer(2);
    reverse(oldNext);
    steps.exit();
}
```

Each call swaps its node's `prev` and `next`, then recurses on the old next, saved before the swap. When the recursion runs past the old tail, the public method swaps `head` and `tail`.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space (call stack) | Same operation as a loop | Steps, counted on the example |
| --- | --- | --- | --- | --- | --- |
| Display forward / backward | This node, then recurse on next (or prev, from the tail) | O(n) / O(n) / O(n) | O(n) | O(1) | depth 5 each way for 5 photos |
| Count | 0 for null, otherwise 1 + count(node.next) | O(n) / O(n) / O(n) | O(n) | O(1) | 6, depth 6 |
| Insert / delete at beginning or end | Change head or tail and one neighbour: no walk | O(1) / O(1) / O(1) | O(1) | O(1) | depth 0; 3 pointers per insertion |
| Insert at position | Find the node before recursively, then set 4 pointers | O(1) at 0 / O(n) / O(n) | O(pos) | O(1) | depth 2, 4 pointers |
| Delete by key | Find the node recursively, then unlink it with 2 pointers | O(1) / O(n) / O(n) | O(n) | O(1) | depth 3, 2 pointers |
| Search / get | Match here, or recurse on node.next | O(1) / O(n) / O(n) | O(n) | O(1) | 5 comparisons, depth 5 |
| Reverse | Swap prev and next here, recurse on the old next; then swap head and tail | O(n) / O(n) / O(n) | O(n) | O(1) | depth 5, 12 pointer changes |

## Compared with related structures

The recursive doubly linked list against the loop version and the recursive singly list (n nodes):

| Operation | Recursive doubly list | Doubly list (loops) | Recursive singly list |
| --- | --- | --- | --- |
| Insert / delete at both ends | O(1), no recursion | O(1) | O(1) at the beginning; O(n) time and stack at the end |
| Display backward | O(n) time and stack, from tail | O(n) time, O(1) space | O(n) time and stack, after the call |
| Delete by key | find O(n) stack, unlink O(1) | O(n) time, O(1) space | O(n) time and stack |
| Reverse | O(n) time and stack | O(n) time, O(1) space | O(n) time and stack |
| A million nodes | StackOverflowError | fine | StackOverflowError |

## The verdict

A study of recursion along pointers in both directions; for real lists, the loop version or `java.util.LinkedList`.

## How to recognise it in code you did not write

- `display(node.prev, s)` or `display(node.next, s)` with `if (node == null) return;`.
- A recursive `find` followed by an O(1) `deleteNode`.

## Where you have already met this

- `doubly-linked-list-v1`, the same structure with loops.
- `singly-linked-list-v2`, the same recursions on one direction only.

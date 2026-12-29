# Singly Linked List (Recursive), Explained

## In one sentence

A recursive singly linked list treats a list as empty or a node followed by a smaller list, so each operation handles one node and calls itself on node.next, returning the new first node when it changes the list; the time is unchanged and the stack grows by one frame per node.

## The picture

![count(oak tree) waits for count(old well) ... down to count(null) = 0](images/structure.png)

*count(oak tree) waits for count(old well) ... down to count(null) = 0*

## The everyday idea

Picture the treasure hunt run by a team of finders, one per clue. You ask the first finder how many clues are left. They do not walk the trail; they say "one, plus however many the next finder counts", and wait. The next finder says the same, and waits. The finder after the last clue finds nothing and says "zero": that is the base case. Then the answers come back up the line, each finder adding one. While the question travels down, every finder asked is standing there waiting: that is the call stack.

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
deleteAtBeginning() = gate: 0 steps
deleteAtEnd() = barn: 2 steps to reach the node before it
[oak -> well -> null]
```

### The hunt in reverse

![Every pointer is turned round](images/story-8-1.png)

**Every pointer is turned round** Next year the hunt runs the other way. No node moves. We walk along the list once, and turn each pointer round, so that it points at the node before. At the end, the old last node is the new head.

What the demo printed:

```
every pointer turned round: [barn -> well -> oak -> null]
```

### How deep the calls go

![One waiting call for each node](images/story-9-1.png)

**One waiting call for each node** A function that calls itself for each node is short and easy to read. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped. A loop needs one pointer, however long the list is. So real programs walk long lists with loops.

What the demo printed:

```
counting a list of 1,000,000: StackOverflowError, one waiting call for each node
a loop needs one pointer for any length, so long lists are walked with loops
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

**O(n) to search** Searching among one thousand nodes takes one step at best, about five hundred on average, and a thousand at worst: O of n. For space, each element needs one more pointer. The functions that call themselves also need one waiting call for each node. To sum up: a linked list is quick to change, and slow to look things up in. An array is the other way round.

What the demo printed:

```
search among 1,000: best 1, average 500.5, worst 1,000 comparisons
space: one node and one pointer for each element, O(n); and O(n) of call stack for each walk
already in Java: java.util.LinkedList, which links both ways
```

## The operations in code

### Count

```java
/** Count: 0 for the empty list, otherwise 1 + the count of the rest. O(n) time and stack. */
public int count() {
    return count(head);
}

private int count(Node node) {
    if (node == null) {
        return 0;                  // base case: the empty list has no nodes
    }
    steps.enter();
    steps.step();
    int c = 1 + count(node.next);
    steps.exit();
    return c;
}
```

The recursive definition, word for word: the empty list has 0 nodes; any other list has 1 plus the count of the rest. The addition waits for the call, so every node's frame is on the stack at the deepest point.

### Display in reverse

```java
/**
 * Display in reverse: the rest of the list first, then this node. Printing after the recursive
 * call is all it takes; a loop would need a stack of its own. O(n) time and stack.
 */
public String displayReverse() {
    StringBuilder s = new StringBuilder();
    displayReverse(head, s);
    return s.append("(head)").toString();
}

private void displayReverse(Node node, StringBuilder s) {
    if (node == null) {
        return;
    }
    steps.enter();
    steps.step();
    displayReverse(node.next, s);  // the rest first ...
    s.append(node.data).append(" <- ");  // ... then this node, on the way back
    steps.exit();
}
```

The only change from `display` is the order of two lines: the recursive call comes first, and the node's data is appended afterwards, on the way back. A loop would need its own stack to do this; the call stack is that stack.

### Insertion at the end

```java
/** Insertion at the end: the end of the empty list is a new node; otherwise insert into the rest. O(n). */
public void insertAtEnd(String data) {
    head = insertAtEnd(head, data);
}

private Node insertAtEnd(Node node, String data) {
    if (node == null) {            // base case: reached the end
        steps.pointer();
        return new Node(data, null);
    }
    steps.enter();
    steps.step();
    node.next = insertAtEnd(node.next, data);
    steps.exit();
    return node;
}
```

The textbook pattern for a changing operation: the method returns the first node of the list it was given. At the end, the empty list is replaced by the new node (the base case); every other call stores the result in `node.next` and returns `node` unchanged.

### Deletion by key

```java
/**
 * Deletion by key: if this node holds the key, the list becomes the rest; otherwise delete from
 * the rest. O(n) time and stack.
 *
 * @return true if a node was deleted
 */
public boolean deleteByKey(String key) {
    boolean[] found = new boolean[1];
    head = deleteByKey(head, key, found);
    return found[0];
}

private Node deleteByKey(Node node, String key, boolean[] found) {
    if (node == null) {            // base case: not found
        return null;
    }
    steps.enter();
    steps.compare();
    Node result;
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

No `prev` pointer is needed. The call that finds the key returns `node.next` instead of `node`, and its caller stores that in its own `next`: the node is skipped. The earlier calls just return themselves.

### Reversal

```java
/**
 * Reverses the list: reverse the rest, then hang this node on the end of the reversed rest.
 * The last node is the base case and becomes the new head. O(n) time and stack.
 */
public void reverse() {
    head = reverse(head);
    steps.pointer();
}

private Node reverse(Node node) {
    if (node == null || node.next == null) {
        return node;               // base case: an empty or one-node list is its own reverse
    }
    steps.enter();
    Node newHead = reverse(node.next);
    node.next.next = node;         // the node after this one now points back to it
    node.next = null;              // and this node is, for now, the last
    steps.pointer();
    steps.exit();
    return newHead;
}
```

Reverse the rest first; its last node is `node.next`, still reachable from `node`. Then `node.next.next = node` hangs this node after it, and `node.next = null` makes it the end. The old last node, the base case, is returned all the way up as the new head.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space (call stack) | Same operation as a loop | Steps, counted on the example |
| --- | --- | --- | --- | --- | --- |
| Display / display in reverse | This node, then the rest (or the rest, then this node) | O(n) / O(n) / O(n) | O(n) | O(1); in reverse, O(n) for a stack | depth 6 for 6 clues |
| Count | 0 for null, otherwise 1 + count(node.next) | O(n) / O(n) / O(n) | O(n) | O(1) | 6, depth 6 |
| Insert at beginning / delete at beginning | Change head: no recursion needed | O(1) / O(1) / O(1) | O(1) | O(1) | 2 and 1 pointer changes |
| Insert at end | null becomes the new node; otherwise node.next = insertAtEnd(node.next) | O(n) / O(n) / O(n) | O(n) | O(1) | depth 6 |
| Insert at position | pos 0: new node in front; otherwise insert at pos - 1 of the rest | O(1) at 0 / O(n) / O(n) | O(pos) | O(1) | depth 1 for position 1 |
| Delete at end | The last node is replaced by null | O(n) / O(n) / O(n) | O(n) | O(1) | depth 6 on 7 nodes |
| Delete by key | If this node matches, return node.next; otherwise delete from the rest | O(1) / O(n) / O(n) | O(n) | O(1) | 4 comparisons, depth 4 |
| Search / get | Match here, or search the rest with pos + 1 | O(1) / O(n) / O(n) | O(n) | O(1) | 5 comparisons, depth 5; get(3) depth 3 |
| Reverse | Reverse the rest, then node.next.next = node; node.next = null | O(n) / O(n) / O(n) | O(n) | O(1) | depth 5 on 6 nodes |

## Compared with related structures

The recursive singly linked list against the loop version and its neighbours (n nodes):

| Operation | Recursive singly list | Singly list (loops) | Recursive static array |
| --- | --- | --- | --- |
| Insert / delete at the beginning | O(1), no recursion | O(1) | O(n) shifts, O(n) stack |
| Insert / delete at the end | O(n) time and stack | O(n) time, O(1) space | O(1) at the end |
| Search, count, display | O(n) time and stack | O(n) time, O(1) space | O(n) time and stack |
| Display in reverse | O(n) time and stack, natural | O(n) and an explicit stack | O(n) time and stack |
| Delete by key | no prev pointer needed | needs prev | shifts |
| A million elements | StackOverflowError | fine | StackOverflowError |

## The verdict

Learn list recursion here, especially display in reverse and reverse, because the same patterns run trees. For long lists in real code, use loops.

## How to recognise it in code you did not write

- `if (node == null) return ...;` at the top of a method taking a `Node`.
- `node.next = operation(node.next, ...); return node;`.
- `node.next.next = node; node.next = null;` in a reverse.

## Where you have already met this

- Lisp and Haskell lists: `(cons head rest)` and `x : xs`, defined exactly this way.
- The recursive reverse, a classic interview question.
- Tree traversals, which recurse on two children instead of one next pointer.

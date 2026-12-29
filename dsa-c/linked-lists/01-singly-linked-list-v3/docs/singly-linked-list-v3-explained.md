# Singly Linked List, explained

**A treasure hunt in which every clue only knows the next one, so a new clue needs two changes and nothing else moves.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## A treasure hunt

![in an array, every clue moves](images/a-treasure-hunt.svg)

*in an array, every clue moves*

Somebody prepares a treasure hunt. The clues are hidden at the oak, at the bridge and in the barn. The route is written down in an array, and then a new first clue is wanted. All three clues have to move one place. With a thousand clues, all one thousand would move, for a single new one.

```text
the clues are at the oak, the bridge and the barn, in that order
in an array, a new first clue shifts all 3; in a route of 1,000 clues, all 1,000
```

## Each clue points at the next

![the nodes may lie anywhere in memory](images/each-clue-points-at-the-next.svg)

*the nodes may lie anywhere in memory*

In a real treasure hunt it is much easier. Each clue only says where the next one is. A linked list works in the same way. Each element is a node, which holds a value and a pointer to the next node. The last one points at nothing, which is called null. The list itself only remembers the first node, the head. Here each clue also holds how far it is to walk.

```text
oak (40m) -> bridge (120m) -> barn (75m) -> NULL
the list is only the pointer head, to oak (40m)
count = 3: walk from head until next is NULL
```

## Walking along the list

![count = 3](images/walking-along-the-list.svg)

*count = 3*

How many clues are there? The only way to know is to walk. Start at the head, follow the pointer to the next node, and count, until the pointer is null. There is no way to jump into the middle.

```text
count = 3: walk from head until next is NULL
```

## A new first clue

![two pointers, and nothing moves](images/a-new-first-clue.svg)

*two pointers, and nothing moves*

Now the gate becomes the first clue. The gate points at the oak, and the head points at the gate. Two pointers are set, and nothing moves. It would be just as quick in a list of a million clues.

```text
the gate goes first, 2 pointers set and nothing shifted: gate (10m) -> oak (40m) -> bridge (120m) -> barn (75m) -> NULL
```

## A clue in between

![walk there, then set two pointers](images/a-clue-in-between.svg)

*walk there, then set two pointers*

The well goes in between the oak and the bridge. First we walk to the oak. Then the well points at the bridge, and the oak points at the well. The change itself is quick again. What takes time is the walk to the right place.

```text
the well goes in at position 2: gate (10m) -> oak (40m) -> well (60m) -> bridge (120m) -> barn (75m) -> NULL
```

## Where is the barn?

![five nodes looked at](images/where-is-the-barn.svg)

*five nodes looked at*

To find the barn, we start at the head and look at one node after another. It is the fifth. If a place is not in the list at all, we only know it after every node has been looked at.

```text
search for the barn: position 4, 5 nodes looked at, one after another
search for the pond: -1, every node looked at
```

## A clue is taken away

![the well points past the bridge](images/a-clue-is-taken-away.svg)

*the well points past the bridge*

The bridge is closed, so its clue must go. The well simply points past it, at the barn. The bridge is not on the route any more, and its memory is given back. To take the first clue away, the head moves on. The last one is harder: we must walk to the node before it, because a node does not know who points at it.

```text
the bridge is closed; the well now points past it: gate (10m) -> oak (40m) -> well (60m) -> barn (75m) -> NULL
delete_at_beginning gives gate (10m): head moves on
delete_at_end gives barn (75m): the walk goes to the node before it
oak (40m) -> well (60m) -> NULL
```

## The hunt in reverse

![every pointer is turned round](images/the-hunt-in-reverse.svg)

*every pointer is turned round*

Next year the hunt runs the other way. No node moves. We walk along the list once, and turn each pointer round, so that it points at the node before. At the end, the old last node is the new head.

```text
every pointer turned round: barn (75m) -> well (60m) -> oak (40m) -> NULL
```

## One list, any type

![the same list, now with numbers](images/one-list-any-type.svg)

*the same list, now with numbers*

The list never looks into the values, except to compare them. So the same list can hold clues with a name and a distance, or plain numbers. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
the same list holding addresses of ints: 10 -> 60 -> 75 -> NULL
the list cannot compare or print what it holds, so it is given equal and print functions
```

## Fast at the front

![O(1) at the front, O(n) at the end](images/fast-at-the-front.svg)

*O(1) at the front, O(n) at the end*

What does it all cost? Adding or taking away at the front is one step, in the best, the average and the worst case. That is O of one. At the end, the whole list must be walked every time, which is O of n.

```text
insert or delete at the beginning: 1 step in the best, average and worst case
insert or delete at the end: the whole walk, O(n), every time
```

## Slow to search

![O(n) to search](images/slow-to-search.svg)

*O(n) to search*

Searching among one thousand nodes takes one step at best, about five hundred on average, and a thousand at worst: O of n. For space, each element needs one more pointer. To sum up: a linked list is quick to change, and slow to look things up in. An array is the other way round.

```text
search among 1,000: best 1, average 500.5, worst 1000 nodes
space: one node and one pointer for each element, O(n); a walk needs O(1) more
already in C: nothing; the standard library has no linked list
```

## Everything the demo prints

```text
A route that keeps changing
  the clues are at the oak, the bridge and the barn, in that order
  in an array, a new first clue shifts all 3; in a route of 1,000 clues, all 1,000

Each clue points at the next
  oak (40m) -> bridge (120m) -> barn (75m) -> NULL
  the list is only the pointer head, to oak (40m)
  count = 3: walk from head until next is NULL

A new place to start
  the gate goes first, 2 pointers set and nothing shifted: gate (10m) -> oak (40m) -> bridge (120m) -> barn (75m) -> NULL
  the well goes in at position 2: gate (10m) -> oak (40m) -> well (60m) -> bridge (120m) -> barn (75m) -> NULL

Where is the barn?
  search for the barn: position 4, 5 nodes looked at, one after another
  search for the pond: -1, every node looked at

Clues taken away
  the bridge is closed; the well now points past it: gate (10m) -> oak (40m) -> well (60m) -> barn (75m) -> NULL
  delete_at_beginning gives gate (10m): head moves on
  delete_at_end gives barn (75m): the walk goes to the node before it
  oak (40m) -> well (60m) -> NULL

The hunt in reverse
  every pointer turned round: barn (75m) -> well (60m) -> oak (40m) -> NULL
  and when every clue is gone: underflow, the list is empty

One list, any type
  the same list holding addresses of ints: 10 -> 60 -> 75 -> NULL
  the list cannot compare or print what it holds, so it is given equal and print functions

Good days and bad days
  insert or delete at the beginning: 1 step in the best, average and worst case
  search among 1,000: best 1, average 500.5, worst 1000 nodes
  insert or delete at the end: the whole walk, O(n), every time
  space: one node and one pointer for each element, O(n); a walk needs O(1) more
  already in C: nothing; the standard library has no linked list
```

[Back to the project](../README.md)

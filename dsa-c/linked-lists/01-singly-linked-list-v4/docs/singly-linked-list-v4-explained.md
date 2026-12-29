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
count = 3: one node, plus the count of the rest
```

## Walking along the list

![count = 3](images/walking-along-the-list.svg)

*count = 3*

How many clues are there? This is written with a function that calls itself. The number of clues from here is one, plus the number of clues from the next node on. When there is no next node, the answer is zero, and the waiting calls add up their ones.

```text
count = 3: one node, plus the count of the rest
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

## How deep the calls go

![one waiting call for each node](images/how-deep-the-calls-go.svg)

*one waiting call for each node*

A function that calls itself for each node is short and easy to read. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped. A loop needs one pointer, however long the list is. So real programs walk long lists with loops.

```text
counting n nodes keeps n calls waiting, each with its own frame on the call stack
a list of 1,000,000: the call stack overflowed and the operating system stopped the process
a loop needs one pointer for any length, so real code walks long lists with loops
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

Searching among one thousand nodes takes one step at best, about five hundred on average, and a thousand at worst: O of n. For space, each element needs one more pointer. The functions that call themselves also need one waiting call for each node. To sum up: a linked list is quick to change, and slow to look things up in. An array is the other way round.

```text
search among 1,000: best 1, average 500.5, worst 1000 nodes
space: one node and one pointer for each element, O(n); and O(n) of call stack for each walk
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
  count = 3: one node, plus the count of the rest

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

How deep the calls go
  counting n nodes keeps n calls waiting, each with its own frame on the call stack
  a list of 1,000,000: the call stack overflowed and the operating system stopped the process
  a loop needs one pointer for any length, so real code walks long lists with loops

One list, any type
  the same list holding addresses of ints: 10 -> 60 -> 75 -> NULL
  the list cannot compare or print what it holds, so it is given equal and print functions

Good days and bad days
  insert or delete at the beginning: 1 step in the best, average and worst case
  search among 1,000: best 1, average 500.5, worst 1000 nodes
  insert or delete at the end: the whole walk, O(n), every time
  space: one node and one pointer for each element, O(n); and O(n) of call stack for each walk
  already in C: nothing; the standard library has no linked list
```

[Back to the project](../README.md)

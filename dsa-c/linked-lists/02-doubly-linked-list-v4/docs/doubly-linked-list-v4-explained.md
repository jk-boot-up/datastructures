# Doubly Linked List, explained

**A photo viewer that goes forwards and backwards, because every photo knows both of its neighbours.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Only forwards

![how do we go back?](images/only-forwards.svg)

*how do we go back?*

A photo viewer shows an album, one picture after another. If each photo only points at the next one, the next button is easy. But the previous button is not. The viewer would have to start again at the first photo, and walk until it stands one before the photo on the screen.

```text
beach, harbour, blurry, sunset: next is one step
with next pointers only, previous means walking again from the first photo
```

## A pointer each way

![next and previous: one step each](images/a-pointer-each-way.svg)

*next and previous: one step each*

So each photo gets a second pointer, to the one before it. This is a doubly linked list. The list also remembers both ends: the head is the first photo, and the tail is the last. Now next is one step, and previous is one step too. The whole album can be shown from either end.

```text
NULL <- beach (4MB) <-> harbour (5MB) <-> blurry (3MB) <-> sunset (6MB) -> NULL
showing beach (4MB); next is harbour (5MB); previous is beach (4MB) again: 1 step each
from the last photo back: sunset (6MB), blurry (3MB), harbour (5MB), beach (4MB)
```

## The bad photo goes

![the two neighbours point at each other](images/the-bad-photo-goes.svg)

*the two neighbours point at each other*

One photo is blurry, and it is deleted. Harbour and sunset are its neighbours, and now they point at each other. Because the blurry photo knows both of them, nobody has to search for the one before it.

```text
harbour and sunset now point at each other: NULL <- beach (4MB) <-> harbour (5MB) <-> sunset (6MB) -> NULL
```

## Taking the last one

![one step at the end too](images/taking-the-last-one.svg)

*one step at the end too*

The last photo is taken away as well. In a list with one pointer, that means walking along the whole album. Here, the tail knows the photo before it, and it is done in one step.

```text
delete_at_end gives sunset (6MB): 1 step, because tail knows the node before it
```

## Photos added anywhere

![four pointers for one photo in the middle](images/photos-added-anywhere.svg)

*four pointers for one photo in the middle*

A photo of the airport goes in front, and lunch goes in between. For a new photo in the middle, four pointers are set: two in the new photo, and one in each neighbour. That is the price of the second pointer. There is a little more to keep in order at each change.

```text
airport first, lunch at position 2: NULL <- airport (2MB) <-> beach (4MB) <-> lunch (1MB) <-> harbour (5MB) -> NULL
search finds lunch at 2, and blurry at -1
```

## Newest first

![every pair of pointers is swapped](images/newest-first.svg)

*every pair of pointers is swapped*

The visitor wants the newest photo first. Each photo swaps its two pointers, so that next becomes previous, and previous becomes next. Head and tail change places. No photo is moved or copied.

```text
newest first, with every pair of pointers swapped: NULL <- harbour (5MB) <-> lunch (1MB) <-> beach (4MB) <-> airport (2MB) -> NULL
```

## The last photo

![head and tail at the same time](images/the-last-photo.svg)

*head and tail at the same time*

In the end one photo is left. It is the head and the tail at the same time, and both of its pointers are null. This is where many programs go wrong, so it is worth a test. When that one is gone too, the album is empty, and there is nothing more to delete.

```text
one photo is both head and tail: NULL <- airport (2MB) -> NULL
delete_at_end on an empty album: underflow
```

## How deep the calls go

![one waiting call for each photo](images/how-deep-the-calls-go.svg)

*one waiting call for each photo*

The walks along the album are written with functions that call themselves, one call for each photo. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped. At the two ends there is no walk, and so no waiting calls at all.

```text
a walk keeps one call waiting for each node; inserting and deleting at the ends keeps none
counting a list of 1,000,000: the call stack overflowed and the operating system stopped the process
```

## One list, any type

![the same list, now with numbers](images/one-list-any-type.svg)

*the same list, now with numbers*

The list does not know that it holds photos. The same list can hold their sizes, which are plain numbers. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
the same list holding addresses of ints: NULL <- 4 <-> 5 <-> 6 -> NULL
```

## Fast at both ends

![O(1) at both ends](images/fast-at-both-ends.svg)

*O(1) at both ends*

What does it cost? Adding or taking away at either end is one step, in the best, the average and the worst case: O of one. That is what the second pointer buys.

```text
insert or delete at either end: 1 step in the best, average and worst case
```

## Slow to search

![O(n) to search](images/slow-to-search.svg)

*O(n) to search*

Searching is as slow as in any linked list: one step at best, five hundred on average among a thousand, and a thousand at worst. That is O of n. The space is two pointers for each photo instead of one. The recursive walks also need one waiting call for each photo. To sum up: a doubly linked list goes both ways, and is quick at both ends. It is used where things come and go at both sides, such as a browser's history.

```text
search, and delete by key, among 1,000: best 1, average 500.5, worst 1000 nodes
space: two pointers for each element instead of one, O(n); and O(n) of call stack for each walk
already in C: nothing; the standard library has no linked list
```

## Everything the demo prints

```text
A viewer that can only go forwards
  beach, harbour, blurry, sunset: next is one step
  with next pointers only, previous means walking again from the first photo

A pointer each way
  NULL <- beach (4MB) <-> harbour (5MB) <-> blurry (3MB) <-> sunset (6MB) -> NULL
  showing beach (4MB); next is harbour (5MB); previous is beach (4MB) again: 1 step each
  from the last photo back: sunset (6MB), blurry (3MB), harbour (5MB), beach (4MB)

The bad photo goes
  harbour and sunset now point at each other: NULL <- beach (4MB) <-> harbour (5MB) <-> sunset (6MB) -> NULL
  delete_at_end gives sunset (6MB): 1 step, because tail knows the node before it

Photos added anywhere
  airport first, lunch at position 2: NULL <- airport (2MB) <-> beach (4MB) <-> lunch (1MB) <-> harbour (5MB) -> NULL
  search finds lunch at 2, and blurry at -1
  newest first, with every pair of pointers swapped: NULL <- harbour (5MB) <-> lunch (1MB) <-> beach (4MB) <-> airport (2MB) -> NULL

The last photo
  one photo is both head and tail: NULL <- airport (2MB) -> NULL
  delete_at_end on an empty album: underflow

How deep the calls go
  a walk keeps one call waiting for each node; inserting and deleting at the ends keeps none
  counting a list of 1,000,000: the call stack overflowed and the operating system stopped the process

One list, any type
  the same list holding addresses of ints: NULL <- 4 <-> 5 <-> 6 -> NULL

Good days and bad days
  insert or delete at either end: 1 step in the best, average and worst case
  search, and delete by key, among 1,000: best 1, average 500.5, worst 1000 nodes
  space: two pointers for each element instead of one, O(n); and O(n) of call stack for each walk
  already in C: nothing; the standard library has no linked list
```

[Back to the project](../README.md)

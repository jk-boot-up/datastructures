# Fibonacci Heap, explained

**A satnav keeps finding better times, so a value must become smaller at almost no cost.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## The first times

![go on from the nearest town](images/the-first-times.svg)

*go on from the nearest town*

A satnav looks for the quickest way from Home to Dale. It keeps the best time it knows for each town. From Home, Ash takes four minutes, and Bay takes nine. It always goes on from the nearest town, and that is Ash.

```text
Home in 0: Ash takes 4
Home in 0: Bay takes 9
Ash in 4: Bay took 9, and this way takes 7
Ash in 4: Cove takes 12
Bay in 7: Cove took 12, and this way takes 9
Bay in 7: Dale takes 14
Cove in 9: Dale took 14, and this way takes 12
the quickest way to Dale takes 12 minutes
it always goes on from the nearest town, and it often finds a better time for a town it knows
so there are few removals, and very many times that become smaller, and those should be quick
```

## Better times are found

![three times, a time became smaller](images/better-times-are-found.svg)

*three times, a time became smaller*

From Ash, the way to Bay takes only three minutes more. So Bay takes seven, and not nine. Later, Cove and Dale also get better times. In the end, Dale takes twelve minutes. So a satnav needs a heap where times often become smaller. That happens much more often than taking one out, so it should cost almost nothing.

```text
Home in 0: Ash takes 4
Home in 0: Bay takes 9
Ash in 4: Bay took 9, and this way takes 7
Ash in 4: Cove takes 12
Bay in 7: Cove took 12, and this way takes 9
Bay in 7: Dale takes 14
Cove in 9: Dale took 14, and this way takes 12
the quickest way to Dale takes 12 minutes
it always goes on from the nearest town, and it often finds a better time for a town it knows
so there are few removals, and very many times that become smaller, and those should be quick
```

## A new time is a tree of its own

![a ring, and the smallest is remembered](images/a-new-time-is-a-tree-of-its-own.svg)

*a ring, and the smallest is remembered*

Let us look at such a heap. Nine times come in. Each one just joins the others in a ring, as a tree with a single node. Nothing is put in order. The heap only remembers which one is the smallest, the three.

```text
nine times come in, and each stands alone in a ring: 3 | 12 | 7 | 15 | 9 | 20 | 11 | 18 | 14
nothing is tidied up; the heap only remembers the smallest, 3
```

## Tidied up when the first one leaves

![seven joins, and one tree](images/tidied-up-when-the-first-one-leaves.svg)

*seven joins, and one tree*

Now the three leaves, and we need to find the next smallest one. So we tidy up. Trees with the same number of nodes right below the top are joined, and the larger top goes below the smaller one. After seven joins, one tree is left, and the seven is on top.

```text
3 leaves, and trees with equally many right below the top are joined, 7 times
as top(those below): 7(12 9(15) 11(20 14(18)))
```

## A time becomes smaller

![one cut, and a mark at the 11](images/a-time-becomes-smaller.svg)

*one cut, and a mark at the 11*

The satnav finds a better way, and the twenty becomes a six. That is less than the eleven above it, which is not allowed. We do not let it climb. We simply take it off, and it is a tree of its own. That is one cut. And we make a mark at the eleven: it has lost one.

```text
the 20 becomes a 6, which is less than the 11 above it, so it is taken off: 1 cut
6 | 7(12 9(15) 11*(14(18)))
the star says that the 11 has lost one
```

## Another one is taken off

![the 11 has lost a second one](images/another-one-is-taken-off.svg)

*the 11 has lost a second one*

Then the fourteen becomes a five. It is taken off as well, and the eighteen below it comes along.

```text
the 14 becomes a 5 and is taken off, and the 18 below it comes along
the 11 has now lost a second one, so it is taken off as well: 2 cuts
5(18) | 6 | 7(12 9(15)) | 11
so a tree always keeps many nodes for its height, and the numbers in the proof are the Fibonacci numbers
taken out one after another: 5, 6, 7, 9, 11, 12, 15, 18
```

## Nobody loses two

![two cuts, and four trees](images/nobody-loses-two.svg)

*two cuts, and four trees*

But now the eleven has lost two, and the rule is that nobody loses two. So the eleven is taken off too, and its mark is gone. Because of this rule, a tree always keeps many nodes for its height. The proof of that uses the Fibonacci numbers, and that is where the name comes from.

```text
the 14 becomes a 5 and is taken off, and the 18 below it comes along
the 11 has now lost a second one, so it is taken off as well: 2 cuts
5(18) | 6 | 7(12 9(15)) | 11
so a tree always keeps many nodes for its height, and the numbers in the proof are the Fibonacci numbers
taken out one after another: 5, 6, 7, 9, 11, 12, 15, 18
```

## Minutes and kilometres

![first the minutes, then the kilometres](images/minutes-and-kilometres.svg)

*first the minutes, then the kilometres*

The heap can hold any type that has an order. Here it holds ways, with minutes and kilometres. One way takes forty-five minutes, and the other one fifty. Then the other one becomes just as quick, and it is shorter. So now it is the best. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a heap of structs: the best is 45 min, 60 km
the other way is now just as quick, and shorter, so the best is 45 min, 38 km
```

## What it costs

![O(1) on average to make a value smaller](images/what-it-costs.svg)

*O(1) on average to make a value smaller*

What does it cost? One thousand times came in, with nothing to do. The first removal after that had to join nine hundred and ninety-four trees. Then each of the thousand became smaller, with less than one cut on average, and four at worst. So inserting, merging and seeing the first are O of one. Making a value smaller is O of one on average. Removing is O of log n on average, and O of n for a single one at worst. The space is O of n, but there are four pointers, a number and a mark for each element. So in real programs, a simpler heap is often quicker. To sum up: put off the work, but never let the trees become thin.

```text
1,000 times come in, with nothing to do; the first removal after that joins 994 trees
```

## Everything the demo prints

```text
A satnav looks for the quickest way
  Home in 0: Ash takes 4
  Home in 0: Bay takes 9
  Ash in 4: Bay took 9, and this way takes 7
  Ash in 4: Cove takes 12
  Bay in 7: Cove took 12, and this way takes 9
  Bay in 7: Dale takes 14
  Cove in 9: Dale took 14, and this way takes 12
  the quickest way to Dale takes 12 minutes
  it always goes on from the nearest town, and it often finds a better time for a town it knows
  so there are few removals, and very many times that become smaller, and those should be quick

A new time is a tree of its own
  nine times come in, and each stands alone in a ring: 3 | 12 | 7 | 15 | 9 | 20 | 11 | 18 | 14
  nothing is tidied up; the heap only remembers the smallest, 3

Tidied up when the first one leaves
  3 leaves, and trees with equally many right below the top are joined, 7 times
  as top(those below): 7(12 9(15) 11(20 14(18)))

A time becomes smaller
  the 20 becomes a 6, which is less than the 11 above it, so it is taken off: 1 cut
  6 | 7(12 9(15) 11*(14(18)))
  the star says that the 11 has lost one

Nobody loses two
  the 14 becomes a 5 and is taken off, and the 18 below it comes along
  the 11 has now lost a second one, so it is taken off as well: 2 cuts
  5(18) | 6 | 7(12 9(15)) | 11
  so a tree always keeps many nodes for its height, and the numbers in the proof are the Fibonacci numbers
  taken out one after another: 5, 6, 7, 9, 11, 12, 15, 18

Any element with an order
  a heap of structs: the best is 45 min, 60 km
  the other way is now just as quick, and shorter, so the best is 45 min, 38 km

Good days and bad days
  1,000 times come in, with nothing to do; the first removal after that joins 994 trees
  each of the 1,000 becomes smaller: best 0, average 0.6, worst 4 cuts
  all 1,000 are taken out: best 0, average 7.0, worst 564 trees joined
  first, insert and merge: O(1); decrease: O(1) on average over many
  remove_first: average O(log n) over many, worst O(n) for a single one
  space: O(n), but four pointers, a number and a mark for each element, so simpler heaps are often quicker
  already in C: nothing
```

[Back to the project](../README.md)

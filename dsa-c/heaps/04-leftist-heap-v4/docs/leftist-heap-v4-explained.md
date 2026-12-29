# Leftist Heap, explained

**Two hospitals merge their waiting lists: only two short sides are walked, and the rest is not touched.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Two waiting lists become one

![how do they become one list?](images/two-waiting-lists-become-one.svg)

*how do they become one list?*

Two hospitals each have a waiting list. The most urgent patient is called in first, and one is more urgent than nine. Tonight one hospital closes, and all its patients move to the other one. So two lists must become one. If the lists are heaps in arrays, the patients go in one by one. For one thousand patients, that is one thousand insertions.

```text
two hospitals call in the most urgent patient first, 1 before 9, and tonight one of them closes
all its patients move to the other one, and there must be one waiting list
a heap in an array would let them in one by one, and for 1,000 patients that is 1,000 insertions
```

## A heap with pointers

![North and South, the most urgent on top](images/a-heap-with-pointers.svg)

*North and South, the most urgent on top*

So we build the heap from nodes with pointers instead. North has four patients, and South has three. As in every heap, nobody is more urgent than the one above. So the most urgent patient is at the top: a four in North, and a three in South.

```text
North, as (left urgency right): (7 4 (9 5 -))
South: (8 3 6)
nobody is more urgent than the one above, as in every heap
```

## One side is always short

![the right sides are short](images/one-side-is-always-short.svg)

*the right sides are short*

There is one more rule. From any node, an empty place is never nearer on the left than on the right. So the tree leans to the left, and that is why it is called leftist. The way that always goes right is short. In North, it is only four and five. Even with a million patients, it has nineteen at most.

```text
the rule: an empty place is never nearer on the left than on the right
so whoever always goes right is soon at the end: with 1,000,000 patients, after 19 at most
```

## Only the right sides are walked

![3, then 4, then 5, then 6](images/only-the-right-sides-are-walked.svg)

*3, then 4, then 5, then 6*

Now we merge. We walk down the two right sides together, and the more urgent one always goes above. Three is before four, four is before six, and five is before six. That is three comparisons, and everything that hangs on the left just comes along.

```text
only the two right sides are walked, and the more urgent one goes above: 3 comparisons
(((9 5 6) 4 7) 3 8)
on the way back, where the right side has become the longer one, the two sides change places
```

## The sides change places

![the long side goes to the left again](images/the-sides-change-places.svg)

*the long side goes to the left again*

On the way back up, the rule is checked at each node. Where the right side has become the longer one, the two sides change places. That costs nothing but two pointers. And here is the one list, with all seven patients, and the three on top.

```text
only the two right sides are walked, and the more urgent one goes above: 3 comparisons
(((9 5 6) 4 7) 3 8)
on the way back, where the right side has become the longer one, the two sides change places
```

## A new patient

![a new patient is a heap of one](images/a-new-patient.svg)

*a new patient is a heap of one*

And now the nice part. Everything else is a merge too. A new patient arrives, with a two. One patient alone is a heap of one. So we merge it, with one comparison, and the two is on top.

```text
a new patient with a 2 is a heap of one, and is merged: 1 comparison, ((((9 5 6) 4 7) 3 8) 2 -)
2 is called in, and the two parts below are merged: 0 comparisons, (((9 5 6) 4 7) 3 8)
called in one after another: 3, 4, 5, 6, 7, 8, 9
```

## The first one is called in

![the two parts below are merged](images/the-first-one-is-called-in.svg)

*the two parts below are merged*

When the most urgent patient is called in, two parts are left below, a left one and a right one. Both are heaps. So we merge them, and we have one heap again. Called in one after another, the patients come out as three, four, five, six, seven, eight, nine.

```text
a new patient with a 2 is a heap of one, and is merged: 1 comparison, ((((9 5 6) 4 7) 3 8) 2 -)
2 is called in, and the two parts below are merged: 0 comparisons, (((9 5 6) 4 7) 3 8)
called in one after another: 3, 4, 5, 6, 7, 8, 9
```

## The merge calls itself

![one call for each step](images/the-merge-calls-itself.svg)

*one call for each step*

Here the merge is written so that it calls itself. The more urgent of the two tops stays above. Its right side is merged with the other heap, by the same method. When one of the two is empty, there is nothing left to do. There is one call for each step along the right sides. With two thousand patients that was fifteen calls at most, so the call stack cannot overflow.

```text
call stack: one call for each step along the right sides, 15 deep at most here, so it cannot overflow
```

## Whole patients in the heap

![ordered by the urgency](images/whole-patients-in-the-heap.svg)

*ordered by the urgency*

The heap can hold any type that has an order. Here it holds patients with a name and an urgency. Ann has a six, Ben a four, and Cat, from the other hospital, a two. So Cat is called in first. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a heap of structs, merged from two: Cat 2, then Ben 4, then Ann 6
```

## What it costs

![O(log n), even at worst](images/what-it-costs.svg)

*O(log n), even at worst*

What does it cost? Two lists of one thousand patients were merged with thirteen comparisons, instead of one thousand insertions. A new patient took five on average, and eight at worst. Calling one in took ten on average, and fourteen at worst. So merging, inserting and removing are all O of log n, even at worst, whatever the order of arrival. Seeing who is first is O of one. The price is space, two pointers and a number for each patient, which is O of n. To sum up: keep one side short, and do all the work there.

```text
two lists of 1,000 merged: 13 comparisons, instead of 1,000 insertions
```

## Everything the demo prints

```text
One of two hospitals closes
  two hospitals call in the most urgent patient first, 1 before 9, and tonight one of them closes
  all its patients move to the other one, and there must be one waiting list
  a heap in an array would let them in one by one, and for 1,000 patients that is 1,000 insertions

A heap with pointers
  North, as (left urgency right): (7 4 (9 5 -))
  South: (8 3 6)
  nobody is more urgent than the one above, as in every heap

One side is always short
  the rule: an empty place is never nearer on the left than on the right
  so whoever always goes right is soon at the end: with 1,000,000 patients, after 19 at most

The two lists are merged
  only the two right sides are walked, and the more urgent one goes above: 3 comparisons
  (((9 5 6) 4 7) 3 8)
  on the way back, where the right side has become the longer one, the two sides change places

Everything is a merge
  a new patient with a 2 is a heap of one, and is merged: 1 comparison, ((((9 5 6) 4 7) 3 8) 2 -)
  2 is called in, and the two parts below are merged: 0 comparisons, (((9 5 6) 4 7) 3 8)
  called in one after another: 3, 4, 5, 6, 7, 8, 9

Any element with an order
  a heap of structs, merged from two: Cat 2, then Ben 4, then Ann 6

Good days and bad days
  1,000 patients in a mixed order, each put in: best 0, average 5.1, worst 8 comparisons
  two lists of 1,000 merged: 13 comparisons, instead of 1,000 insertions
  the 2,000 called in, one after another: best 0, average 10.1, worst 14 comparisons
  first: O(1); merge, insert and remove_first: O(log n) at worst, whatever the order of arrival
  call stack: one call for each step along the right sides, 15 deep at most here, so it cannot overflow
  space: O(n), two pointers and one number for each patient, where a heap in an array needs neither
  already in C: nothing
```

[Back to the project](../README.md)

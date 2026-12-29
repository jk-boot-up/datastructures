# Interval Tree, explained

**The calendar of a meeting room: is it free, or does a new meeting clash with another?**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Is the room free?

![which meetings clash with a new one?](images/is-the-room-free.svg)

*which meetings clash with a new one?*

This is the calendar of a meeting room. A meeting lasts from one hour to another, such as from nine to ten. Somebody wants the room from twelve to thirteen. Is it free? In a list, every meeting must be looked at, because a long one may have started early and may still go on.

```text
a calendar holds the meetings of a room, such as 9-10, from nine to ten o'clock
before a new one goes in, somebody asks which meetings clash with it
in a list, every meeting has to be looked at, since a long one may have started early
```

## Start, and latest end

![small number: the latest end in this part](images/start-and-latest-end.svg)

*small number: the latest end in this part*

So we keep the meetings in a search tree, in the order of their start. Earlier ones are on the left, and later ones on the right. And each node knows one thing more: the latest end of all meetings in its part of the tree. It is the small number at its side. At the top it is eighteen, because the last meeting ends then.

```text
so keep them in a search tree, with earlier starts to the left and later ones to the right
and let each node know the latest end in its part, written here after a slash
((8-11 9-10/11 -) 11-12/18 (13-14 14-16/18 15-18))
```

## Whole parts left out

![all on the left has ended by 11](images/whole-parts-left-out.svg)

*all on the left has ended by 11*

Is the room free from twelve to thirteen? Look at the left part. Its latest end is eleven, so everything there is over before twelve. The whole part can be left out. On the right, the meetings start at thirteen or later. The room is free, after looking at only three of six.

```text
12-13: free, after looking at 3 meetings of 6
all to the left of 11-12 has ended by 11, so none of it was looked at
```

## A clash

![15-18 is still going on](images/a-clash.svg)

*15-18 is still going on*

And from sixteen to seventeen? The way leads to the right, and there is a meeting from fifteen to eighteen, so they clash. The one from fourteen to sixteen is no clash. It ends just when the new one would begin.

```text
16-17: clashes with 15-18, found after 3
14-16 is no clash: it ends just when the new meeting starts
```

## All clashes

![three meetings are in the way](images/all-clashes.svg)

*three meetings are in the way*

Sometimes one clash is not enough, and we want all of them. Somebody needs the room from ten to fourteen, and wants to ask everybody who is in the way. The search now goes into both sides, but still leaves out the parts that cannot matter. It finds three meetings.

```text
10-14 clashes with 8-11, 11-12, 13-14
```

## A meeting called off

![the latest ends are corrected on the way up](images/a-meeting-called-off.svg)

*the latest ends are corrected on the way up*

The last meeting is called off, and its node leaves the tree. The latest ends above it must be corrected, on the way back up to the top. Now it is sixteen everywhere. And the room is free from sixteen to seventeen.

```text
without 15-18, the latest ends above it are earlier: ((8-11 9-10/11 -) 11-12/16 (13-14 14-16/16 -))
now 16-17 is free
```

## Hours and minutes

![a clash of only fifteen minutes](images/hours-and-minutes.svg)

*a clash of only fifteen minutes*

Whole hours are not enough for a real calendar. Here a time has hours and minutes, and the tree only needs to know which of two times is earlier. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
whole hours are not enough, so a struct with hours and minutes takes their place
10:00-10:15 clashes with 9:30-10:15
10:00-10:30 clashes with 9:30-10:15, 10:15-11:00
```

## What it costs

![O(log n) on average](images/what-it-costs.svg)

*O(log n) on average*

What does it cost? Among one thousand meetings that were booked in a mixed order, twelve are looked at on average, and twenty three at worst. But if they were booked from first to last, the tree is one long line, and it can be all of them. So one clash is found in O of log n on average, and O of n at worst. The recursive form makes one call for each row, so a very long line would be dangerous for it. Turning the tree, as an A V L tree does, would repair that. The space is O of n. To sum up: one more number in each node tells us which parts we can skip.

```text
1,000 meetings booked in a mixed order: best 1, average 11.6, worst 23 meetings looked at
1,000 meetings booked from first to last: best 1, average 500.5, worst 1000 meetings looked at
in that order each one goes to the right of the last, and the tree is a line
one clash: best O(1), average O(log n), worst O(n); the same for insert and delete
all clashes: average O(k x log n) for k of them, worst O(n)
the turns of an AVL tree would keep it low, and make the worst case O(log n)
call stack: one call for each row, 1000 deep for the line; a much longer line would overflow it
space: O(n), one node for each meeting
already in C: nothing
```

## Everything the demo prints

```text
Is the room free?
  a calendar holds the meetings of a room, such as 9-10, from nine to ten o'clock
  before a new one goes in, somebody asks which meetings clash with it
  in a list, every meeting has to be looked at, since a long one may have started early

In order of the start
  so keep them in a search tree, with earlier starts to the left and later ones to the right
  and let each node know the latest end in its part, written here after a slash
  ((8-11 9-10/11 -) 11-12/18 (13-14 14-16/18 15-18))

Whole parts left out
  12-13: free, after looking at 3 meetings of 6
  all to the left of 11-12 has ended by 11, so none of it was looked at
  16-17: clashes with 15-18, found after 3
  14-16 is no clash: it ends just when the new meeting starts

Everybody to be asked
  10-14 clashes with 8-11, 11-12, 13-14

A meeting called off
  without 15-18, the latest ends above it are earlier: ((8-11 9-10/11 -) 11-12/16 (13-14 14-16/16 -))
  now 16-17 is free

Times of our own
  whole hours are not enough, so a struct with hours and minutes takes their place
  10:00-10:15 clashes with 9:30-10:15
  10:00-10:30 clashes with 9:30-10:15, 10:15-11:00

Good days and bad days
  1,000 meetings booked in a mixed order: best 1, average 11.6, worst 23 meetings looked at
  1,000 meetings booked from first to last: best 1, average 500.5, worst 1000 meetings looked at
  in that order each one goes to the right of the last, and the tree is a line
  one clash: best O(1), average O(log n), worst O(n); the same for insert and delete
  all clashes: average O(k x log n) for k of them, worst O(n)
  the turns of an AVL tree would keep it low, and make the worst case O(log n)
  call stack: one call for each row, 1000 deep for the line; a much longer line would overflow it
  space: O(n), one node for each meeting
  already in C: nothing
```

[Back to the project](../README.md)

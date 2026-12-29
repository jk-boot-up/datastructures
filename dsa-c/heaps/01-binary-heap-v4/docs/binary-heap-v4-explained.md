# Binary Heap, explained

**An emergency department: only the most urgent patient has to be found at once, so a little order is enough.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Who is seen next?

![the most urgent one sits at the end](images/who-is-seen-next.svg)

*the most urgent one sits at the end*

In an emergency department, every patient gets a number. One is the most urgent, and nine can wait. If people were seen in order of arrival, somebody very urgent might sit behind ten others. We could keep a list in perfect order, but then every new patient pushes others along. Is so much order really needed?

```text
in an emergency department, every patient gets a number: 1 is the most urgent, 9 can wait
in order of arrival, somebody with a 1 might sit behind ten with a 9
in a list kept in order, every new patient pushes others along, and in a big one that is slow
```

## Only the front matters

![nobody is more urgent than the one above](images/only-the-front-matters.svg)

*nobody is more urgent than the one above*

Nobody asks who is fifth in line. We only have to know who is first. So one simple rule is enough: nobody is more urgent than the one just above. Then the most urgent patient must be at the top. Six and five are not in order here, and that does not matter. This is a heap.

```text
nobody asks who is fifth; only who is first has to be known, so a little order is enough
the rule: nobody is more urgent than the one just above
5, 3, 8, 6, 4, 7 have arrived, row by row: 3 / 4 7 / 6 5 8
```

## The rows fit in an array

![above place i is place (i - 1) / 2](images/the-rows-fit-in-an-array.svg)

*above place i is place (i - 1) / 2*

Every row is full before the next one begins. So there are no gaps, and the rows can be written one after another in a simple array. No pointers are needed. Where is the one above? Take the place, subtract one, and divide by two. The five is at place four. That gives place one, and there is the four.

```text
every row is full before the next begins, so the rows fit in an array without gaps: [3, 4, 7, 6, 5, 8]
above place i is place (i - 1) / 2, and below it are places 2i + 1 and 2i + 2
the 5 is at place 4, so above it is place 1, the 4
```

## Climbing up

![two moves to the front](images/climbing-up.svg)

*two moves to the front*

A patient with a one comes in. The new one always starts at the end, below the seven. One is more urgent than seven, so they change places. It is also more urgent than three, and they change places too. After two moves, the one is at the top. A new patient never climbs higher than the tree is high.

```text
a 1 comes in at the end, below the 7, and climbs while it is more urgent than the one above
after 2 moves it is at the front: 1 / 4 3 / 6 5 8 7
```

## Sinking down

![the more urgent of the two comes up](images/sinking-down.svg)

*the more urgent of the two comes up*

The one is called in, and the top is empty. The last patient, the seven, is put there. That is too high, so it sinks. It changes places with the more urgent of the two below, which is the three. Below it now is only the eight, and there it stops. The next one is ready at the top.

```text
1 leaves, and the last one, 7, takes the empty place at the front
there it sinks, always changing places with the more urgent of the two below: 1 move
3 / 4 7 / 6 5 8
called in one after another: 3, 4, 5, 6, 7, 8
and once more: underflow
```

## Many at once

![from the last to the first, each one sinks](images/many-at-once.svg)

*from the last to the first, each one sinks*

A bus has had an accident, and seven people arrive together. They sit down in any order. The lowest row is left as it is. Then everybody above it sinks to the right place, beginning with the last of them. Most people are in the lower rows and hardly move, so this is quicker than letting them in one by one.

```text
seven people from one accident, as they come: 9 / 5 7 / 2 6 1 4
the lowest row is left as it is, and everybody above it sinks to the right place, from the last to the first
1 / 2 4 / 5 6 7 9
```

## One call for each row

![one call for each row](images/one-call-for-each-row.svg)

*one call for each row*

In this project, climbing is a function that calls itself. Am I more urgent than the one above? If so, change places, and ask again one row higher. One thousand patients make only ten rows, so there are never more than ten calls.

```text
call stack: one call for each row, 10 deep at most for 1,000 patients
```

## Patients with names

![Ben is first, then Cat, then Ann](images/patients-with-names.svg)

*Ben is first, then Cat, then Ann*

A real patient has a name as well. The heap only asks which of two patients comes first, and here this is decided by the urgency. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a heap of structs, ordered by urgency: Ben 2, then Cat 4, then Ann 6
```

## Coming in, and being called

![O(1) and O(log n)](images/coming-in-and-being-called.svg)

*O(1) and O(log n)*

What does it cost? A new patient climbs little more than one row on average, because most places are at the bottom. At worst it is all the rows: O of log n. When somebody is called in, the last one sinks nearly all the way, about seven rows. That is O of log n as well. And looking who is first is O of one.

```text
1,000 patients in a mixed order, each put in: best 0, average 1.2, worst 8 moves
and each called in: best 0, average 7.3, worst 9 moves
first: O(1); insert: O(1) on average, O(log n) at worst; remove_first: O(log n); all at once: O(n)
```

## All at once, and what it cannot do

![O(n) all at once](images/all-at-once-and-what-it-cannot-do.svg)

*O(n) all at once*

On a bad day, each patient is more urgent than all before. One by one, that makes nearly eight thousand moves for one thousand people. All at once, it is never more than one thousand. So building a heap at once is O of n. But a heap cannot find any other patient quickly, because only the front is in order. The space is O of n: one array. To sum up: when only the first one matters, do not sort the rest.

```text
1,000 who each are more urgent than all before: 7,987 moves one by one, and never more than 994 all at once
finding any other patient: O(n), because only the front is in order
space: O(n), one array and no pointers
already in C: nothing in the standard library
```

## Everything the demo prints

```text
Who is seen next?
  in an emergency department, every patient gets a number: 1 is the most urgent, 9 can wait
  in order of arrival, somebody with a 1 might sit behind ten with a 9
  in a list kept in order, every new patient pushes others along, and in a big one that is slow

Only the front has to be right
  nobody asks who is fifth; only who is first has to be known, so a little order is enough
  the rule: nobody is more urgent than the one just above
  5, 3, 8, 6, 4, 7 have arrived, row by row: 3 / 4 7 / 6 5 8

A tree without pointers
  every row is full before the next begins, so the rows fit in an array without gaps: [3, 4, 7, 6, 5, 8]
  above place i is place (i - 1) / 2, and below it are places 2i + 1 and 2i + 2
  the 5 is at place 4, so above it is place 1, the 4

Somebody very urgent
  a 1 comes in at the end, below the 7, and climbs while it is more urgent than the one above
  after 2 moves it is at the front: 1 / 4 3 / 6 5 8 7

The first is called in
  1 leaves, and the last one, 7, takes the empty place at the front
  there it sinks, always changing places with the more urgent of the two below: 1 move
  3 / 4 7 / 6 5 8
  called in one after another: 3, 4, 5, 6, 7, 8
  and once more: underflow

A whole bus at once
  seven people from one accident, as they come: 9 / 5 7 / 2 6 1 4
  the lowest row is left as it is, and everybody above it sinks to the right place, from the last to the first
  1 / 2 4 / 5 6 7 9

Any element with an order
  a heap of structs, ordered by urgency: Ben 2, then Cat 4, then Ann 6

Good days and bad days
  1,000 patients in a mixed order, each put in: best 0, average 1.2, worst 8 moves
  and each called in: best 0, average 7.3, worst 9 moves
  1,000 who each are more urgent than all before: 7,987 moves one by one, and never more than 994 all at once
  first: O(1); insert: O(1) on average, O(log n) at worst; remove_first: O(log n); all at once: O(n)
  finding any other patient: O(n), because only the front is in order
  call stack: one call for each row, 10 deep at most for 1,000 patients
  space: O(n), one array and no pointers
  already in C: nothing in the standard library
```

[Back to the project](../README.md)

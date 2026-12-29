# d-ary Heap, explained

**The same emergency department with four patients below each one instead of two: fewer rows, and a shorter climb.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## A long way up

![fewer rows, a shorter way](images/a-long-way-up.svg)

*fewer rows, a shorter way*

In a binary heap, nobody is more urgent than the one above, and below each patient there are two others. A million patients make twenty rows. Somebody very urgent comes in at the end, and has to climb them all. Can the way be made shorter?

```text
in a binary heap two patients are below each one, so a million patients make 20 rows
somebody very urgent, who comes in at the end, has to climb them all
```

## Four below each

![wider rows, and fewer of them](images/four-below-each.svg)

*wider rows, and fewer of them*

Yes. Let each patient have four others below, instead of two. The rule is the same as before: nobody is more urgent than the one above. But now the rows are wider, and there are fewer of them. A million patients make only eleven rows. This is a d-ary heap, where d is the number of ways down. Here d is four.

```text
nobody is more urgent than the one above, as before, but now four are below each
5, 3, 8, 6, 4, 7, 9, 2, 6 have arrived, row by row: 2 / 3 8 6 4 / 7 9 5 6
a million patients make 11 rows
above place i is place (i - 1) / 4, and below it are places 4i + 1 to 4i + 4
```

## Still one array

![above place i is place (i - 1) / 4](images/still-one-array.svg)

*above place i is place (i - 1) / 4*

The rows are still kept one after another in one array. Where is the one above? Take the place, subtract one, and divide by four. For place seven, that gives one. So above the five is the three.

```text
above place i is place (i - 1) / 4, and below it are places 4i + 1 to 4i + 4
```

## Climbing is cheaper

![one comparison in each row](images/climbing-is-cheaper.svg)

*one comparison in each row*

A one comes in at the end, and climbs past the eight and past the two. In each row it is compared with only one patient, the one above. So with fewer rows, climbing gets cheaper. Two comparisons, and the one is at the top.

```text
a 1 comes in at the end and climbs: 2 moves, 2 comparisons
1 / 3 2 6 4 / 7 9 5 6 8
only the one above is asked, so more ways down make climbing cheaper
```

## Sinking takes more care

![all four below are compared](images/sinking-takes-more-care.svg)

*all four below are compared*

The one is called in, and the last patient, the eight, takes the empty place. It has to sink. But first we must find the most urgent of the four below, and that needs more comparisons than with two. So the way down is shorter, but each step costs more.

```text
1 leaves, and the last one takes the empty place and sinks
in each row, the most urgent of the four below has to be found first: 1 move, 4 comparisons
2 / 3 8 6 4 / 7 9 5 6
```

## How many ways are best?

![comparisons for 1,000 patients](images/how-many-ways-are-best.svg)

*comparisons for 1,000 patients*

So how many ways down are best? The demo tried it with one thousand patients. With two ways, putting all in takes over two thousand comparisons, and with sixteen ways only half as many. But calling all in is cheapest with two or three, and with sixteen it is more than twice as much. If many come in and few are called, take more ways. Otherwise, three or four are a good choice.

```text
1,000 patients in a mixed order:
2 ways down: 10 rows, 2,234 comparisons to put all in, 14,952 to call all in
3 ways down: 7 rows, 1,711 comparisons to put all in, 14,931 to call all in
4 ways down: 6 rows, 1,537 comparisons to put all in, 16,312 to call all in
8 ways down: 5 rows, 1,304 comparisons to put all in, 22,789 to call all in
16 ways down: 4 rows, 1,184 comparisons to put all in, 36,394 to call all in
many more come in than are called: take more ways; as many: three or four are a good choice
```

## One call for each row

![one call for each row](images/one-call-for-each-row.svg)

*one call for each row*

In this project, climbing and sinking are functions that call themselves, once for each row. With four ways down, one thousand patients make only six rows. So there are never more than six calls.

```text
call stack: one call for each row, 6 deep at most for 1,000 patients
```

## Patients with names

![Ben is first, then Cat, then Ann](images/patients-with-names.svg)

*Ben is first, then Cat, then Ann*

As in every heap, the elements can be anything with an order. Here they are patients with a name, ordered by the urgency. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a heap of structs, ordered by urgency: Ben 2, then Cat 4, then Ann 6
```

## What it costs

![a short way up, or an easy way down](images/what-it-costs.svg)

*a short way up, or an easy way down*

What does it cost? With four ways down, a new patient climbs half a row on average, and four at worst. The last one sinks four rows on average, and five at worst. Looking who is first is O of one. Putting in is O of log n, divided by log d. Calling in is that number multiplied by d. The space is one array, O of n. And the four below a place lie side by side in memory, which a real computer reads very quickly. To sum up: the number of ways is a choice, between a short way up and an easy way down.

```text
four ways, 1,000 patients in a mixed order, each put in: best 0, average 0.5, worst 4 moves
and each called in: best 0, average 4.0, worst 5 moves
first: O(1); insert, with d ways: O(1) on average, O(log n / log d) at worst
remove_first: O(d x log n / log d), since d patients are compared in each row
space: O(n), one array and no pointers
the four below a place lie side by side in memory, which a real computer reads quickly
already in C: nothing in the standard library
```

## Everything the demo prints

```text
A long way up
  in a binary heap two patients are below each one, so a million patients make 20 rows
  somebody very urgent, who comes in at the end, has to climb them all

Four below each, instead of two
  nobody is more urgent than the one above, as before, but now four are below each
  5, 3, 8, 6, 4, 7, 9, 2, 6 have arrived, row by row: 2 / 3 8 6 4 / 7 9 5 6
  a million patients make 11 rows
  above place i is place (i - 1) / 4, and below it are places 4i + 1 to 4i + 4

Somebody very urgent
  a 1 comes in at the end and climbs: 2 moves, 2 comparisons
  1 / 3 2 6 4 / 7 9 5 6 8
  only the one above is asked, so more ways down make climbing cheaper

The first is called in
  1 leaves, and the last one takes the empty place and sinks
  in each row, the most urgent of the four below has to be found first: 1 move, 4 comparisons
  2 / 3 8 6 4 / 7 9 5 6

How many ways are best?
  1,000 patients in a mixed order:
  2 ways down: 10 rows, 2,234 comparisons to put all in, 14,952 to call all in
  3 ways down: 7 rows, 1,711 comparisons to put all in, 14,931 to call all in
  4 ways down: 6 rows, 1,537 comparisons to put all in, 16,312 to call all in
  8 ways down: 5 rows, 1,304 comparisons to put all in, 22,789 to call all in
  16 ways down: 4 rows, 1,184 comparisons to put all in, 36,394 to call all in
  many more come in than are called: take more ways; as many: three or four are a good choice

Any element with an order
  a heap of structs, ordered by urgency: Ben 2, then Cat 4, then Ann 6

Good days and bad days
  four ways, 1,000 patients in a mixed order, each put in: best 0, average 0.5, worst 4 moves
  and each called in: best 0, average 4.0, worst 5 moves
  first: O(1); insert, with d ways: O(1) on average, O(log n / log d) at worst
  remove_first: O(d x log n / log d), since d patients are compared in each row
  call stack: one call for each row, 6 deep at most for 1,000 patients
  space: O(n), one array and no pointers
  the four below a place lie side by side in memory, which a real computer reads quickly
  already in C: nothing in the standard library
```

[Back to the project](../README.md)

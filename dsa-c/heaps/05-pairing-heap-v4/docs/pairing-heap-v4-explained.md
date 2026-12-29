# Pairing Heap, explained

**A help desk: a new request takes one comparison, and the tidying up waits until one is answered.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Do as little as possible

![which one is next?](images/do-as-little-as-possible.svg)

*which one is next?*

A help desk gets requests all day. Each one has some minutes left until it must be answered, and the one with the fewest minutes is next. Requests pour in, so taking one in must be quick. The idea is a little lazy: do as little as possible now, and tidy up only when a request is answered.

```text
each request has some minutes left until it must be answered, and the one with the fewest is next
requests pour in all the time, so taking one in must be quick
the idea: do as little as possible now, and tidy up only when a request is answered
```

## A new request goes above

![one comparison](images/a-new-request-goes-above.svg)

*one comparison*

There are two requests, with five and eight minutes. The five is on top, and the eight hangs below it. Now one with three minutes comes in. It is compared with the top only. Three is less than five, so the three goes above, and everything else hangs below it.

```text
requests with 5 and 8 minutes, as top(those below): 5(8)
one with 3 minutes comes in, is compared with the top, and goes above it: 3(5(8))
9, 6 and 7 come in, and each is hung below the 3: 3(7 6 9 5(8))
```

## Or it goes below

![one comparison each](images/or-it-goes-below.svg)

*one comparison each*

Three more come in: nine, six and seven. Each is compared with the top, and each is larger than three. So each is hung below the three. There is no order between them yet. A node may have as many nodes below it as it likes.

```text
requests with 5 and 8 minutes, as top(those below): 5(8)
one with 3 minutes comes in, is compared with the top, and goes above it: 3(5(8))
9, 6 and 7 come in, and each is hung below the 3: 3(7 6 9 5(8))
```

## Two desks become one

![one comparison again](images/two-desks-become-one.svg)

*one comparison again*

A second desk closes, and its requests move here. The two tops are compared, a three and a four. The four is larger, so it is hung below the three, with all that belongs to it. One comparison, and the two heaps are one. It would be just as quick with a million requests.

```text
the other desk: 4(10)
the two tops are compared, and that is all: 1 comparison
3(4(10) 7 6 9 5(8))
```

## The first one leaves a row

![five nodes without a top](images/the-first-one-leaves-a-row.svg)

*five nodes without a top*

Now a request is answered: the three. What is left is a row of five nodes, and nobody knows which one is the smallest. This is where the work is done that was put off before.

```text
3 is answered, and 4, 7, 6, 9 and 5 are left in a row
first in pairs: 4 with 7, 6 with 9, and 5 stays alone
then from the last pair to the first: 5 with 6, and 4 with 5
4 comparisons, and the row is short again: 4(5(6(9) 8) 7 10)
```

## First in pairs

![two comparisons](images/first-in-pairs.svg)

*two comparisons*

First, they are joined in pairs, from left to right. Four with seven, and the seven goes below. Six with nine, and the nine goes below. The five stays alone. That is what gave the pairing heap its name.

```text
3 is answered, and 4, 7, 6, 9 and 5 are left in a row
first in pairs: 4 with 7, 6 with 9, and 5 stays alone
then from the last pair to the first: 5 with 6, and 4 with 5
4 comparisons, and the row is short again: 4(5(6(9) 8) 7 10)
```

## Then all together

![two more comparisons, and a shorter row](images/then-all-together.svg)

*two more comparisons, and a shorter row*

Then the pairs are joined, from the last one to the first. The five and the six: the six goes below. Then the four and the five: the five goes below. The four is on top. It took four comparisons in all. And the row below the top is shorter now: three nodes instead of five.

```text
3 is answered, and 4, 7, 6, 9 and 5 are left in a row
first in pairs: 4 with 7, 6 with 9, and 5 stays alone
then from the last pair to the first: 5 with 6, and 4 with 5
4 comparisons, and the row is short again: 4(5(6(9) 8) 7 10)
```

## One after another

![always the smallest first](images/one-after-another.svg)

*always the smallest first*

The others are answered in the right order: four, five, six, seven, eight, nine, ten.

```text
4, 5, 6, 7, 8, 9, 10
```

## The joining calls itself

![one call for each pair](images/the-joining-calls-itself.svg)

*one call for each pair*

Here the joining is written so that it calls itself. It joins the first two nodes, and leaves the rest of the row to the next call. So there is one call for each pair, and for the first answer after one thousand requests, that was three hundred and thirty-nine calls. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a row of one million it is full, and the program is stopped.

```text
call stack: one call for each pair, so 339 deep for the first of 1,000
```

## Whole requests in the heap

![ordered by the minutes](images/whole-requests-in-the-heap.svg)

*ordered by the minutes*

The heap can hold any type that has an order. Here it holds requests with a name and the minutes that are left. Ben has five minutes, Cat ten, and Ann twenty. So Ben is answered first. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a heap of structs: Ben 5, then Cat 10, then Ann 20
```

## What it costs

![O(1) to take in, O(log n) on average to answer](images/what-it-costs.svg)

*O(1) to take in, O(log n) on average to answer*

What does it cost? Taking in a request, seeing the first one, and merging two heaps are O of one, always. Answering is where the work is. After one thousand requests, the first answer took six hundred and seventy-eight comparisons. But then the row was short, and over all one thousand answers it was eleven on average. So removing is O of log n on average, and O of n for a single one at worst. The space is O of n, two pointers for each request. To sum up: be quick when things come in, and tidy up only when you have to.

```text
call stack: one call for each pair, so 339 deep for the first of 1,000
1,000 requests come in, in a mixed order: 1 comparison each, and none for the first
the first answer after that tidies up everything: 678 comparisons
all 1,000 answers: best 0, average 11.0, worst 678 comparisons
first, insert and merge: O(1), always
remove_first: average O(log n) over many answers, worst O(n) for a single one
a row of 1,000,000: the call stack overflowed and the operating system stopped the process
space: O(n), two pointers for each request
already in C: nothing
```

## Everything the demo prints

```text
A help desk on a busy day
  each request has some minutes left until it must be answered, and the one with the fewest is next
  requests pour in all the time, so taking one in must be quick
  the idea: do as little as possible now, and tidy up only when a request is answered

A new request is one comparison
  requests with 5 and 8 minutes, as top(those below): 5(8)
  one with 3 minutes comes in, is compared with the top, and goes above it: 3(5(8))
  9, 6 and 7 come in, and each is hung below the 3: 3(7 6 9 5(8))

Two desks become one
  the other desk: 4(10)
  the two tops are compared, and that is all: 1 comparison
  3(4(10) 7 6 9 5(8))

The first one leaves a row
  3 is answered, and 4, 7, 6, 9 and 5 are left in a row
  first in pairs: 4 with 7, 6 with 9, and 5 stays alone
  then from the last pair to the first: 5 with 6, and 4 with 5
  4 comparisons, and the row is short again: 4(5(6(9) 8) 7 10)

Answered one after another
  4, 5, 6, 7, 8, 9, 10

Any element with an order
  a heap of structs: Ben 5, then Cat 10, then Ann 20

Good days and bad days
  call stack: one call for each pair, so 339 deep for the first of 1,000
  1,000 requests come in, in a mixed order: 1 comparison each, and none for the first
  the first answer after that tidies up everything: 678 comparisons
  all 1,000 answers: best 0, average 11.0, worst 678 comparisons
  first, insert and merge: O(1), always
  remove_first: average O(log n) over many answers, worst O(n) for a single one
  a row of 1,000,000: the call stack overflowed and the operating system stopped the process
  space: O(n), two pointers for each request
  already in C: nothing
```

[Back to the project](../README.md)

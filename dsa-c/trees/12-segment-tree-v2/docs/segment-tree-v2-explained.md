# Segment Tree, explained

**Rain between any two days: sums of pairs, and of pairs of pairs, are kept ready, so a few of them give any answer.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## How much rain?

![from day 1 to day 6](images/how-much-rain.svg)

*from day 1 to day 6*

A weather station writes down the rain of each day. How much fell from day one to day six? We count from zero, as programmers do. Adding six numbers is easy. But for a whole year, and for thousands of such questions, it is a lot of adding. Running totals would answer at once. But when one day is corrected, every total after it is wrong.

```text
a weather station writes down the rain of each day, in millimetres: 3 0 5 2 8 1 0 4
how much fell from day 1 to day 6, counting from 0? adding up six numbers is easy
for a whole year, and thousands of such questions, it is a lot of adding
running totals answer at once, but one corrected day changes every total after it
```

## Pairs, and pairs of pairs

![each number is the sum of the two below it](images/pairs-and-pairs-of-pairs.svg)

*each number is the sum of the two below it*

So we keep some sums ready. The days are in the lowest row. Above each two days stands their sum. Above each two of those sums stands their sum again. And at the top is the rain of all eight days, twenty three. This is a segment tree. Each number stands for a segment, a stretch of days.

```text
the days:         3 0 5 2 8 1 0 4
two days each:    3 7 9 4
four days each:   10 13
all eight:        23
```

## Only four sums

![day 1, days 2 and 3, days 4 and 5, day 6](images/only-four-sums.svg)

*day 1, days 2 and 3, days 4 and 5, day 6*

Now, how much fell from day one to day six? Take the largest ready pieces that fit. Day one alone, days two and three together, days four and five together, and day six alone. Four numbers instead of six. For the second half of the days, one number is enough, because that sum is ready.

```text
sum from 1 to 6: 16, from 4 sums: day 1, days 2 and 3, days 4 and 5, day 6
sum from 4 to 7: 13, from 1: the second half is ready
```

## A correction

![one number changes in each row](images/a-correction.svg)

*one number changes in each row*

Then somebody finds a mistake. On day two it was seven, not five. Which sums change? Only those above day two: one number in each row. The other sums do not contain that day, and stay as they are.

```text
day 2 was 7, not 5, so one number changes in each row
the days:         3 0 7 2 8 1 0 4
two days each:    3 9 9 4
four days each:   12 13
all eight:        25
sum from 1 to 6: 18
```

## The wettest day

![the larger of each pair](images/the-wettest-day.svg)

*the larger of each pair*

The same tree can answer another question. Keep the larger of each pair, instead of the sum. Then the wettest day in any stretch is found by the same steps. Running totals cannot do this, because a largest value cannot be taken away again.

```text
keep the largest of each pair as well, and the same steps find it
largest from 0 to 3: 7, largest from 0 to 7: 8
running totals cannot do this: a largest value cannot be taken away again
```

## Asking the two halves

![one call for each row](images/asking-the-two-halves.svg)

*one call for each row*

In this project, a question is answered by a function that calls itself. If the stretch is ready, it returns the sum. If not, it asks the left half and the right half, and adds the two answers. The calls go down one row each time, so for a whole year only ten are waiting.

```text
call stack: one call for each row, 10 deep for a year
```

## What it costs

![O(log n) for a question and for a change](images/what-it-costs.svg)

*O(log n) for a question and for a change*

What does it cost? For a year of three hundred and sixty five days, all possible questions were asked. Adding up the days takes one hundred and twenty two numbers on average. The tree takes six, and never more than fourteen. So a question is O of log n, and so is a correction. The space is O of n. To sum up: keep the sums of growing pieces ready, and both questions and changes are quick.

```text
all 66795 questions about a year of 365 days
adding up the days: best 1, average 122.3, worst 365 numbers added
with the tree: best 1, average 6.4, worst 14 numbers added
sum and largest: best O(1), average and worst O(log n)
set: always O(log n), one number in each of the 10 rows; building: O(n)
space: O(n), here 1024 sums for 365 days, since the lowest row has 512 places
already in C: nothing
```

## Everything the demo prints

```text
Rain between any two days
  a weather station writes down the rain of each day, in millimetres: 3 0 5 2 8 1 0 4
  how much fell from day 1 to day 6, counting from 0? adding up six numbers is easy
  for a whole year, and thousands of such questions, it is a lot of adding
  running totals answer at once, but one corrected day changes every total after it

Sums of pairs, and pairs of those
  the days:         3 0 5 2 8 1 0 4
  two days each:    3 7 9 4
  four days each:   10 13
  all eight:        23

A few ready sums make the answer
  sum from 1 to 6: 16, from 4 sums: day 1, days 2 and 3, days 4 and 5, day 6
  sum from 4 to 7: 13, from 1: the second half is ready

A correction
  day 2 was 7, not 5, so one number changes in each row
  the days:         3 0 7 2 8 1 0 4
  two days each:    3 9 9 4
  four days each:   12 13
  all eight:        25
  sum from 1 to 6: 18

The wettest day
  keep the largest of each pair as well, and the same steps find it
  largest from 0 to 3: 7, largest from 0 to 7: 8
  running totals cannot do this: a largest value cannot be taken away again

Good days and bad days
  all 66795 questions about a year of 365 days
  adding up the days: best 1, average 122.3, worst 365 numbers added
  with the tree: best 1, average 6.4, worst 14 numbers added
  sum and largest: best O(1), average and worst O(log n)
  set: always O(log n), one number in each of the 10 rows; building: O(n)
  call stack: one call for each row, 10 deep for a year
  space: O(n), here 1024 sums for 365 days, since the lowest row has 512 places
  already in C: nothing
```

[Back to the project](../README.md)

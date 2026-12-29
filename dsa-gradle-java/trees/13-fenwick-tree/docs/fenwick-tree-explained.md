# Fenwick Tree, explained

**Steps counted by a watch: each entry covers only the last few days, so totals and changes are both quick.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## How far so far?

![one late walk changes six totals](images/how-far-so-far.svg)

*one late walk changes six totals*

A watch counts steps, in thousands, on each of eight days. How many were made up to day seven? With running totals, the answer is ready at once. But then a walk is added late, to day three. Now the total of day three is wrong, and of every day after it. Six numbers must be changed.

```text
a watch counts steps, in thousands, on each of eight days: 4 7 3 6 5 8 2 9
running totals say at once how far it was up to any day: 4 11 14 20 25 33 35 44
but a walk that is added late to day 3 changes six of them
```

## Totals of a few days

![each entry covers the days of its bar](images/totals-of-a-few-days.svg)

*each entry covers the days of its bar*

So let each entry cover only some days, not all. In the picture, a long bar is an entry that covers many days, and the number stands at the end of its bar. Entries one, three, five and seven cover one day. Two and six cover two. Four covers four days, and eight covers all eight. This is a Fenwick tree. In memory it is only one simple array of eight numbers.

```text
so let each entry cover only the last few days: 4 11 3 20 5 13 2 44
entries 1, 3, 5 and 7 cover one day, 2 and 6 cover two, 4 covers four, and 8 all eight
the rule: the largest power of two that divides the number of the day
```

## Three bars make a total

![2 and 13 and 20 make 35](images/three-bars-make-a-total.svg)

*2 and 13 and 20 make 35*

How many steps up to day seven? Start at entry seven, which covers only that day. Before it comes entry six, for days five and six. Before that comes entry four, for the first four days. Two, thirteen and twenty: that makes thirty five. For the days from three to six, take the total of day six, and subtract the total of day two.

```text
total(7) = 35, from 3 entries: 7 covers day 7, 6 covers days 5 and 6, 4 covers days 1 to 4
sum(3, 6) = 22: the total of day 6 without the total of day 2
```

## A walk added late

![only three entries cover day 3](images/a-walk-added-late.svg)

*only three entries cover day 3*

Now the late walk, two thousand steps on day three. Which entries cover day three? Entry three itself, entry four, and entry eight. Three numbers change, and not six. All the others know nothing about that day.

```text
two thousand more on day 3 changes 3 entries, 3, 4 and 8: 4 11 5 22 5 13 2 46
total(7) = 37
```

## When was the goal reached?

![thirty thousand, on day 6](images/when-was-the-goal-reached.svg)

*thirty thousand, on day 6*

On which day were thirty thousand steps reached? Start with the longest bar, and go to shorter ones, and take each that does not go too far. After day five it is twenty seven thousand, and after day six it is thirty five. So it was on day six.

```text
30 thousand steps were reached on day 6: 27 after day 5, 35 after day 6
```

## What it costs

![O(log n) for both](images/what-it-costs.svg)

*O(log n) for both*

What does it cost? In a year, one late change to the running totals means one hundred and eighty three numbers on average. Here it is five, and never more than nine. A total needs about four entries. So both are O of log n. The space is O of n, only one number for each day. It cannot find the best day of a week, though, because a largest value cannot be taken away again. To sum up: when totals are often asked and numbers often change, this small array does both quickly.

```text
a year of 365 days, asked and changed on each day
running totals, one change: best 1, average 183.0, worst 365 numbers changed
this tree, one change: best 1, average 4.6, worst 9 entries changed
this tree, one total: best 1, average 4.1, worst 8 entries read, where running totals read 1
add and total: best O(1), average and worst O(log n)
space: O(n), one number for each day, and one more that is not used
it cannot find the best day of a week: a largest value cannot be taken away again
already in Java: nothing; Arrays.parallelPrefix only makes plain running totals
```

## Everything the demo prints

```text
How far so far?
  a watch counts steps, in thousands, on each of eight days: 4 7 3 6 5 8 2 9
  running totals say at once how far it was up to any day: 4 11 14 20 25 33 35 44
  but a walk that is added late to day 3 changes six of them

Totals of a few days each
  so let each entry cover only the last few days: 4 11 3 20 5 13 2 44
  entries 1, 3, 5 and 7 cover one day, 2 and 6 cover two, 4 covers four, and 8 all eight
  the rule: the largest power of two that divides the number of the day

The total up to a day
  total(7) = 35, from 3 entries: 7 covers day 7, 6 covers days 5 and 6, 4 covers days 1 to 4
  sum(3, 6) = 22: the total of day 6 without the total of day 2

A walk added late
  two thousand more on day 3 changes 3 entries, 3, 4 and 8: 4 11 5 22 5 13 2 46
  total(7) = 37

When was the goal reached?
  30 thousand steps were reached on day 6: 27 after day 5, 35 after day 6

Good days and bad days
  a year of 365 days, asked and changed on each day
  running totals, one change: best 1, average 183.0, worst 365 numbers changed
  this tree, one change: best 1, average 4.6, worst 9 entries changed
  this tree, one total: best 1, average 4.1, worst 8 entries read, where running totals read 1
  add and total: best O(1), average and worst O(log n)
  space: O(n), one number for each day, and one more that is not used
  it cannot find the best day of a week: a largest value cannot be taken away again
  already in Java: nothing; Arrays.parallelPrefix only makes plain running totals
```

[Back to the project](../README.md)

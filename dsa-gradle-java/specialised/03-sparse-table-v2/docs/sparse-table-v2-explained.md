# Sparse Table, explained

**The coldest day in any range of a year, always after two looks.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## The coldest day from here to there

![which is the lowest from day 1 to day 6?](images/the-coldest-day-from-here-to-there.svg)

*which is the lowest from day 1 to day 6?*

Somebody has written down the temperature of each day. Here are eight days. Which was the coldest from day one to day six? We could read all these days, one after another. But there will be many such questions, about long ranges too. So let us prepare something.

```text
eight days, 0 to 7, and their temperatures in degrees: 5 3 6 1 4 2 7 3
which was the coldest from day 1 to day 6? and from day 4 to day 7? many such questions will come
to read all days of the range each time takes long when the range is long
```

## Answers for two days

![the lower one of 5 and 3](images/answers-for-two-days.svg)

*the lower one of 5 and 3*

We work out some answers before anybody asks. The first row is just the days. In the second row is the lower one of each two days in a row. Five and three: that is three. Three and six: three. Six and one: one. And so on.

```text
the lowest temperature of each 1, 2, 4 and 8 days in a row:
1 day:  5 3 6 1 4 2 7 3
2 days: 3 3 1 1 2 2 3
4 days: 1 1 1 1 2
8 days: 1
each answer is the lower one of two answers in the row before, so no day is read again
```

## Then four, then eight

![four days are two times two days](images/then-four-then-eight.svg)

*four days are two times two days*

The next row is for four days in a row. We do not read four days for that. We take two answers from the row before, for two days each. So here it is the lower one of three and one. The last row is for all eight days. Each call makes one row, and leaves the other rows to the next call.

```text
the lowest temperature of each 1, 2, 4 and 8 days in a row:
1 day:  5 3 6 1 4 2 7 3
2 days: 3 3 1 1 2 2 3
4 days: 1 1 1 1 2
8 days: 1
each answer is the lower one of two answers in the row before, so no day is read again
```

## Two answers are enough

![days 1 to 4, and days 3 to 6](images/two-answers-are-enough.svg)

*days 1 to 4, and days 3 to 6*

Now the question: day one to day six. That is six days, and there is no row for six. But there is a row for four. We take the four days that begin with day one, and the four days that end with day six. Together they cover the whole range. The lower one of the two answers is one degree, on day three. Two looks, and we are done.

```text
so the coldest was day 3, after 2 looks
```

## Some days are in both

![looking twice does no harm](images/some-days-are-in-both.svg)

*looking twice does no harm*

But wait, day three and day four are in both ranges! That does no harm. If we look at a day twice, the coldest day is still the coldest. For a sum, it would be wrong, because these days would count twice. So this only works for questions like the lowest, or the highest.

```text
day 1 to day 6 are six days, and there is no row for six, but there is one for four
take the four days from day 1 on, 1 to 4: 1 degrees
and the four days up to day 6, 3 to 6: 1 degrees
so the coldest was day 3, after 2 looks
the days 3 and 4 are in both, and that does no harm: the coldest stays the coldest
for a sum it would be wrong, because these days would count twice
```

## A whole year

![nine rows for a year](images/a-whole-year.svg)

*nine rows for a year*

For a whole year, the table has nine rows. The first row has all three hundred and sixty-five days, and the last one has ranges of two hundred and fifty-six days. That is less than three thousand entries. Which was the coldest day of the whole year? Again, only two looks.

```text
the table for it has 9 rows, and 2,783 entries
```

## What it costs

![always O(1)](images/what-it-costs.svg)

*always O(1)*

What does it cost? Every question takes two looks, at best, on average and at worst. So that is always O of one. To read all days of the range would take ninety-five looks on average, and up to three hundred and forty-six. To make the table is O of N times log N, and it takes as much space. There is one call for each row, so the call stack cannot overflow. And there is a price: when one temperature changes, the table has to be made again. To sum up: work out a few answers before, and put any other answer together from two of them.

```text
1,000 ranges of the year, with the table: best 2, average 2.0, worst 2 looks
and to read all days of these ranges: best 1, average 95.2, worst 346 looks
coldestDay: always O(1), however long the range is
to make the table: always O(n log n), and so is its space
call stack: one call for each row and one to stop, 10 deep for a year, so it cannot overflow
the price: when one temperature changes, the table has to be made again
already in Java: nothing
```

## Everything the demo prints

```text
The coldest day from here to there
  eight days, 0 to 7, and their temperatures in degrees: 5 3 6 1 4 2 7 3
  which was the coldest from day 1 to day 6? and from day 4 to day 7? many such questions will come
  to read all days of the range each time takes long when the range is long

Work out some answers before
  the lowest temperature of each 1, 2, 4 and 8 days in a row:
    1 day:  5 3 6 1 4 2 7 3
    2 days: 3 3 1 1 2 2 3
    4 days: 1 1 1 1 2
    8 days: 1
  each answer is the lower one of two answers in the row before, so no day is read again

Two answers are enough
  day 1 to day 6 are six days, and there is no row for six, but there is one for four
  take the four days from day 1 on, 1 to 4: 1 degrees
  and the four days up to day 6, 3 to 6: 1 degrees
  so the coldest was day 3, after 2 looks
  the days 3 and 4 are in both, and that does no harm: the coldest stays the coldest
  for a sum it would be wrong, because these days would count twice

A whole year
  the coldest of the 91 days from day 90 to day 180: day 93 with 5 degrees, after 2 looks
  the coldest of the whole year: day 358 with -8 degrees, after 2 looks again
  the table for it has 9 rows, and 2,783 entries

Good days and bad days
  1,000 ranges of the year, with the table: best 2, average 2.0, worst 2 looks
  and to read all days of these ranges: best 1, average 95.2, worst 346 looks
  coldestDay: always O(1), however long the range is
  to make the table: always O(n log n), and so is its space
  call stack: one call for each row and one to stop, 10 deep for a year, so it cannot overflow
  the price: when one temperature changes, the table has to be made again
  already in Java: nothing
```

[Back to the project](../README.md)

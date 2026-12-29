# Static Array, explained

**A week of temperatures in one block of memory: any day is reached in one step, but the block never grows.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## A week in one array

![seven readings, ten places](images/a-week-in-one-array.svg)

*seven readings, ten places*

An array keeps many values side by side, in one block of memory. This one holds a week of temperatures, from Monday to Sunday. It has ten places, and seven are in use. Any of them can be reached in a single step, because the computer calculates where it is.

```text
[21, 23, 19, 25, 24, 22, 20]
sum(from Monday) = 21 + sum(from Tuesday), and so on until no days are left: 0
sum() = 154, with 8 calls waiting on the call stack at the deepest point
```

## The total, one day at a time

![seven days, seven calls that wait](images/the-total-one-day-at-a-time.svg)

*seven days, seven calls that wait*

How can we add up the week without a loop? The total from Monday is Monday's temperature, plus the total from Tuesday. The total from Tuesday is Tuesday's temperature, plus the total from Wednesday. The function calls itself for a shorter and shorter week, until no days are left. This is called recursion. Each call waits for the answer of the next one.

```text
sum() = 154, with 8 calls waiting on the call stack at the deepest point
```

## The hottest day

![six comparisons for seven days](images/the-hottest-day.svg)

*six comparisons for seven days*

Which day was the hottest? Nobody knows in advance, so every reading is looked at once, and the hottest so far is remembered. That takes six comparisons for seven days, and the answer is Thursday.

```text
find_max() = index 3, 25 C, after 6 comparisons
```

## One after another

![linear search: five comparisons](images/one-after-another.svg)

*linear search: five comparisons*

Now we look for a day with twenty four degrees. In a week that is in no special order, there is only one way: look at Monday, then Tuesday, and go on until it is found. Here it takes five comparisons. This is called linear search.

```text
linear search: index 4 after 5 comparisons
```

## Half of it at a time

![binary search: two comparisons](images/half-of-it-at-a-time.svg)

*binary search: two comparisons*

If the readings are sorted from cold to hot, there is a faster way. Begin in the middle. Twenty two is too cold, so everything to the left is too cold as well, and half of the array is ruled out at once. The middle of the rest is twenty four, and we have it, after two comparisons. This is binary search. For a million readings, it needs only about twenty.

```text
binary search: index 5 after 2 comparisons, because each one halves what is left
```

## Making room

![five readings move to the right](images/making-room.svg)

*five readings move to the right*

A reading was forgotten, and it belongs at place number two. But the readings stand shoulder to shoulder. So the last one moves one place to the right, then the one before it, and so on, until the place is free. Five readings move, for one that is added.

```text
insert_at(2) shifts 5, one call each
[21, 23, 18, 19, 25, 24, 22, 20]
delete_at(0) shifts 7, one call each
[23, 18, 19, 25, 24, 22, 20]
reverse() makes 3 swaps, from the ends inward
[20, 22, 24, 25, 19, 18, 23]
```

## Closing a gap

![seven readings move to the left](images/closing-a-gap.svg)

*seven readings move to the left*

The first reading was wrong, and is taken out. An array has no holes, so all seven readings behind it move one place to the left. The nearer to the front we add or take out, the more has to move.

```text
insert_at(2) shifts 5, one call each
[21, 23, 18, 19, 25, 24, 22, 20]
delete_at(0) shifts 7, one call each
[23, 18, 19, 25, 24, 22, 20]
reverse() makes 3 swaps, from the ends inward
[20, 22, 24, 25, 19, 18, 23]
```

## No room left

![the capacity never changes](images/no-room-left.svg)

*the capacity never changes*

Three more days come in, and all ten places are taken. The next reading has nowhere to go. The size of this array was chosen at the beginning, and it never changes. That is why it is called a static array. The program must say no, and it must not write past the end.

```text
insert_at with 10 of 10 in use: overflow: the array is full
```

## A million readings

![halving keeps the stack of calls small](images/a-million-readings.svg)

*halving keeps the stack of calls small*

Every loop can be written as a function that calls itself. But is it wise? Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped. Binary search is different. A million can be halved only about twenty times, so only twenty calls wait. Recursion is fine when the calls are few, and long arrays are walked with loops.

```text
binary search: at most 20 calls deep, because 1,000,000 can be halved only 20 times
linear search: the call stack overflowed and the operating system stopped the process
a loop does the same search with one variable, so long arrays are walked with loops
```

## Reading and searching

![O(n) against O(log n)](images/reading-and-searching.svg)

*O(n) against O(log n)*

Let us collect what everything costs. Reading or changing one place is one step, always. Linear search finds the first reading in one comparison, needs four on average, and seven at worst, one for each reading. So it grows with the array, and we write O of n. Binary search needs three at worst, and grows only with the logarithm, O of log n. But the array must be sorted.

```text
linear search: best 1, average 4.0, worst 7 comparisons
binary search: best 1, average 2.4, worst 3 comparisons
get and update: 1 step in every case
```

## Adding, taking out, and space

![O(1) at the end, O(n) at the front](images/adding-taking-out-and-space.svg)

*O(1) at the end, O(n) at the front*

Adding at the end moves nothing, and adding at the front moves everything. On average, half of the readings move, so both adding and taking out are O of n. As for space, each comparison or shift needs one waiting call, so walking along the array costs memory too. To sum up: an array reaches any place in one step, because its elements stand side by side. The price is that they have to move together, and that the block never grows.

```text
insert: best 0, average 3.5, worst 7 shifts
delete: best 0, average 3.0, worst 6 shifts
extra space: one call-stack frame for each comparison or shift
already in C++: std::array, whose capacity is part of its type
```

## Everything the demo prints

```text
The total, one day at a time
  [21, 23, 19, 25, 24, 22, 20]
  sum(from Monday) = 21 + sum(from Tuesday), and so on until no days are left: 0
  sum() = 154, with 8 calls waiting on the call stack at the deepest point

Which day was the hottest?
  find_max() = index 3, 25 C, after 6 comparisons

Which day was 24 degrees?
  linear search: index 4 after 5 comparisons
  a sorted copy: [19, 20, 21, 22, 23, 24, 25]
  binary search: index 5 after 2 comparisons, because each one halves what is left

A reading left out, and a reading that was wrong
  insert_at(2) shifts 5, one call each
  [21, 23, 18, 19, 25, 24, 22, 20]
  delete_at(0) shifts 7, one call each
  [23, 18, 19, 25, 24, 22, 20]
  reverse() makes 3 swaps, from the ends inward
  [20, 22, 24, 25, 19, 18, 23]

No room left
  insert_at with 10 of 10 in use: overflow: the array is full

A million readings
  binary search: at most 20 calls deep, because 1,000,000 can be halved only 20 times
  linear search: the call stack overflowed and the operating system stopped the process
  a loop does the same search with one variable, so long arrays are walked with loops

Good days and bad days
  linear search: best 1, average 4.0, worst 7 comparisons
  binary search: best 1, average 2.4, worst 3 comparisons
  insert: best 0, average 3.5, worst 7 shifts
  delete: best 0, average 3.0, worst 6 shifts
  get and update: 1 step in every case
  extra space: one call-stack frame for each comparison or shift
  already in C++: std::array, whose capacity is part of its type
```

[Back to the project](../README.md)

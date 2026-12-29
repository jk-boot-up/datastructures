# Static Array, explained

**A week of temperatures in one block of memory: any day is reached in one step, but the block never grows.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Two arrays that must agree

![two arrays, and only our memory keeps them together](images/two-arrays-that-must-agree.svg)

*two arrays, and only our memory keeps them together*

An array keeps many values side by side, in one block of memory. A weather station has a week of temperatures in one array, and the names of the days in another. That works, until somebody sorts one array and forgets the other. Then every day has the wrong temperature, and nothing warns us.

```text
temperatures: [21, 23, 19, 25, 24, 22, 20]
days, in a second array: [Mon, Tue, Wed, Thu, Fri, Sat, Sun]
sort or shorten one and forget the other, and every day has the wrong temperature
yet both came from one class template: StaticArray<int> and StaticArray<std::string>
```

## One array of whole readings

![day and temperature are one element](images/one-array-of-whole-readings.svg)

*day and temperature are one element*

It is better to keep the day and the temperature together, as one reading. For that, the array must be able to hold any type, not only numbers. In C++, this is a template. The compiler makes a separate one for each type that is used, and refuses a value of the wrong type. Everything else about the array stays the same.

```text
[Mon 21 C, Tue 23 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
get(3) = Thu 25 C: 1 step, day and temperature together
putting an int in this array does not compile, so the mistake never runs
```

## The hottest day

![six comparisons for seven days](images/the-hottest-day.svg)

*six comparisons for seven days*

Which day was the hottest? Nobody knows in advance, so every reading is looked at once, and the hottest so far is remembered. That takes six comparisons for seven days, and the answer is Thursday. Only the way of comparing two readings belongs to the reading; the search is the same for every type.

```text
find_max() = index 3, Thu 25 C, after 6 comparisons
"hottest" is decided by the < written for Reading; the array only uses it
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
[Mon 21 C, Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
delete_at(0) shifts 7, one call each
[Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
reverse() makes 3 swaps, from the ends inward
[Sun 20 C, Sat 22 C, Fri 24 C, Thu 25 C, Wed 19 C, Wed 18 C, Tue 23 C]
```

## Closing a gap

![seven readings move to the left](images/closing-a-gap.svg)

*seven readings move to the left*

The first reading was wrong, and is taken out. An array has no holes, so all seven readings behind it move one place to the left. The nearer to the front we add or take out, the more has to move.

```text
insert_at(2) shifts 5, one call each
[Mon 21 C, Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
delete_at(0) shifts 7, one call each
[Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
reverse() makes 3 swaps, from the ends inward
[Sun 20 C, Sat 22 C, Fri 24 C, Thu 25 C, Wed 19 C, Wed 18 C, Tue 23 C]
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
Numbers that have lost their days
  temperatures: [21, 23, 19, 25, 24, 22, 20]
  days, in a second array: [Mon, Tue, Wed, Thu, Fri, Sat, Sun]
  sort or shorten one and forget the other, and every day has the wrong temperature
  yet both came from one class template: StaticArray<int> and StaticArray<std::string>

One array of whole readings
  [Mon 21 C, Tue 23 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
  get(3) = Thu 25 C: 1 step, day and temperature together
  putting an int in this array does not compile, so the mistake never runs

Which day was the hottest?
  find_max() = index 3, Thu 25 C, after 6 comparisons
  "hottest" is decided by the < written for Reading; the array only uses it

Which day was 24 degrees?
  linear search: index 4 after 5 comparisons
  a sorted copy: [19, 20, 21, 22, 23, 24, 25]
  binary search: index 5 after 2 comparisons, because each one halves what is left

A reading left out, and a reading that was wrong
  insert_at(2) shifts 5, one call each
  [Mon 21 C, Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
  delete_at(0) shifts 7, one call each
  [Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
  reverse() makes 3 swaps, from the ends inward
  [Sun 20 C, Sat 22 C, Fri 24 C, Thu 25 C, Wed 19 C, Wed 18 C, Tue 23 C]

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

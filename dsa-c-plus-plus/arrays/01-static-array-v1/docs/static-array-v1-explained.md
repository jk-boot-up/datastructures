# Static Array, explained

**A week of temperatures in one block of memory: any day is reached in one step, but the block never grows.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Seven separate variables

![one variable for each day](images/seven-separate-variables.svg)

*one variable for each day*

A weather station writes down one temperature a day. At first, each day has a variable of its own. To find the hottest day, six comparisons must be written out by hand. For a month, there would be thirty one variables. That cannot be the way.

```text
mon=21 tue=23 wed=19 thu=25 fri=24 sat=22 sun=20
the hottest day needs 6 comparisons written out by hand, and a month 31 variables
```

## One block of memory

![seven readings, ten places](images/one-block-of-memory.svg)

*seven readings, ten places*

An array keeps all of them side by side, in one block of memory, under one name. This one has ten places, and seven are in use. The places are counted from zero, so Monday is number zero, and Thursday is number three.

```text
[21, 23, 19, 25, 24, 22, 20]
capacity 10, n = 7, 40 bytes in one block
arr[3] is at base + 3 x 4 = base + 12: computed, not searched; 25 C
```

## Straight to Thursday

![any place in one step](images/straight-to-thursday.svg)

*any place in one step*

How does the computer find Thursday? It does not search. All places have the same size, four bytes. So it takes the start of the block, and goes three times four bytes further. That is one small calculation, for the third place or for the millionth. This is the great strength of an array.

```text
[21, 23, 19, 25, 24, 22, 20]
capacity 10, n = 7, 40 bytes in one block
arr[3] is at base + 3 x 4 = base + 12: computed, not searched; 25 C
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
insert_at(2) shifts 5
[21, 23, 18, 19, 25, 24, 22, 20]
delete_at(0) shifts 7
[23, 18, 19, 25, 24, 22, 20]
reverse() makes 3 swaps, from the ends inward
[20, 22, 24, 25, 19, 18, 23]
```

## Closing a gap

![seven readings move to the left](images/closing-a-gap.svg)

*seven readings move to the left*

The first reading was wrong, and is taken out. An array has no holes, so all seven readings behind it move one place to the left. The nearer to the front we add or take out, the more has to move.

```text
insert_at(2) shifts 5
[21, 23, 18, 19, 25, 24, 22, 20]
delete_at(0) shifts 7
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

Adding at the end moves nothing, and adding at the front moves everything. On average, half of the readings move, so both adding and taking out are O of n. As for space, the array itself is all it needs, and the work on it takes only a few variables more. To sum up: an array reaches any place in one step, because its elements stand side by side. The price is that they have to move together, and that the block never grows.

```text
insert: best 0, average 3.5, worst 7 shifts
delete: best 0, average 3.0, worst 6 shifts
extra space: O(1); the array itself is O(capacity)
already in C++: std::array, whose capacity is part of its type
```

## Everything the demo prints

```text
A week in seven variables
  mon=21 tue=23 wed=19 thu=25 fri=24 sat=22 sun=20
  the hottest day needs 6 comparisons written out by hand, and a month 31 variables

The same week in one array
  [21, 23, 19, 25, 24, 22, 20]
  capacity 10, n = 7, 40 bytes in one block
  arr[3] is at base + 3 x 4 = base + 12: computed, not searched; 25 C

Which day was the hottest?
  find_max() = index 3, 25 C, after 6 comparisons

Which day was 24 degrees?
  linear search: index 4 after 5 comparisons
  a sorted copy: [19, 20, 21, 22, 23, 24, 25]
  binary search: index 5 after 2 comparisons, because each one halves what is left

A reading left out, and a reading that was wrong
  insert_at(2) shifts 5
  [21, 23, 18, 19, 25, 24, 22, 20]
  delete_at(0) shifts 7
  [23, 18, 19, 25, 24, 22, 20]
  reverse() makes 3 swaps, from the ends inward
  [20, 22, 24, 25, 19, 18, 23]

No room left
  insert_at with 10 of 10 in use: overflow: the array is full

Good days and bad days
  linear search: best 1, average 4.0, worst 7 comparisons
  binary search: best 1, average 2.4, worst 3 comparisons
  insert: best 0, average 3.5, worst 7 shifts
  delete: best 0, average 3.0, worst 6 shifts
  get and update: 1 step in every case
  extra space: O(1); the array itself is O(capacity)
  already in C++: std::array, whose capacity is part of its type
```

[Back to the project](../README.md)

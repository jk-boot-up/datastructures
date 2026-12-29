# AVL Tree, explained

**A search tree that turns a little whenever one side gets too deep, so it never becomes a long line.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## One long line

![seven questions to find 7](images/one-long-line.svg)

*seven questions to find 7*

In a search tree, lower numbers go left and higher ones go right. That is quick when the tree is low. But let the numbers one to seven arrive in that order. Each is higher than the last, so each hangs to its right. Finding seven now takes seven questions. This is no better than a list.

```text
in the game of higher or lower, a good first question splits the numbers in two halves
but let 1, 2, 3, 4, 5, 6, 7 arrive in that order, and a plain search tree asks: is it 1? is it 2? is it 3?
each number hangs to the right of the last, so finding 7 takes 7 questions
```

## One simple rule

![a difference of one row is allowed](images/one-simple-rule.svg)

*a difference of one row is allowed*

The A V L tree has one more rule. At every number, the left side and the right side may differ by one row at most. With one and two, there is nothing on the left of one, and one row on the right. That is still allowed.

```text
at every number, the left and right sides may differ by one row at most
1 and 2, as (left, key, right), with one row more on the right, which is allowed: (- 1 2)
```

## One turn

![2 comes up, and 1 goes down](images/one-turn.svg)

*2 comes up, and 1 goes down*

Then three arrives. Now one has nothing on its left, and two rows on its right. That is too much. So the tree turns at this place. Two comes up, and one goes down on its left. From left to right it is still one, two, three. Only the first question has changed. Such a turn is called a rotation.

```text
3 would make it (- 1 (- 2 3)): no rows on the left of 1, but two on the right
so 2 comes up and 1 goes down on its left: (1 2 3)
the order is still 1, 2, 3; only the first question has changed
```

## It stays low

![three questions to find 7](images/it-stays-low.svg)

*three questions to find 7*

The other numbers come: four, five, six, and seven. Whenever one side gets too deep, the tree turns. At the end there are seven numbers in three full rows. Finding seven takes three questions, not seven.

```text
4 arrives: (1 2 (- 3 4))
5 arrives: (1 2 (3 4 5))
6 arrives: ((1 2 3) 4 (- 5 6))
7 arrives: ((1 2 3) 4 (5 6 7))
finding 7 now takes 3 questions, not 7
```

## Two turns

![the inside needs two turns](images/two-turns.svg)

*the inside needs two turns*

Sometimes one turn is not enough. Ten and thirty are there, and then twenty comes. It lies between the two, so the extra row is on the inside. The first turn puts twenty above thirty. The second puts it above ten. And the tree is even again.

```text
10, 30 and then 20 would make (- 10 (20 30 -)): the extra row is on the inside
one turn puts 20 above 30, and a second puts it above 10: (10 20 30)
```

## Taking numbers out

![the rule is checked on the way back up](images/taking-numbers-out.svg)

*the rule is checked on the way back up*

Taking a number out can break the rule as well. When one, three and two are gone, the left of four is empty, and its right side has two rows. So the tree turns, six comes up, and all is well again. The check always goes from the changed place back up to the top.

```text
without 1 and 3: (2 4 (5 6 7))
without 2 the left of 4 is empty and the right has two rows, so 6 comes up: ((- 4 5) 6 7)
```

## Any key with an order

![ordered by name, with the points beside it](images/any-key-with-an-order.svg)

*ordered by name, with the points beside it*

The keys can be anything with an order. Here three players of a game are kept by name. They arrive in order of their names, and still Ben, the middle one, ends at the top. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a tree of structs, ordered by name: Ann (31), Ben (9), Cat (54)
they came in order of name, and the first question is still the middle one: Ben (9)
```

## What it costs

![O(log n), even at worst](images/what-it-costs.svg)

*O(log n), even at worst*

What does it cost? One thousand numbers that arrive sorted now need ten comparisons at worst. In a plain search tree it would be one thousand. The price is small: a turn changes only a few pointers. So searching, putting in and taking out are O of log n, on average and even at worst. A million numbers never need more than twenty eight rows. That is why the recursive form is safe: the calls are never deeper than the tree. The space is O of n. To sum up: check the two sides after every change, and turn when they differ too much.

```text
1,000 numbers that arrived in a mixed order: best 1, average 9.2, worst 12 questions
1,000 numbers that arrived sorted: best 1, average 9.0, worst 10 questions
a plain search tree needs 1,000 questions for the worst of the sorted ones
the price: an insertion makes at most two turns, and a deletion at most two in each row, each O(1)
contains, insert and delete: O(log n) on average and at worst; best O(1), when the root is the one sought
call stack: 11 calls deep to look for a number beyond the last one
it cannot overflow: even a million numbers never make more than 28 rows
space: O(n), two pointers and a height for each key
already in C: nothing in the standard library; POSIX has tsearch, which may keep its tree even
```

## Everything the demo prints

```text
An unfair game
  in the game of higher or lower, a good first question splits the numbers in two halves
  but let 1, 2, 3, 4, 5, 6, 7 arrive in that order, and a plain search tree asks: is it 1? is it 2? is it 3?
  each number hangs to the right of the last, so finding 7 takes 7 questions

A rule that keeps it fair
  at every number, the left and right sides may differ by one row at most
  1 and 2, as (left, key, right), with one row more on the right, which is allowed: (- 1 2)

One turn
  3 would make it (- 1 (- 2 3)): no rows on the left of 1, but two on the right
  so 2 comes up and 1 goes down on its left: (1 2 3)
  the order is still 1, 2, 3; only the first question has changed

The other numbers arrive
  4 arrives: (1 2 (- 3 4))
  5 arrives: (1 2 (3 4 5))
  6 arrives: ((1 2 3) 4 (- 5 6))
  7 arrives: ((1 2 3) 4 (5 6 7))
  finding 7 now takes 3 questions, not 7

Two turns
  10, 30 and then 20 would make (- 10 (20 30 -)): the extra row is on the inside
  one turn puts 20 above 30, and a second puts it above 10: (10 20 30)

Numbers taken out
  without 1 and 3: (2 4 (5 6 7))
  without 2 the left of 4 is empty and the right has two rows, so 6 comes up: ((- 4 5) 6 7)

Any key with an order
  a tree of structs, ordered by name: Ann (31), Ben (9), Cat (54)
  they came in order of name, and the first question is still the middle one: Ben (9)

Good days and bad days
  1,000 numbers that arrived in a mixed order: best 1, average 9.2, worst 12 questions
  1,000 numbers that arrived sorted: best 1, average 9.0, worst 10 questions
  a plain search tree needs 1,000 questions for the worst of the sorted ones
  the price: an insertion makes at most two turns, and a deletion at most two in each row, each O(1)
  contains, insert and delete: O(log n) on average and at worst; best O(1), when the root is the one sought
  call stack: 11 calls deep to look for a number beyond the last one
  it cannot overflow: even a million numbers never make more than 28 rows
  space: O(n), two pointers and a height for each key
  already in C: nothing in the standard library; POSIX has tsearch, which may keep its tree even
```

[Back to the project](../README.md)

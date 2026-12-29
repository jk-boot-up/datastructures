# Binary Search Tree, explained

**The game of higher or lower as a tree: each question throws away half of the numbers.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Higher or lower

![each answer throws away half](images/higher-or-lower.svg)

*each answer throws away half*

You know this game. I think of a number between one and one hundred. Is it fifty? Higher. Is it seventy five? Lower. Is it sixty two? Yes! Each answer throws away half of what is left, so seven questions are always enough. A sorted array can be searched like that too. But putting a new number in means pushing the others along.

```text
a number between 1 and 100: is it 50? higher; is it 75? lower; is it 62? yes
every answer throws away half of what is left, so 7 questions are always enough
a sorted array can be searched like that, but a new number has to push the others along
```

## The questions make a tree

![lower to the left, higher to the right](images/the-questions-make-a-tree.svg)

*lower to the left, higher to the right*

So let us keep the questions in a tree. Fifty is asked first, so it is at the top. Twenty five is lower and goes to the left. Seventy five is higher and goes to the right. The rule is the same at every number: everything on its left is lower, and everything on its right is higher.

```text
50 is asked first, so it is the root; 25 is lower and goes left; 75 is higher and goes right
as (left, key, right): ((12 25 37) 50 (62 75 87))
```

## Looking for a number

![three questions](images/looking-for-a-number.svg)

*three questions*

Is thirty seven in the tree? It is lower than fifty, so go left. It is higher than twenty five, so go right. There it is, after three questions. The whole right side was never looked at.

```text
contains 37: yes, lower than 50, higher than 25, found: 3 questions
```

## A new number

![the empty place is where 40 belongs](images/a-new-number.svg)

*the empty place is where 40 belongs*

And forty? It is higher than thirty seven, and nothing is there. So forty is not in the tree. But that empty place is exactly where it belongs. To put it in, hang it there. No other number has to move.

```text
contains 40: no, higher than 37, and nothing is there: 3 questions
that empty place is exactly where 40 belongs, so insert puts it there: ((12 25 (- 37 40)) 50 (62 75 87))
```

## All in order

![from left to right, they are sorted](images/all-in-order.svg)

*from left to right, they are sorted*

Read the left side, then the number, then the right side, at every place. The numbers come out sorted, without any sorting. The smallest is as far left as possible, and the largest as far right.

```text
left side, key, right side: 12, 25, 37, 40, 50, 62, 75, 87
the smallest is 12, as far left as possible; the largest is 87, as far right
```

## One neighbour, or none

![12 goes, and 40 moves up](images/one-neighbour-or-none.svg)

*12 goes, and 40 moves up*

Taking a number out has three cases. Twelve has nothing below it, so it simply goes. Thirty seven has only one side, with forty in it, and forty takes its place.

```text
12 has nothing below it, so it just goes: ((- 25 (- 37 40)) 50 (62 75 87))
37 has one side, and that side takes its place: ((- 25 40) 50 (62 75 87))
```

## Two sides

![the next larger number takes its place](images/two-sides.svg)

*the next larger number takes its place*

Fifty is harder, because it has two sides. Which number could stand in its place? The next larger one, which is sixty two. It is higher than everything on the left, and lower than everything else on the right. So it moves up, and the rule still holds everywhere.

```text
50 has two sides, so the next larger number, 62, takes its place: ((- 25 40) 62 (- 75 87))
```

## Any key with an order

![ordered by the number](images/any-key-with-an-order.svg)

*ordered by the number*

The keys need not be numbers. Here they are guesses, each with a number and a name, and the tree orders them by the number. All it needs to know is which of two keys comes first. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a tree of structs, ordered by the number: 18 by Cat, 41 by Ann, 73 by Ben
the tree only calls the comparison function it is given, so that function decides the order
```

## Low trees and long lines

![O(log n) on average, O(n) at worst](images/low-trees-and-long-lines.svg)

*O(log n) on average, O(n) at worst*

How fast is it? One thousand numbers in a mixed order need about twelve comparisons on average, and twenty three at worst. But when the numbers arrive sorted, each one is higher than the last and goes to its right. The tree becomes one long line, and the worst search takes one thousand comparisons. Each comparison is a function call here, so in the line, one thousand calls wait. So searching, putting in and taking out are O of log n on average, and O of n at worst. The space is O of n. To sum up: it is a good idea with one weak point, the order of arrival. The next trees in this course repair exactly that.

```text
1,000 numbers that arrived in a mixed order: best 1, average 11.6, worst 23 questions
1,000 numbers that arrived sorted: best 1, average 500.5, worst 1000 questions
sorted, every number is higher than the last, so the tree is one long line to the right
contains, insert and delete: O(height), which is O(log n) on average and O(n) at worst
call stack: one call for each question, up to 23 in the mixed tree and 1000 in the sorted one
space: O(n), two pointers for each key
already in C: nothing in the standard library; POSIX has tsearch
```

## Everything the demo prints

```text
Higher or lower?
  a number between 1 and 100: is it 50? higher; is it 75? lower; is it 62? yes
  every answer throws away half of what is left, so 7 questions are always enough
  a sorted array can be searched like that, but a new number has to push the others along

Questions in a tree
  50 is asked first, so it is the root; 25 is lower and goes left; 75 is higher and goes right
  as (left, key, right): ((12 25 37) 50 (62 75 87))

Playing the game
  contains 37: yes, lower than 50, higher than 25, found: 3 questions
  contains 40: no, higher than 37, and nothing is there: 3 questions
  that empty place is exactly where 40 belongs, so insert puts it there: ((12 25 (- 37 40)) 50 (62 75 87))

All in order
  left side, key, right side: 12, 25, 37, 40, 50, 62, 75, 87
  the smallest is 12, as far left as possible; the largest is 87, as far right

Numbers taken out
  12 has nothing below it, so it just goes: ((- 25 (- 37 40)) 50 (62 75 87))
  37 has one side, and that side takes its place: ((- 25 40) 50 (62 75 87))
  50 has two sides, so the next larger number, 62, takes its place: ((- 25 40) 62 (- 75 87))

Any key with an order
  a tree of structs, ordered by the number: 18 by Cat, 41 by Ann, 73 by Ben
  the tree only calls the comparison function it is given, so that function decides the order

Good days and bad days
  1,000 numbers that arrived in a mixed order: best 1, average 11.6, worst 23 questions
  1,000 numbers that arrived sorted: best 1, average 500.5, worst 1000 questions
  sorted, every number is higher than the last, so the tree is one long line to the right
  contains, insert and delete: O(height), which is O(log n) on average and O(n) at worst
  call stack: one call for each question, up to 23 in the mixed tree and 1000 in the sorted one
  space: O(n), two pointers for each key
  already in C: nothing in the standard library; POSIX has tsearch
```

[Back to the project](../README.md)

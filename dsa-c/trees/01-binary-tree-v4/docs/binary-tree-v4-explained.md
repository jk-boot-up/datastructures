# Binary Tree, explained

**A family tree where everyone has two places above them, and four ways to walk through it.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Two places for everyone

![each node has a left and a right side](images/two-places-for-everyone.svg)

*each node has a left and a right side*

Here is the family of Ida. Ida's parents are Ruth and Omar. Ruth's parents are Nell and Karl, and of Omar's parents only Vera is known. A list cannot show this. After Ruth, who comes next, Omar or Nell? So each person gets two places, one on the left and one on the right. This is a binary tree. Ida, where it begins, is called the root.

```text
Ida's parents are Ruth and Omar; Ruth's are Nell and Karl; only Vera is known of Omar's
a list cannot show this: after Ruth, who comes next, Omar or Nell?
in a tree each person has a place on the left and a place on the right for the two above them
it holds 6 people in 3 generations, and the root is Ida
```

## Row by row

![level order: a queue does the waiting](images/row-by-row.svg)

*level order: a queue does the waiting*

How do we read all names? One way is row by row. First Ida, then Ruth and Omar, then the three grandparents. This is called level order. The people who still have to be visited wait in a queue: first in, first out.

```text
level order: Ida 2001, Ruth 1972, Omar 1970, Nell 1945, Karl 1941, Vera 1938
```

## Down one side first

![pre-order: a person before the parents](images/down-one-side-first.svg)

*pre-order: a person before the parents*

Another way is to go up the left side as far as possible, and only then to the right. There are three such walks, and they all take the same path. They differ only in when a name is written down. In pre-order, a person comes before the parents. So Ida is first, then Ruth and Ruth's parents, and then Omar's side.

```text
pre-order, a person before the parents: Ida 2001, Ruth 1972, Nell 1945, Karl 1941, Omar 1970, Vera 1938
```

## Between and after

![in-order, and post-order](images/between-and-after.svg)

*in-order, and post-order*

In in-order, a person is written down between the two parents, so the names come from left to right, as in the picture. In post-order, a person comes after both parents, and Ida is the very last. That is useful when the parts must be finished before the whole.

```text
in-order, a person between the parents: Nell 1945, Ruth 1972, Karl 1941, Ida 2001, Omar 1970, Vera 1938
post-order, a person after both parents: Nell 1945, Karl 1941, Ruth 1972, Vera 1938, Omar 1970, Ida 2001
```

## The way back

![one waiting call for each generation](images/the-way-back.svg)

*one waiting call for each generation*

After Nell, the walk must go back to Ruth. But Nell knows nothing about Ruth. Here the function calls itself: for Ida it calls itself for Ruth, and for Ruth it calls itself for Nell. Each call waits until the one it made is finished. So the way back is remembered by the calls themselves.

```text
in_order(Ida) calls in_order(Ruth), which calls in_order(Nell); each call waits for the one it made
4 calls deep: the 3 generations, and one call that finds nobody
```

## Is Karl in the family?

![found as the fourth](images/is-karl-in-the-family.svg)

*found as the fourth*

Is Karl in the family? The search walks through the tree and finds Karl as the fourth. Zoe is not here, and that is known only after all six, because nothing in the tree says on which side to look. A tree with an order can do that better, and it is called a binary search tree.

```text
find Karl: visits 4 people
find Zoe: nobody, after all 6, because nothing says which side to try
```

## A sum as a tree

![two plus three, times four](images/a-sum-as-a-tree.svg)

*two plus three, times four*

A tree can hold other things too. Here is a sum: two plus three, times four. The numbers are at the ends, and the signs join them. In post-order we get two, three, plus, four, times. A calculator works just like that: first both numbers, and then what to do with them. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
characters this time, for the sum (2 + 3) x 4, in post-order: 2, 3, +, 4, x
a calculator works in that order: both numbers first, and then what to do with them
```

## What it costs

![O(n) time, O(height) space](images/what-it-costs.svg)

*O(n) time, O(height) space*

What does it cost? A walk visits every node once, so it takes O of n in the best, the average and the worst case. The difference is in the space for the way back, which depends on the height. One thousand and twenty three people can stand in ten full rows. But if of each person only one parent is known, they make a line of one thousand and twenty three rows. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped. A chain that long is dangerous here, while a full tree is only a few calls deep. To sum up: a binary tree gives each thing two places below it, and most trees in this course are built on that.

```text
1,023 people with every row full: 1023 visits, height 10
1,023 people, each with one known parent: 1023 visits, height 1023
every walk visits every node once: O(n) time in the best, average and worst case
space for the way back: O(height), from about log2(n) in a full tree to n in a chain
a chain of 1,000,000: the call stack overflowed and the operating system stopped the process
a full tree of that size is only 21 calls deep
already in C: nothing
```

## Everything the demo prints

```text
Everyone has two parents
  Ida's parents are Ruth and Omar; Ruth's are Nell and Karl; only Vera is known of Omar's
  a list cannot show this: after Ruth, who comes next, Omar or Nell?
  in a tree each person has a place on the left and a place on the right for the two above them
  it holds 6 people in 3 generations, and the root is Ida

Reading it generation by generation
  level order: Ida 2001, Ruth 1972, Omar 1970, Nell 1945, Karl 1941, Vera 1938

Following one side to the end
  pre-order, a person before the parents: Ida 2001, Ruth 1972, Nell 1945, Karl 1941, Omar 1970, Vera 1938
  in-order, a person between the parents: Nell 1945, Ruth 1972, Karl 1941, Ida 2001, Omar 1970, Vera 1938
  post-order, a person after both parents: Nell 1945, Karl 1941, Ruth 1972, Vera 1938, Omar 1970, Ida 2001
  the three take the same path; they differ only in when they write the name down

The way back
  in_order(Ida) calls in_order(Ruth), which calls in_order(Nell); each call waits for the one it made
  4 calls deep: the 3 generations, and one call that finds nobody

Is Karl in the family?
  find Karl: visits 4 people
  find Zoe: nobody, after all 6, because nothing says which side to try

One tree, any type
  characters this time, for the sum (2 + 3) x 4, in post-order: 2, 3, +, 4, x
  a calculator works in that order: both numbers first, and then what to do with them

Good days and bad days
  1,023 people with every row full: 1023 visits, height 10
  1,023 people, each with one known parent: 1023 visits, height 1023
  every walk visits every node once: O(n) time in the best, average and worst case
  space for the way back: O(height), from about log2(n) in a full tree to n in a chain
  a chain of 1,000,000: the call stack overflowed and the operating system stopped the process
  a full tree of that size is only 21 calls deep
  already in C: nothing
```

[Back to the project](../README.md)

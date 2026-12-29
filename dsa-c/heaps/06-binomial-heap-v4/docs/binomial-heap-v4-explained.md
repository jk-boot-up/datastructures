# Binomial Heap, explained

**Two chess clubs merge their tournaments, just as two numbers are added.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Two players, one game

![the winner goes above](images/two-players-one-game.svg)

*the winner goes above*

A chess club wants to know its best player. Each player has a place in the ranking, and one is the best. Player six plays against player two. Two is better, so two wins and goes above. That is a tournament for two.

```text
a chess club wants to know its best player, and each one has a place in the ranking, where 1 is the best
players 6 and 2 play, and 2 wins, as winner(loser): 2(6)
9 and 4 play, and then the two winners play: 2(4(9) 6)
so one game makes a tournament of twice the size: 1, 2, 4, 8 players
```

## Two winners play

![one game doubles the size](images/two-winners-play.svg)

*one game doubles the size*

Nine and four play as well, and four wins. Now the two winners play against each other, and two wins again. So one more game makes a tournament for four. Each time, the size doubles: one, two, four, eight.

```text
a chess club wants to know its best player, and each one has a place in the ranking, where 1 is the best
players 6 and 2 play, and 2 wins, as winner(loser): 2(6)
9 and 4 play, and then the two winners play: 2(4(9) 6)
so one game makes a tournament of twice the size: 1, 2, 4, 8 players
```

## Every number is a sum of these

![sizes 1, 2, 4, 8, and each only once](images/every-number-is-a-sum-of-these.svg)

*sizes 1, 2, 4, 8, and each only once*

The North club has seven players. Seven is one and two and four, so it has three tournaments of these sizes. The South club has three players, one and two. There are never two tournaments of the same size, because those two would play, and become one. The best player of a club is one of the few on top.

```text
the North club has 7 players, and 7 is 1 + 2 + 4: 5 | 1(8) | 2(4(9) 6)
the South club has 3 players, and 3 is 1 + 2: 10 | 3(7)
there are never two tournaments of the same size, for those two would become one
```

## Merging is adding

![1 + 1 = 2, carried over](images/merging-is-adding.svg)

*1 + 1 = 2, carried over*

Now the two clubs become one. It works like adding two numbers, from the smallest size to the largest. Both clubs have a tournament for one. Five and ten play, and that makes a tournament for two. It is carried over to the next size.

```text
1 and 1 make a 2; now there are three of size 2, so two of them make a 4; and 4 and 4 make an 8
the clubs are one after 3 games, with 10 players, and 10 is 2 + 8
3(7) | 1(2(4(9) 6) 5(10) 8)
```

## Carried over again

![2 + 8 = 10 players](images/carried-over-again.svg)

*2 + 8 = 10 players*

Now there are three tournaments for two. One of them stays. The other two play, and that makes one for four. There is one for four already, so these two play as well, and we have one for eight. Three games, and the clubs are one, with ten players: two and eight.

```text
1 and 1 make a 2; now there are three of size 2, so two of them make a 4; and 4 and 4 make an 8
the clubs are one after 3 games, with 10 players, and 10 is 2 + 8
3(7) | 1(2(4(9) 6) 5(10) 8)
```

## The best player leaves

![what is left is a heap as well](images/the-best-player-leaves.svg)

*what is left is a heap as well*

The best player leaves the club. We compare the ones on top, a three and a one, so it is number one. Below this player are three tournaments, for four, for two and for one. That is a heap too!

```text
the winners are compared, and 1 is the best and leaves
the three below, with their own players, are tournaments of 1, 2 and 4, and are merged with the rest
3 comparisons in all, and 9 is 1 + 8: 8 | 2(3(5(10) 7) 4(9) 6)
```

## And merged again

![1 + 8 = 9 players](images/and-merged-again.svg)

*1 + 8 = 9 players*

So we merge it with the rest, in the same way. Eight stays alone. Three and five play, and then two and three. Now there are nine players, one and eight, and number two is the best. It took three comparisons in all.

```text
the winners are compared, and 1 is the best and leaves
the three below, with their own players, are tournaments of 1, 2 and 4, and are merged with the rest
3 comparisons in all, and 9 is 1 + 8: 8 | 2(3(5(10) 7) 4(9) 6)
```

## From the best to the last

![always the best one first](images/from-the-best-to-the-last.svg)

*always the best one first*

If all of them leave, one after another, they go in the order of the ranking: two, three, four, and so on, up to ten.

```text
2, 3, 4, 5, 6, 7, 8, 9, 10
```

## The adding calls itself

![one call for each size](images/the-adding-calls-itself.svg)

*one call for each size*

Here the adding is written so that it calls itself. Each call takes care of one size, and hands the tournament that is carried over to the next call. There are only as many sizes as the number of players has binary digits. For two thousand players that was never more than twelve calls, so the call stack cannot overflow.

```text
call stack: one call for each size, never more than 12 deep here, so it cannot overflow
```

## Whole players in the heap

![ordered by the ranking](images/whole-players-in-the-heap.svg)

*ordered by the ranking*

The heap can hold any type that has an order. Here it holds players with a name and a place. Ben is number ten, Cat twenty, and Ann thirty. So Ben comes first. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a heap of structs: Ben 10, then Cat 20, then Ann 30
```

## What it costs

![O(log n), even at worst](images/what-it-costs.svg)

*O(log n), even at worst*

What does it cost? One thousand players joined, with one comparison each on average, and nine at worst. Two clubs of one thousand became one with six comparisons. When the best one left, that took twelve on average, and eighteen at worst. So inserting is O of one on average and O of log n at worst. Merging, seeing the best one and removing it are O of log n, even at worst. The space is O of n, with two pointers and a number for each player. To sum up: keep trees of sizes one, two, four and eight, and merging is as easy as adding.

```text
two clubs of 1,000 become one: 6 comparisons
```

## Everything the demo prints

```text
Two winners play
  a chess club wants to know its best player, and each one has a place in the ranking, where 1 is the best
  players 6 and 2 play, and 2 wins, as winner(loser): 2(6)
  9 and 4 play, and then the two winners play: 2(4(9) 6)
  so one game makes a tournament of twice the size: 1, 2, 4, 8 players

Every number is a sum of these
  the North club has 7 players, and 7 is 1 + 2 + 4: 5 | 1(8) | 2(4(9) 6)
  the South club has 3 players, and 3 is 1 + 2: 10 | 3(7)
  there are never two tournaments of the same size, for those two would become one

Merging is adding
  1 and 1 make a 2; now there are three of size 2, so two of them make a 4; and 4 and 4 make an 8
  the clubs are one after 3 games, with 10 players, and 10 is 2 + 8
  3(7) | 1(2(4(9) 6) 5(10) 8)

The best player leaves
  the winners are compared, and 1 is the best and leaves
  the three below, with their own players, are tournaments of 1, 2 and 4, and are merged with the rest
  3 comparisons in all, and 9 is 1 + 8: 8 | 2(3(5(10) 7) 4(9) 6)

From the best to the last
  2, 3, 4, 5, 6, 7, 8, 9, 10

Any element with an order
  a heap of structs: Ben 10, then Cat 20, then Ann 30

Good days and bad days
  1,000 players join, one after another: best 0, average 1.0, worst 9 comparisons
  two clubs of 1,000 become one: 6 comparisons
  the best one leaves, 2,000 times: best 0, average 11.8, worst 18 comparisons
  insert: O(1) on average, O(log n) at worst; first, merge and remove_first: O(log n)
  call stack: one call for each size, never more than 12 deep here, so it cannot overflow
  space: O(n), two pointers and one number for each player
  already in C: nothing
```

[Back to the project](../README.md)

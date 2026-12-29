# Circular Linked List, explained

**Friends around a table take turns: the last one points back at the first, so the game never has to start again.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## After the last player

![a straight list ends, but the game goes on](images/after-the-last-player.svg)

*a straight list ends, but the game goes on*

Four friends play a card game: Ann, Ben, Cat and Dan. After Dan, it is Ann's turn again. A straight list ends at Dan, with a pointer to nothing. So at every turn the program must ask whether the list is at its end, and jump back to the start.

```text
Ann, Ben, Cat, Dan; and after Dan it is Ann's turn again
a straight list ends at Dan: every turn needs a check for NULL, and a jump back to the start
```

## Joining the two ends

![the last one points at the first](images/joining-the-two-ends.svg)

*the last one points at the first*

At a round table there is no end. So let the last node point back at the first. This is a circular linked list. There is no null in it anywhere. The list remembers the last node, because the first is just one step behind it. That way both ends are close at hand.

```text
a table for one points back at itself: Ann 7 -> (back to Ann 7)
Ann 7 -> Ben 4 -> Cat 9 -> Dan 6 -> (back to Ann 7)
```

## Taking turns

![each turn moves one pointer](images/taking-turns.svg)

*each turn moves one pointer*

Now a turn is only one step along the circle. Six turns are Ann, Ben, Cat, Dan, and then Ann and Ben again. Nothing special happens after Dan, and there is nothing to check.

```text
six turns: Ann 7, Ben 4, Cat 9, Dan 6, Ann 7, Ben 4
```

## Eve joins

![one more chair at the end of the round](images/eve-joins.svg)

*one more chair at the end of the round*

In the second round, Eve wants to play too, and will be the last of this round. Eve is placed between the last player and the first. Eve points at the first player, and Ben, who was last, points at Eve. Two pointers are set, and nobody has to move.

```text
two turns into the second round: Cat 9 -> Dan 6 -> Ann 7 -> Ben 4 -> (back to Cat 9)
Eve joins and will play last: Cat 9 -> Dan 6 -> Ann 7 -> Ben 4 -> Eve 0 -> (back to Cat 9)
```

## Ann leaves

![Dan points past Ann](images/ann-leaves.svg)

*Dan points past Ann*

Ann has to go home. Dan sits before Ann, so Dan now points at Ben. The circle is closed again. To find the player before Ann, the list has to be walked, as in any singly linked list.

```text
Ann leaves: Cat 9 -> Dan 6 -> Ben 4 -> Eve 0 -> (back to Cat 9)
```

## Every third one is out

![the winner is Eve](images/every-third-one-is-out.svg)

*the winner is Eve*

Here is an old counting game. Five players stand in a circle, and every third one is out, until a single one is left. With a circle this is very simple: go two steps on, take the next one out, and go on counting from there. Ben is out first, then Cat, Ann and Dan. Eve wins.

```text
five players, and every third one is out: Cat 9 -> Dan 6 -> Ben 4 -> Eve 0 -> Ann 7 -> (back to Cat 9)
out: Ben 4, Cat 9, Ann 7, Dan 6; the winner is Eve 0
the winner leaves too: (empty)
```

## Where does it stop?

![one waiting call for each player](images/where-does-it-stop.svg)

*one waiting call for each player*

A function that walks round the table by calling itself has a problem: there is no null to stop at. So it stops when it has reached the last node of the round. Without that check it would go round for ever. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped.

```text
there is no NULL to stop at: the base case is the last node of the lap
a lap of 1,000,000 players: the call stack overflowed and the operating system stopped the process
```

## A traffic light

![the same circle, another type](images/a-traffic-light.svg)

*the same circle, another type*

The same circle can hold anything that goes round. Here it is a traffic light: red, green, yellow, and red again. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
the same list holding addresses of chars, for a traffic light: R -> G -> Y -> (back to R)
```

## What is quick

![O(1) for a turn](images/what-is-quick.svg)

*O(1) for a turn*

What does it cost? The next turn, a new player at either end, and taking the first one away are one step in every case: O of one. Only the last player is hard to take away. The whole circle must be walked to find the one before, which is O of n.

```text
next turn, insert at either end, delete at the beginning: 1 step in every case
delete at the end: a whole lap to find the node before the last, O(n), every time
```

## What is slow

![O(n) to search](images/what-is-slow.svg)

*O(n) to search*

Searching among one thousand players takes one step at best, five hundred on average, and a thousand at worst: O of n. The space is one pointer for each player. The recursive walks also need one waiting call for each player. To sum up: when something goes round and round, let the data go round too. Computers use such circles to give each running program its turn.

```text
search, and delete by key, among 1,000: best 1, average 500.5, worst 1000 nodes
space: one node and one pointer for each element, O(n); and O(n) of call stack for each lap
already in C: nothing; the standard library has no linked list
```

## Everything the demo prints

```text
After the last player
  Ann, Ben, Cat, Dan; and after Dan it is Ann's turn again
  a straight list ends at Dan: every turn needs a check for NULL, and a jump back to the start

Joining the two ends
  a table for one points back at itself: Ann 7 -> (back to Ann 7)
  Ann 7 -> Ben 4 -> Cat 9 -> Dan 6 -> (back to Ann 7)
  six turns: Ann 7, Ben 4, Cat 9, Dan 6, Ann 7, Ben 4
  each turn moves one pointer, and nothing special happens after Dan

Joining and leaving the game
  two turns into the second round: Cat 9 -> Dan 6 -> Ann 7 -> Ben 4 -> (back to Cat 9)
  Eve joins and will play last: Cat 9 -> Dan 6 -> Ann 7 -> Ben 4 -> Eve 0 -> (back to Cat 9)
  Ann leaves: Cat 9 -> Dan 6 -> Ben 4 -> Eve 0 -> (back to Cat 9)
  search finds Dan 1 turns away, and Ann at -1: not there

Last one standing
  five players, and every third one is out: Cat 9 -> Dan 6 -> Ben 4 -> Eve 0 -> Ann 7 -> (back to Cat 9)
  out: Ben 4, Cat 9, Ann 7, Dan 6; the winner is Eve 0
  the winner leaves too: (empty)
  deleting again: underflow

How deep the calls go
  there is no NULL to stop at: the base case is the last node of the lap
  a lap of 1,000,000 players: the call stack overflowed and the operating system stopped the process

One list, any type
  the same list holding addresses of chars, for a traffic light: R -> G -> Y -> (back to R)

Good days and bad days
  next turn, insert at either end, delete at the beginning: 1 step in every case
  search, and delete by key, among 1,000: best 1, average 500.5, worst 1000 nodes
  delete at the end: a whole lap to find the node before the last, O(n), every time
  space: one node and one pointer for each element, O(n); and O(n) of call stack for each lap
  already in C: nothing; the standard library has no linked list
```

[Back to the project](../README.md)

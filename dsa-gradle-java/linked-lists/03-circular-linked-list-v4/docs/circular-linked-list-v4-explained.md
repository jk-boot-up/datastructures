# Circular Linked List, explained

**Friends around a table take turns: the last one points back at the first, so the game never has to start again.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## After the last player

![a straight list ends, but the game goes on](images/after-the-last-player.svg)

*a straight list ends, but the game goes on*

Four friends play a card game: Ann, Ben, Cat and Dan. After Dan, it is Ann's turn again. A straight list ends at Dan, with a pointer to nothing. So at every turn the program must ask whether the list is at its end, and jump back to the start.

```text
Ann, Ben, Cat, Dan; and after Dan it is Ann's turn again
a straight list ends at Dan: every turn needs a check for null, and a jump back to the start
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
six turns: Ann 7, Ben 4, Cat 9, Dan 6, Ann 7, Ben 4: 1 step each, and nothing special happens after Dan
```

## Eve joins

![one more chair at the end of the round](images/eve-joins.svg)

*one more chair at the end of the round*

Eve wants to play too, and will be the last of the round. Eve is placed between Dan, who was last, and Ann, who is first. Eve points at Ann, Dan points at Eve, and the list remembers Eve as its last node. That is three pointers, and nobody has to move.

```text
insertAtEnd(Eve): 0 steps, 3 pointers set
```

## Fay joins, and Ann leaves

![Eve points past Ann](images/fay-joins-and-ann-leaves.svg)

*Eve points past Ann*

Fay sits down between Ben and Cat, and Ann has to go home. Eve sits before Ann, so Eve now points at Ben. The circle is closed again. Finding somebody means asking one player after another, one round at most.

```text
Fay sits down at position 2, and Ann leaves: 1 pointer changed
Ben 4 -> Fay 3 -> Cat 9 -> Dan 6 -> Eve 0 -> (back to Ben 4)
search(Dan) = 3: that many turns to wait, 4 comparisons, depth 4
search(Ann) = -1: one whole lap, 5 comparisons
```

## Every third one is out

![the fourth player wins](images/every-third-one-is-out.svg)

*the fourth player wins*

Here is an old counting game. Five players stand in a circle, and every third one is out, until a single one is left. Who is it? A function that calls itself can answer without any list. With one player, it is the one in place zero. With one player more, the winner is three places further round the circle. Five calls, and the answer is place three. Counted from zero, that is the fourth player.

```text
five players, and every third one is out: who is left?
one player: position 0 wins; n players: (the winner among n - 1, plus 3) mod n
winnerPosition(5, 3) = 3, the fourth player, in 5 calls and without a list
```

## Where does it stop?

![one waiting call for each player](images/where-does-it-stop.svg)

*one waiting call for each player*

A function that walks round the table by calling itself has a problem: there is no null to stop at. So it stops when it has reached the last node of the round. Without that check it would go round for ever. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped.

```text
there is no null to stop at: the base case is the last node of the lap
counting a table of 1,000,000: StackOverflowError, one waiting call for each node
```

## A traffic light

![the same circle, another type](images/a-traffic-light.svg)

*the same circle, another type*

The same circle can hold anything that goes round. Here it is a traffic light: red, green, yellow, and red again. In Java, the type is written in angle brackets, and the compiler refuses to put anything else in.

```text
GenericRecursiveCircularLinkedList<Character> for a traffic light: R -> G -> Y -> (back to R)
adding a Player to it does not compile; search and deleteByKey call equals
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
search, and delete by key, among 1,000: best 1, average 500.5, worst 1,000 comparisons
space: one node and one pointer for each element, O(n); and O(n) of call stack for each lap
already in Java: nothing circular in java.util; games usually keep an index and use % size
```

## Everything the demo prints

```text
After the last player
  Ann, Ben, Cat, Dan; and after Dan it is Ann's turn again
  a straight list ends at Dan: every turn needs a check for null, and a jump back to the start

Joining the two ends
  a table for one points back at itself: Ann 7 -> (back to Ann 7)
  Ann 7 -> Ben 4 -> Cat 9 -> Dan 6 -> (back to Ann 7)
  the list keeps one pointer, last = Dan 6; the first is one step on, last.next = Ann 7
  six turns: Ann 7, Ben 4, Cat 9, Dan 6, Ann 7, Ben 4: 1 step each, and nothing special happens after Dan

Joining and leaving the game
  insertAtEnd(Eve): 0 steps, 3 pointers set
  Fay sits down at position 2, and Ann leaves: 1 pointer changed
  Ben 4 -> Fay 3 -> Cat 9 -> Dan 6 -> Eve 0 -> (back to Ben 4)
  search(Dan) = 3: that many turns to wait, 4 comparisons, depth 4
  search(Ann) = -1: one whole lap, 5 comparisons

Going home
  deleteAtBeginning() = Ben 4: 0 steps
  deleteAtEnd() = Eve 0: 2 steps round to the node before it
  when nobody is left: underflow: the list is empty

Last one standing
  five players, and every third one is out: who is left?
  one player: position 0 wins; n players: (the winner among n - 1, plus 3) mod n
  winnerPosition(5, 3) = 3, the fourth player, in 5 calls and without a list

One list, any type
  GenericRecursiveCircularLinkedList<Character> for a traffic light: R -> G -> Y -> (back to R)
  adding a Player to it does not compile; search and deleteByKey call equals

How deep the calls go
  there is no null to stop at: the base case is the last node of the lap
  counting a table of 1,000,000: StackOverflowError, one waiting call for each node

Good days and bad days
  next turn, insert at either end, delete at the beginning: 1 step in every case
  search, and delete by key, among 1,000: best 1, average 500.5, worst 1,000 comparisons
  delete at the end: a whole lap to find the node before the last, O(n), every time
  space: one node and one pointer for each element, O(n); and O(n) of call stack for each lap
  already in Java: nothing circular in java.util; games usually keep an index and use % size
```

[Back to the project](../README.md)

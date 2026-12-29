# Persistent List, explained

**A list that never changes: each edit gives a new one, and nearly everything is shared.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Going back to yesterday

![how can we keep every earlier state?](images/going-back-to-yesterday.svg)

*how can we keep every earlier state?*

Ann writes a letter to Ben, and changes it again and again. Sometimes she wants to go back to an earlier state. We could make a full copy of the letter before each change. But with a thousand lines and a thousand changes, that is a million lines. Is there a better way?

```text
a letter is changed again and again, and we want to be able to go back to every earlier state
a full copy before each change: with 1,000 lines and 1,000 changes, that is a million lines
```

## A list that never changes

![nobody will ever change these nodes](images/a-list-that-never-changes.svg)

*nobody will ever change these nodes*

Here is the idea: we never change a list. Each change makes a new list, and the old one stays as it was. That sounds like a lot of work. But when nothing ever changes, two lists can safely share their nodes. So the new list only needs a few nodes of its own.

```text
so never change a list, but make a new one that uses as much as it can of the old one
first:  Dear Ben, / how are you? / Yours, Ann
```

## One more line at the front

![one node made, three shared](images/one-more-line-at-the-front.svg)

*one node made, three shared*

Ann puts the day at the front: Monday. We make one new node, and it leads to the old first one. That is the whole new letter. The green nodes are shared, they are there only once. And the first letter does not even know that there is one more node in front of it.

```text
1 new node leads to the old first one: 1 made, 3 shared
```

## Changing a line

![all in front of the change is made again](images/changing-a-line.svg)

*all in front of the change is made again*

Now she changes a line in the middle. How are you becomes come to tea. The new line gets a new node. But the node before it still leads to the old line, and we must not change it. So we make this one again too. And then the one before that, up to the front. Three nodes are made. The one behind the change is shared. Each call makes one node, and the next call takes care of the rest of the list.

```text
and so on up to the front: 3 made, 1 shared, the one behind the change
```

## Out, and in

![nothing made, and then three](images/out-and-in.svg)

*nothing made, and then three*

Monday is taken out again. For that, nothing has to be made at all. The new letter just begins at the second node. Then one more line goes in: Bring Cat! Again, the nodes in front of it are made again, and the ones behind it are shared.

```text
the first line is taken out: 0 made, all others shared
```

## Everything is still there

![undo is just taking the old one](images/everything-is-still-there.svg)

*undo is just taking the old one*

All earlier letters are still there, exactly as they were. To undo a change, Ann just takes the letter before it. That takes no time at all. Each node counts how many lead to it. When nobody does any more, it is removed.

```text
first:  Dear Ben, / how are you? / Yours, Ann
second: Monday / Dear Ben, / how are you? / Yours, Ann
third:  Monday / Dear Ben, / come to tea! / Yours, Ann
to undo a change is just to take the list before it, and that takes no time at all
each node counts how many lead to it, and with 0 it is freed
```

## Any type of value

![a line and its author](images/any-type-of-value.svg)

*a line and its author*

The list can hold other things too, for example lines that also know who has written them. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a list of structs: Hello! by Ben, then Hello you! by Cat
```

## How deep the calls go

![one waiting call for each node](images/how-deep-the-calls-go.svg)

*one waiting call for each node*

But there is a danger. To change the last line, each call waits for the next one, all the way to the end. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped. A loop has no such limit. So long lists are changed with loops.

```text
changing the last of 1,000,000 lines: the call stack overflowed and the operating system stopped the process, one waiting call for each node
a loop has no such limit, so long lists are changed with loops
```

## What it costs

![O(1) at the front, O(n) at the end](images/what-it-costs.svg)

*O(1) at the front, O(n) at the end*

What does it cost? A change at the front makes one node, or none. That is the best case, O of one. In a list of a thousand lines, a change makes five hundred nodes on average, and a thousand at worst, at the very end. So that is O of N. A full copy would always make a thousand. The space is O of N for the first list, and then only the new nodes for each change. And while a node at the end is changed, the waiting calls need O of N on the call stack. To sum up: what never changes can be shared by everybody.

```text
1,000 lines, and each is changed once: best 1, average 500.5, worst 1000 nodes made
```

## Everything the demo prints

```text
Going back to yesterday
  a letter is changed again and again, and we want to be able to go back to every earlier state
  a full copy before each change: with 1,000 lines and 1,000 changes, that is a million lines

A list that never changes
  so never change a list, but make a new one that uses as much as it can of the old one
  first:  Dear Ben, / how are you? / Yours, Ann

One more line at the front
  second: Monday / Dear Ben, / how are you? / Yours, Ann
  1 new node leads to the old first one: 1 made, 3 shared
  first:  Dear Ben, / how are you? / Yours, Ann
  it does not even know that there is one more node in front of it

Changing a line
  third:  Monday / Dear Ben, / come to tea! / Yours, Ann
  the new line needs a new node, and the node before it must lead to the new one, so it is made again too
  and so on up to the front: 3 made, 1 shared, the one behind the change

Taking a line out, and putting one in
  fourth: Dear Ben, / come to tea! / Yours, Ann
  the first line is taken out: 0 made, all others shared
  fifth:  Dear Ben, / come to tea! / Bring Cat! / Yours, Ann
  one more line at place 2: 3 made, 1 shared

Everything is still there
  first:  Dear Ben, / how are you? / Yours, Ann
  second: Monday / Dear Ben, / how are you? / Yours, Ann
  third:  Monday / Dear Ben, / come to tea! / Yours, Ann
  to undo a change is just to take the list before it, and that takes no time at all
  each node counts how many lead to it, and with 0 it is freed

Any type of value
  a list of structs: Hello! by Ben, then Hello you! by Cat

How deep the calls go
  changing the last of 1,000,000 lines: the call stack overflowed and the operating system stopped the process, one waiting call for each node
  a loop has no such limit, so long lists are changed with loops

Good days and bad days
  1,000 lines, and each is changed once: best 1, average 500.5, worst 1000 nodes made
  a full copy would make 1,000 each time, so a change near the front is nearly free
  with_first and without_first: always O(1)
  get, with_value, with_inserted and without: best O(1) at the front, average and worst O(n)
  space: O(n) for the first list, and for each change only the nodes that it makes
  and O(n) of call stack while a node at the end is changed
  already in C: nothing
```

[Back to the project](../README.md)

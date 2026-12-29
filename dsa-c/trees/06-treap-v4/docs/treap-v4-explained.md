# Treap, explained

**Tickets come in order, which is bad for a search tree, so each ticket draws a random number that decides its height.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Tickets come in order

![in order, they make a line](images/tickets-come-in-order.svg)

*in order, they make a line*

A ticket office gives out ticket one, then two, then three, and it must find any of them quickly. For a plain search tree this is the worst possible order. Each ticket goes to the right of the last, and the tree becomes one long line. If only the tickets came in a mixed order! But nobody can choose that.

```text
a ticket office gives out ticket 1, then 2, then 3, and must find any of them quickly
that is the worst order for a plain search tree, which becomes one long line
tickets in a random order would make a low tree, but nobody can choose the order
```

## A number out of a hat

![the higher draw stands above](images/a-number-out-of-a-hat.svg)

*the higher draw stands above*

So chance has to help. Every ticket draws a number out of a hat. In the picture, it is the small number at its side. The rule: whoever has drawn the higher number stands above. Ticket one has drawn forty, two has ninety, and three has ten. So two is at the top. From left to right, the tickets are in order. From top to bottom, the draws go down. It is a search tree and a heap in one, and the name treap is made of both words.

```text
so every ticket also draws a number, and a higher number goes above a lower one
ticket 1 draws 40, 2 draws 90 and 3 draws 10
as (left, ticket:draw, right): (1:40 2:90 3:10)
from left to right the tickets are in order; from top to bottom the draws go down
```

## A new ticket

![70 is above 10, but below 90](images/a-new-ticket.svg)

*70 is above 10, but below 90*

Ticket four comes, and draws seventy. First it takes its place as in any search tree, at the right of three. But seventy is more than three's ten. So the tree turns there, four comes up, and three goes down. Above it is ninety, and there it stops.

```text
ticket 4 draws 70: below 90, but above 10, so 3 goes down on its left
(1:40 2:90 (3:10 4:70 -))
```

## A lucky draw

![95 goes to the very top](images/a-lucky-draw.svg)

*95 goes to the very top*

Ticket five draws ninety five, the highest number so far. It climbs all the way to the top, and all smaller tickets are on its left. Then come six and seven, with sixty and eighty.

```text
ticket 5 draws 95, the highest, so it goes to the very top, with all smaller tickets on its left
((1:40 2:90 (3:10 4:70 -)) 5:95 -)
6 draws 60 and 7 draws 80: ((1:40 2:90 (3:10 4:70 -)) 5:95 (6:60 7:80 -))
```

## Two parts are merged

![the higher draw always goes above](images/two-parts-are-merged.svg)

*the higher draw always goes above*

Ticket five is finished and leaves. What remains is two trees, the smaller tickets and the larger ones. They are merged from the top. Compare the two at the top, and the higher draw goes above. Do the same again below it, until one side is empty.

```text
ticket 5 leaves two parts, the smaller tickets and the larger ones
they are merged: again and again, the top with the higher draw goes above: (1:40 2:90 ((3:10 4:70 6:60) 7:80 -))
contains 5: no, contains 6: yes; the tickets left are 1, 2, 3, 4, 6, 7
```

## Always the same tree

![the same draws give the same tree](images/always-the-same-tree.svg)

*the same draws give the same tree*

Now give out the same tickets, with the same draws, in another order. The tree is exactly the same. Only the draws decide who stands above whom, never the order of arrival. So it is always as if the tickets had come in a mixed order.

```text
the same tickets with the same draws, given out in another order: (1:40 2:90 ((3:10 4:70 6:60) 7:80 -))
it is the same tree, because only the draws decide who is above whom
```

## Tickets with names

![ordered by the ticket&#x27;s number](images/tickets-with-names.svg)

*ordered by the ticket's number*

A ticket may also carry a name. The key is then a number with a name, ordered by the number. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a treap of structs, ordered by number: 10 Ben, 11 Cat, 12 Ann
```

## What it costs

![O(log n) on average](images/what-it-costs.svg)

*O(log n) on average*

What does it cost? One thousand tickets that arrive in order need eleven comparisons on average, and twenty at worst. Only if the draws themselves happened to be in order would the tree be a line. With one thousand random draws, that is next to impossible. So searching, putting in and taking out are O of log n on average, and O of n at worst. The recursive form makes one call for each row, so it needs only a few. The space is O of n. To sum up: a treap has very simple rules, and lets chance keep the tree low.

```text
1,000 tickets that arrived in a mixed order: best 1, average 12.1, worst 24 tickets looked at
1,000 tickets that arrived in order: best 1, average 11.3, worst 20 tickets looked at
1,000 tickets whose draws happen to be in order too: best 1, average 500.5, worst 1000 tickets looked at
no order of arrival can cause that bad day, only the draws, and they are next to impossible
contains, insert and delete: best O(1) for the ticket at the top, average O(log n), worst O(n)
call stack: one call for each row, 20 deep at most for the tickets that arrived in order
space: O(n), two pointers and one drawn number for each ticket
already in C: nothing in the standard library
```

## Everything the demo prints

```text
Tickets come in order
  a ticket office gives out ticket 1, then 2, then 3, and must find any of them quickly
  that is the worst order for a plain search tree, which becomes one long line
  tickets in a random order would make a low tree, but nobody can choose the order

A number out of a hat
  so every ticket also draws a number, and a higher number goes above a lower one
  ticket 1 draws 40, 2 draws 90 and 3 draws 10
  as (left, ticket:draw, right): (1:40 2:90 3:10)
  from left to right the tickets are in order; from top to bottom the draws go down

A new ticket
  ticket 4 draws 70: below 90, but above 10, so 3 goes down on its left
  (1:40 2:90 (3:10 4:70 -))

A lucky draw
  ticket 5 draws 95, the highest, so it goes to the very top, with all smaller tickets on its left
  ((1:40 2:90 (3:10 4:70 -)) 5:95 -)
  6 draws 60 and 7 draws 80: ((1:40 2:90 (3:10 4:70 -)) 5:95 (6:60 7:80 -))

A ticket is finished
  ticket 5 leaves two parts, the smaller tickets and the larger ones
  they are merged: again and again, the top with the higher draw goes above: (1:40 2:90 ((3:10 4:70 6:60) 7:80 -))
  contains 5: no, contains 6: yes; the tickets left are 1, 2, 3, 4, 6, 7

The order they came in does not matter
  the same tickets with the same draws, given out in another order: (1:40 2:90 ((3:10 4:70 6:60) 7:80 -))
  it is the same tree, because only the draws decide who is above whom

Any key with an order
  a treap of structs, ordered by number: 10 Ben, 11 Cat, 12 Ann

Good days and bad days
  1,000 tickets that arrived in a mixed order: best 1, average 12.1, worst 24 tickets looked at
  1,000 tickets that arrived in order: best 1, average 11.3, worst 20 tickets looked at
  1,000 tickets whose draws happen to be in order too: best 1, average 500.5, worst 1000 tickets looked at
  no order of arrival can cause that bad day, only the draws, and they are next to impossible
  contains, insert and delete: best O(1) for the ticket at the top, average O(log n), worst O(n)
  call stack: one call for each row, 20 deep at most for the tickets that arrived in order
  space: O(n), two pointers and one drawn number for each ticket
  already in C: nothing in the standard library
```

[Back to the project](../README.md)

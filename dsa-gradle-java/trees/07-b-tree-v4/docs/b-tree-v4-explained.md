# B-Tree, explained

**A library's cards in drawers: walking to a drawer is slow and reading its cards is quick, so each drawer holds many.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Walking is slow, reading is quick

![many cards for each walk](images/walking-is-slow-reading-is-quick.svg)

*many cards for each walk*

A library has a card for every book, in drawers along the walls. Walking to a drawer takes long. Looking through the cards in an open drawer is quick. If each drawer had only one card, as in a search tree, finding one of a thousand cards would take ten walks. So put many cards in each drawer. A computer's disk is just like that: slow to reach a place, but quick to read all that lies there.

```text
a library has a card for every book, in order of the book's number, in drawers along the walls
walking to a drawer takes long; looking through the cards in an open one is quick
a search tree with one card in each drawer means ten walks to find one card in 1,000
so put many cards in each drawer; a disk works the same way, slow to reach a block, quick to read it
```

## The first drawer

![room for three cards](images/the-first-drawer.svg)

*room for three cards*

Our drawers are small, so that we can see what happens. Each has room for three cards. Ten, twenty and thirty lie in the first one, in order.

```text
our drawers are small, with room for 3 cards: [10 20 30]
```

## A full drawer is split

![the middle card goes up](images/a-full-drawer-is-split.svg)

*the middle card goes up*

Card forty does not fit. So the drawer is split. The middle card, twenty, goes up into a new drawer. The smaller cards stay in one drawer on the left, and the larger ones get another on the right. The top drawer now shows the way: below twenty, go left, above twenty, go right.

```text
card 40 does not fit, so the middle card, 20, goes up, and each half gets its own drawer
([10] 20 [30 40])
the top drawer now says: below 20, open the left one; above 20, the right one
```

## Growing at the top

![all lowest drawers are equally far away](images/growing-at-the-top.svg)

*all lowest drawers are equally far away*

More cards come, up to one hundred. Again and again a drawer is full, is split, and sends its middle card up. When the top drawer is full, it is split too, and there is a new top. So the tree never grows at the bottom. A new row appears only at the top, and all the lowest drawers are always equally far away.

```text
50: ([10] 20 [30 40 50])
60: ([10] 20 [30] 40 [50 60])
70: ([10] 20 [30] 40 [50 60 70])
80: ([10] 20 [30] 40 [50] 60 [70 80])
90: (([10] 20 [30]) 40 ([50] 60 [70 80 90]))
100: (([10] 20 [30]) 40 ([50] 60 [70] 80 [90 100]))
a new row only ever appears at the top, so all the lowest drawers are equally far away
```

## Finding a card

![three drawers opened](images/finding-a-card.svg)

*three drawers opened*

Where is card seventy? It is above forty, so go right. It is between sixty and eighty, so take the drawer in the middle. There it is, after opening three drawers. Seventy five would be in the same drawer. It is not there, and below there is nothing, so it does not exist.

```text
contains(70) = true after opening 3 drawers
contains(75) = false after opening 3: below that there is nothing
```

## Taking cards out

![drawers are joined, and one row goes away](images/taking-cards-out.svg)

*drawers are joined, and one row goes away*

When cards are taken out, a drawer may become empty. Then it borrows a card from its neighbour, or it is joined with the neighbour into one. This can go on up to the top, and then a whole row disappears. The tree shrinks just as it has grown, at the top.

```text
without 90: (([10] 20 [30]) 40 ([50] 60 [70] 80 [100]))
without 10 its drawer would be empty, so it is joined with the next one: (([20 30] 40 [50]) 60 ([70] 80 [100]))
without 80 the drawers around it are joined as well, up to the top, and a whole row goes away: ([20 30] 40 [50] 60 [70 100])
```

## Books by number

![ordered by the book&#x27;s number](images/books-by-number.svg)

*ordered by the book's number*

The cards may hold more than a number. Here each key is a book, with a number and a title, ordered by the number. In Java, the type is written in angle brackets, and the compiler refuses to put anything else in.

```text
GenericRecursiveBTree<Book>, ordered by number: 510 Counting, 641 Soups, 790 Chess, 813 Emma
```

## What it costs

![O(log n), with very few drawers](images/what-it-costs.svg)

*O(log n), with very few drawers*

What does it cost? With three cards in a drawer, one thousand cards need nine open drawers at worst. With ninety nine in a drawer, it is two! About as many cards are compared, but far fewer drawers are opened, and opening is what takes the time. A million cards never need more than four. So the recursive calls are only a few deep. Searching, putting in and taking out are O of log n, on average and at worst. The space is O of n. To sum up: when reaching a place is slow, take much with you each time. Nearly all databases and file systems are built like this.

```text
1,000 cards that arrived in order, up to 3 in a drawer: best 1, average 8.0, worst 9 drawers opened
cards compared: best 3, average 13.5, worst 19
call stack: one call for each row, 9 deep at most
1,000 cards that arrived in order, up to 99 in a drawer: best 1, average 2.0, worst 2 drawers opened
cards compared: best 5, average 12.0, worst 13
call stack: one call for each row, 2 deep at most
about as many cards are compared, but far fewer drawers are opened
a million cards, up to 99 in a drawer, never need more than 4 drawers
contains, insert and remove: best O(1), average and worst O(log n), whatever order the cards arrive in
space: O(n), and every drawer but the top one is always about half full or more
already in Java: nothing; databases and file systems are where B-trees live
```

## Everything the demo prints

```text
A room full of drawers
  a library has a card for every book, in order of the book's number, in drawers along the walls
  walking to a drawer takes long; looking through the cards in an open one is quick
  a search tree with one card in each drawer means ten walks to find one card in 1,000
  so put many cards in each drawer; a disk works the same way, slow to reach a block, quick to read it

The first drawer
  our drawers are small, with room for 3 cards: [10 20 30]

A full drawer is split
  card 40 does not fit, so the middle card, 20, goes up, and each half gets its own drawer
  ([10] 20 [30 40])
  the top drawer now says: below 20, open the left one; above 20, the right one

The catalogue grows at the top
  50: ([10] 20 [30 40 50])
  60: ([10] 20 [30] 40 [50 60])
  70: ([10] 20 [30] 40 [50 60 70])
  80: ([10] 20 [30] 40 [50] 60 [70 80])
  90: (([10] 20 [30]) 40 ([50] 60 [70 80 90]))
  100: (([10] 20 [30]) 40 ([50] 60 [70] 80 [90 100]))
  a new row only ever appears at the top, so all the lowest drawers are equally far away

Finding a card
  contains(70) = true after opening 3 drawers
  contains(75) = false after opening 3: below that there is nothing

Cards taken out
  without 90: (([10] 20 [30]) 40 ([50] 60 [70] 80 [100]))
  without 10 its drawer would be empty, so it is joined with the next one: (([20 30] 40 [50]) 60 ([70] 80 [100]))
  without 80 the drawers around it are joined as well, up to the top, and a whole row goes away: ([20 30] 40 [50] 60 [70 100])

Any key with an order
  GenericRecursiveBTree<Book>, ordered by number: 510 Counting, 641 Soups, 790 Chess, 813 Emma

Good days and bad days
  1,000 cards that arrived in order, up to 3 in a drawer: best 1, average 8.0, worst 9 drawers opened
    cards compared: best 3, average 13.5, worst 19
    call stack: one call for each row, 9 deep at most
  1,000 cards that arrived in order, up to 99 in a drawer: best 1, average 2.0, worst 2 drawers opened
    cards compared: best 5, average 12.0, worst 13
    call stack: one call for each row, 2 deep at most
  about as many cards are compared, but far fewer drawers are opened
  a million cards, up to 99 in a drawer, never need more than 4 drawers
  contains, insert and remove: best O(1), average and worst O(log n), whatever order the cards arrive in
  space: O(n), and every drawer but the top one is always about half full or more
  already in Java: nothing; databases and file systems are where B-trees live
```

[Back to the project](../README.md)

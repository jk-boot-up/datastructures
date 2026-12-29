# LRU Cache, explained

**A desk with room for three books: when a fourth is needed, the one unread for longest goes back to the library.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## The library is far away

![which three books stay close?](images/the-library-is-far-away.svg)

*which three books stay close?*

Every book is in the library, but fetching one takes a long walk. The desk is close, but it has room for only three. Which three should lie on it? A book that was just read is likely to be read again. So when space is needed, the one that has not been read for the longest time goes back. In English that is: least recently used. The three first letters give the L R U cache its name.

```text
every book is in the library, but fetching one takes a long walk
the desk is close, with room for only three: which three should be on it?
a book that was just read is likely to be read again, so the one unread for longest goes back
```

## Three books are fetched

![newest in front, oldest at the back](images/three-books-are-fetched.svg)

*newest in front, oldest at the back*

Emma is read, then Dracula, then Ulysses. Each of them has to be fetched, because the desk was empty. On the desk they lie in the order in which they were read: the newest in front, the oldest at the back.

```text
read Emma: fetched from the library; newest to oldest: Emma
read Dracula: fetched from the library; newest to oldest: Dracula, Emma
read Ulysses: fetched from the library; newest to oldest: Ulysses, Dracula, Emma
```

## Reading one again

![Emma moves to the front](images/reading-one-again.svg)

*Emma moves to the front*

Now Emma is wanted again, and it is on the desk. No walk this time. Emma was the oldest, and now it is the newest. It is taken out of its place and put in front. No other book is moved.

```text
read Emma: on the desk; newest to oldest: Emma, Ulysses, Dracula
Emma was the oldest, and is now the newest: it is unlinked from the end and linked at the front
```

## A fourth book

![Dracula was at the back, and goes](images/a-fourth-book.svg)

*Dracula was at the back, and goes*

Persuasion is fetched, and the desk is full. The book at the back goes: that is Dracula, unread for longest. Emma stays, because it was read again. This is a guess about the future. Sometimes it is wrong, and here it is: Dracula is wanted next, and has to be fetched again.

```text
read Persuasion: fetched from the library, and Dracula goes back; newest to oldest: Persuasion, Emma, Ulysses
Emma stays because it was read again; Dracula had been left alone for longest
read Dracula: fetched from the library, and Ulysses goes back; newest to oldest: Dracula, Persuasion, Emma
```

## Two structures together

![the same books, in both](images/two-structures-together.svg)

*the same books, in both*

How can all this be quick? A hash table alone finds any book in one step, but it does not know which one is the oldest. A linked list alone knows the oldest, but finding a book means walking along it. So every book is in both. The table finds it, and the list, with pointers in both directions, moves it. Each of these is one step.

```text
a hash table alone finds a book in one step, but cannot say which is the oldest
a linked list alone knows the oldest, but has to be searched from one end
here every book is in both, so finding, moving and dropping it take a step each
```

## Any key, any value

![from a number to a book](images/any-key-any-value.svg)

*from a number to a book*

The desk can hold anything that is found by a key. Here the key is a number, and the value is a whole book with its title and pages. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
numbers as keys and structs as values, with room for two: adding 103 drops 102, and get 102 is a miss
number 101 is Emma, 474 pages
```

## Does the desk help?

![it depends on what is read](images/does-the-desk-help.svg)

*it depends on what is read*

Does the small desk really help? The demo reads one thousand times, mostly two favourite books. Seven hundred and forty eight times, the book is on the desk. That is a good day. On a bad day, four books are read in turn, again and again. The desk has room for three, and each book goes back just before it is wanted. It never helps, not even once. With one more place, it would help nearly every time.

```text
1,000 reads, mostly of two favourites, on a desk for 3: 748 found on the desk
1,000 reads, going round 4 books in order, on a desk for 3: 0 found on the desk
each book is dropped just before it is wanted again; on a desk for 4: 996
```

## What it costs

![O(1) on average](images/what-it-costs.svg)

*O(1) on average*

What does one read cost? Finding a book takes little more than one comparison, and moving it to the front is one step. So getting and putting are O of one on average, and O of n if every key had the same hash. The space depends only on the size of the desk, never on the size of the library. To sum up: keep close what was used last. Web browsers, databases and processors all do it.

```text
finding one of 1,000: best 1, average 1.3, worst 2 comparisons
get and put: O(1) on average, O(n) if every key has the same hash
space: O(capacity), three pointers for each entry, however many books the library has
already in C: nothing
```

## Everything the demo prints

```text
The library is far away
  every book is in the library, but fetching one takes a long walk
  the desk is close, with room for only three: which three should be on it?
  a book that was just read is likely to be read again, so the one unread for longest goes back

Three books on the desk
  read Emma: fetched from the library; newest to oldest: Emma
  read Dracula: fetched from the library; newest to oldest: Dracula, Emma
  read Ulysses: fetched from the library; newest to oldest: Ulysses, Dracula, Emma

Reading one again
  read Emma: on the desk; newest to oldest: Emma, Ulysses, Dracula
  Emma was the oldest, and is now the newest: it is unlinked from the end and linked at the front

A fourth book
  read Persuasion: fetched from the library, and Dracula goes back; newest to oldest: Persuasion, Emma, Ulysses
  Emma stays because it was read again; Dracula had been left alone for longest
  read Dracula: fetched from the library, and Ulysses goes back; newest to oldest: Dracula, Persuasion, Emma

Two structures, one set of books
  a hash table alone finds a book in one step, but cannot say which is the oldest
  a linked list alone knows the oldest, but has to be searched from one end
  here every book is in both, so finding, moving and dropping it take a step each

Any key, any value
  numbers as keys and structs as values, with room for two: adding 103 drops 102, and get 102 is a miss
  number 101 is Emma, 474 pages

Good days and bad days
  1,000 reads, mostly of two favourites, on a desk for 3: 748 found on the desk
  1,000 reads, going round 4 books in order, on a desk for 3: 0 found on the desk
  each book is dropped just before it is wanted again; on a desk for 4: 996
  finding one of 1,000: best 1, average 1.3, worst 2 comparisons
  get and put: O(1) on average, O(n) if every key has the same hash
  space: O(capacity), three pointers for each entry, however many books the library has
  already in C: nothing
```

[Back to the project](../README.md)

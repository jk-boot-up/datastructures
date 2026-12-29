# Radix Tree, explained

**Words on a phone, kept in whole pieces: letters stay together until there are two ways to go on.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Lonely letters

![one node for each letter](images/lonely-letters.svg)

*one node for each letter*

A phone keeps its words as a tree of letters, which is called a trie. For the word interview, that makes nine nodes in a row. But on the way there is no other word, and so nowhere else to go. Nine nodes for one word is a waste.

```text
a trie keeps a phone's words as a tree with one letter in each node
for interview it needs nine nodes in a row, though there is nowhere else to go on the way
```

## Keep the letters together

![cut only where the ways part](images/keep-the-letters-together.svg)

*cut only where the ways part*

So let us keep the letters together. Interview is one piece, in one node. Then comes internet. It is the same as far as inter, and then goes another way. So the piece is cut there. Now inter is on top, with net and view below it.

```text
so keep the letters together until something branches off: (interview*)
internet leaves that piece after inter, so the piece is cut there: (inter(net* view*))
```

## Two more cuts

![four words in seven nodes](images/two-more-cuts.svg)

*four words in seven nodes*

Interval has one more letter in common with interview, the v. So view is cut after the v. And intern ends in the middle of net, so net is cut as well, and the n gets a star, because a word ends there. Four words now need seven nodes. A tree with single letters would need fifteen.

```text
interval goes along one letter further, v: (inter(net* v(al* iew*)))
intern ends in the middle of net, so that is cut as well: (inter(n*(et*) v(al* iew*)))
4 words in 7 nodes, where a trie would need 15
```

## Is it a word?

![three nodes for eight letters](images/is-it-a-word.svg)

*three nodes for eight letters*

Is internet a word? Go down through inter, then n, then e t. There is a star, so yes, after only three nodes. Inter is a piece, but it has no star, so it is no word. Interest stops after inter, because no piece below starts with e.

```text
contains(internet) = true, through 3 nodes: inter, n, et
contains(inter) = false: a piece, but not a word
contains(interest) = false: after inter, no piece starts with e
```

## What the phone suggests

![every word below the piece](images/what-the-phone-suggests.svg)

*every word below the piece*

You type i, n, t, e, r, v, and the phone suggests interval and interview. What if you type only i, n? That ends in the middle of the piece inter. This is no problem. The rest of the piece comes with it, and so all four words are suggested.

```text
i, n, t, e, r, v: interval, interview
i, n: intern, internet, interval, interview
the letters typed may end in the middle of a piece; then the rest of the piece comes with them
```

## Pieces grow together again

![joined again: net, and view](images/pieces-grow-together-again.svg)

*joined again: net, and view*

When interval is taken out, only one way goes on after the v. Then v and i e w are joined into one piece again. The same happens after intern is gone. So the tree is always as small as it can be.

```text
without interval nothing branches after v, so v and iew are one piece again: (inter(n*(et*) view*))
without intern, n and et are too: (inter(net* view*))
```

## One call for each piece

![one call for each piece](images/one-call-for-each-piece.svg)

*one call for each piece*

In this project the search is a function that calls itself. Each call compares one piece, and hands the rest of the word to the next call. There are fewer pieces than letters, so there are only a few calls.

```text
call stack: one call for each piece and one for the end of the word, 4 deep here
```

## What it costs

![the same speed, much less space](images/what-it-costs.svg)

*the same speed, much less space*

What does it cost? Among one thousand words of six letters, a search goes through three nodes instead of six. All letters are still compared, so it is O of the length of the word. The gain is in the space. Those words need about one thousand one hundred nodes, where a trie needs more than four thousand. There are never more than two nodes for each word, however long the words are. To sum up: do not split what belongs together. Computers on the internet use such a tree to decide where to send data.

```text
among 1,000 words of six letters, finding one goes through 3 nodes instead of 6
contains, insert and remove: O(length of the word), since all its letters are still compared
space: 1,111 nodes, where a trie needs 4,111
at worst it needs two nodes for each word, and never more, however long the words are
already in Java: nothing; computers on the internet use such a tree to decide where to send data
```

## Everything the demo prints

```text
Lonely letters
  a trie keeps a phone's words as a tree with one letter in each node
  for interview it needs nine nodes in a row, though there is nowhere else to go on the way

A whole piece in one node
  so keep the letters together until something branches off: (interview*)
  internet leaves that piece after inter, so the piece is cut there: (inter(net* view*))
  interval goes along one letter further, v: (inter(net* v(al* iew*)))
  intern ends in the middle of net, so that is cut as well: (inter(n*(et*) v(al* iew*)))
  4 words in 7 nodes, where a trie would need 15

Is it a word?
  contains(internet) = true, through 3 nodes: inter, n, et
  contains(inter) = false: a piece, but not a word
  contains(interest) = false: after inter, no piece starts with e

What the phone suggests
  i, n, t, e, r, v: interval, interview
  i, n: intern, internet, interval, interview
  the letters typed may end in the middle of a piece; then the rest of the piece comes with them

A word taken out
  without interval nothing branches after v, so v and iew are one piece again: (inter(n*(et*) view*))
  without intern, n and et are too: (inter(net* view*))

Good days and bad days
  among 1,000 words of six letters, finding one goes through 3 nodes instead of 6
  contains, insert and remove: O(length of the word), since all its letters are still compared
  best O(1), when no word starts with its first letter
  call stack: one call for each piece and one for the end of the word, 4 deep here
  space: 1,111 nodes, where a trie needs 4,111
  at worst it needs two nodes for each word, and never more, however long the words are
  already in Java: nothing; computers on the internet use such a tree to decide where to send data
```

[Back to the project](../README.md)

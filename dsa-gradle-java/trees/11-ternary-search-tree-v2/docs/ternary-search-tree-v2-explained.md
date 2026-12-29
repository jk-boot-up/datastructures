# Ternary Search Tree, explained

**A spell-checker's word list: each node has one letter and three ways on, so there are no empty places.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Too many empty places

![most places are never used](images/too-many-empty-places.svg)

*most places are never used*

A spell-checker needs a list of all words. A tree of letters, called a trie, finds any word in a few steps. But each of its nodes has twenty six places for the next letter, one for each letter of the alphabet, and nearly all of them are empty. That is a lot of memory for nothing.

```text
a spell-checker needs a list of all words, and a trie finds any of them in a few steps
but each node of a trie has 26 places for the next letter, and nearly all are empty
```

## One letter, three ways on

![the same letter: down the middle](images/one-letter-three-ways-on.svg)

*the same letter: down the middle*

Here a node has only one letter, and three ways to go on. If our letter is the same, go down in the middle, to the next letter of the word. If it is smaller, go left. If it is larger, go right. The word then goes straight down the middle: t, h, e, n.

```text
here a node has one letter; when it fits, go on in the middle: t>h>e>n*
```

## Smaller left, larger right

![a is left of e, and i is right of it](images/smaller-left-larger-right.svg)

*a is left of e, and i is right of it*

Than begins with t, h as well, but then it needs an a, and there is an e. A is smaller than e, so it goes to the left of e. Thin needs an i, which is larger, and goes to the right. This also has the i, and needs an s, to the right of the n. So at each place in a word, the letters make a small search tree.

```text
than fits up to e, where it needs an a: smaller, so to the left of e
thin needs an i, to the right of e, and this an s, to the right of its n: t>h>(a>n* e>n* i>(- n* s*))
```

## Is it a word?

![six letters compared](images/is-it-a-word.svg)

*six letters compared*

Is this in the list? Compare t, and go down. H, and go down. E is not i, so go to the right. I, and go down. N is not s, so go right again. There is the s, with a star. Six letters were compared. For thus, the search ends after four, because nothing stands to the right of the i.

```text
contains(this) = true after comparing 6 letters: t, h, e, i, n, s
contains(thus) = false after 4: nothing is to the right of i
```

## An unreadable letter

![all three ways, at one place only](images/an-unreadable-letter.svg)

*all three ways, at one place only*

Somebody could not read one letter of a word: t, h, something, n. Which words fit? At the unreadable letter, the search goes all three ways, and everywhere else only one. It finds than, then and thin. Words with the same beginning are found in the same way as in a trie.

```text
someone could not read a letter: th?n fits than, then, thin
thi? fits thin, this; ??? fits she
at a question mark the search goes all three ways, and otherwise only one
words that start with th, in order: than, then, thin, this
```

## Taking a word out

![a and i are joined](images/taking-a-word-out.svg)

*a and i are joined*

Then is taken out, so its e and its n are no longer needed. But the e had two neighbours, the a on its left and the i on its right. They are joined, just as in a search tree, and all other words are still found.

```text
without then, a and i are joined, and 12 nodes are left: (s>h>e* t>h>(a>n* i>(- n* s*) -) w>e*)
```

## One call for each comparison

![one call for each letter compared](images/one-call-for-each-comparison.svg)

*one call for each letter compared*

In this project, the search is a function that calls itself. Each call compares one letter, and then goes left, right, or down the middle. The deepest search among one thousand words is thirty three calls, which is no danger.

```text
call stack: one call for each letter compared, 33 deep for the last word from A to Z
```

## What it costs

![O(length + log n) on average](images/what-it-costs.svg)

*O(length + log n) on average*

What does it cost? Among one thousand words of six letters, thirteen letters are compared on average, if the words arrived in a mixed order. If they arrived from A to Z, each new letter goes to the right of the last, and it takes longer. On average that is O of the length of the word, plus log n. There are as many nodes as in a trie, but each has three ways on instead of twenty six. To sum up: it is a little slower than a trie, and needs much less memory.

```text
1,000 words that arrived in a mixed order: best 6, average 13.0, worst 20 letters compared
1,000 words that arrived from A to Z: best 6, average 19.5, worst 33 letters compared
contains, insert and remove: O(length + log n) on average; at worst O(length x letters in one place)
call stack: one call for each letter compared, 33 deep for the last word from A to Z
space: 4,110 nodes, as many as a trie, but with 3 ways on in each instead of 26
already in Java: nothing
```

## Everything the demo prints

```text
A word list that must be small
  a spell-checker needs a list of all words, and a trie finds any of them in a few steps
  but each node of a trie has 26 places for the next letter, and nearly all are empty

One letter, three ways on
  here a node has one letter; when it fits, go on in the middle: t>h>e>n*
  than fits up to e, where it needs an a: smaller, so to the left of e
  as (left letter>middle right), with a star where a word ends: t>h>(a>n* e>n* -)
  thin needs an i, to the right of e, and this an s, to the right of its n: t>h>(a>n* e>n* i>(- n* s*))
  she and we: (s>h>e* t>h>(a>n* e>n* i>(- n* s*)) w>e*)

Is it a word?
  contains(this) = true after comparing 6 letters: t, h, e, i, n, s
  contains(thus) = false after 4: nothing is to the right of i

What could it have been?
  someone could not read a letter: th?n fits than, then, thin
  thi? fits thin, this; ??? fits she
  at a question mark the search goes all three ways, and otherwise only one
  words that start with th, in order: than, then, thin, this

A word taken out
  without then, a and i are joined, and 12 nodes are left: (s>h>e* t>h>(a>n* i>(- n* s*) -) w>e*)

Good days and bad days
  1,000 words that arrived in a mixed order: best 6, average 13.0, worst 20 letters compared
  1,000 words that arrived from A to Z: best 6, average 19.5, worst 33 letters compared
  in order, each new letter goes to the right of the last, and the letters of one place make a line
  contains, insert and remove: O(length + log n) on average; at worst O(length x letters in one place)
  best O(1), when the first letter is already missing
  call stack: one call for each letter compared, 33 deep for the last word from A to Z
  space: 4,110 nodes, as many as a trie, but with 3 ways on in each instead of 26
  already in Java: nothing
```

[Back to the project](../README.md)

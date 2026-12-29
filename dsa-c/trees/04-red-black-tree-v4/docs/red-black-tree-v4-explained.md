# Red-Black Tree, explained

**A dictionary typed in from A to Z: two colours and two rules keep the tree from becoming a long line.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Typed in from A to Z

![a sorted list makes a long line](images/typed-in-from-a-to-z.svg)

*a sorted list makes a long line*

Somebody types in a dictionary, from A to Z. In a plain search tree, each word comes after the last one, so it hangs to its right. The tree becomes one long line, and to find the last word, all the others are looked at. We need a tree that keeps itself low.

```text
in a plain search tree, every new word would hang to the right of the last
the tree would be one long line, and the last word would take a look at every other
```

## Two colours, two rules

![no two reds in a row, equal blacks on every way](images/two-colours-two-rules.svg)

*no two reds in a row, equal blacks on every way*

Now every word gets a colour, red or black. And there are two rules. First: a red word never has a red word directly below it. Second: every way down from the top passes the same number of black words. What does that give us? One way may be black, black. Another may be black, red, black, red. So one way can be at most twice as long as another, and the tree stays low.

```text
every word is red or black
a red word never has a red word directly below it
every way down from the top passes the same number of black words
so one way can be at most twice as long as another: black, red, black, red beside black, black
```

## New words come in red

![a new word is red](images/new-words-come-in-red.svg)

*a new word is red*

The first word, ant, is black. Bee comes to its right, and it is red. A new word is always red, because then the number of black words does not change, and only the first rule can break. Here it does not, since ant is black.

```text
a red word does not change the number of black ones, so only the first rule can break
ant and bee, as (left, word, right), with a star for red: (- ant bee*)
```

## Two reds in a row

![bee comes up and turns black](images/two-reds-in-a-row.svg)

*bee comes up and turns black*

Cat comes below bee. Both are red, and that is not allowed. On the other side of ant there is nothing. So the tree turns. Bee comes up and becomes black, and ant goes down and becomes red.

```text
cat comes below bee, and both are red, so bee comes up and turns black
(ant* bee cat*)
```

## Red on both sides

![ant and cat turn black, and nothing moves](images/red-on-both-sides.svg)

*ant and cat turn black, and nothing moves*

Dog comes below cat, and again there are two reds in a row. But this time the word on the other side, ant, is red as well. Then nothing has to move. Ant and cat both turn black, and both rules hold again. Changing a colour is even cheaper than a turn.

```text
dog comes below cat, and both are red, but ant is red as well
ant and cat turn black, and nothing has to move: (ant bee (- cat dog*))
```

## Eight words from A to Z

![eight words in four rows](images/eight-words-from-a-to-z.svg)

*eight words in four rows*

Eel, fox, gnu and hen are typed in. Each time, the tree changes some colours or turns. Now dog is at the top, and eight words stand in four rows. Every way down passes two black words. Hen, the last word, is found after looking at four.

```text
eel: (ant bee (cat* dog eel*))
fox: (ant bee (cat dog* (- eel fox*)))
gnu: (ant bee (cat dog* (eel* fox gnu*)))
hen: ((ant bee* cat) dog (eel fox* (- gnu hen*)))
8 words in 4 rows, with 2 black words on every way down
hen, the last word typed in, is found after looking at 4 words
```

## Taking words out

![bee turns black in place of ant](images/taking-words-out.svg)

*bee turns black in place of ant*

Hen is red, so it simply goes. No way loses a black word. Ant is black, and that is harder: the ways through it now have one black word too few. So the colours around it are changed, and bee turns black. Sometimes a turn is needed as well, but never more than a few.

```text
hen is red, so it just goes: ((ant bee* cat) dog (eel fox* gnu))
ant is black, so the ways through it are now one black short, and colours change to make up for it
((- bee cat*) dog (eel fox* gnu))
```

## Words with a meaning

![ordered by the word](images/words-with-a-meaning.svg)

*ordered by the word*

In a real dictionary each word has a meaning. Here the keys are entries, a word together with its meaning, ordered by the word. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a tree of structs, ordered by the word: elm = another tree, ivy = a climber, oak = a tree
```

## What it costs

![O(log n), even at worst](images/what-it-costs.svg)

*O(log n), even at worst*

What does it cost? One thousand words from A to Z need nine comparisons on average, and seventeen at worst. In a plain search tree it would be one thousand. So searching, putting in and taking out are O of log n, even at worst. A million words never make more than thirty nine rows. So the calls of the recursive form stay few, and cannot fill the call stack. An A V L tree is a little lower, but this one needs less repair when it changes. That is why the sorted maps and sets of many languages are red-black trees. The space is O of n: two pointers and a colour for each word.

```text
1,000 words that arrived in a mixed order: best 1, average 9.2, worst 12 words looked at
1,000 words that arrived from A to Z: best 1, average 9.4, worst 17 words looked at
a plain search tree looks at 1,000 words to find the last of those
the price: at most two turns for each new word and three for each one taken out, each O(1)
contains, insert and delete: O(log n) on average and at worst; best O(1), when the first word is the one sought
call stack: 18 calls deep to look for a word beyond the last one
it cannot overflow: a million words never make more than 39 rows
space: O(n), two pointers and one colour for each word
already in C: nothing in the standard library
```

## Everything the demo prints

```text
A dictionary typed in from A to Z
  in a plain search tree, every new word would hang to the right of the last
  the tree would be one long line, and the last word would take a look at every other

Two colours, two rules
  every word is red or black
  a red word never has a red word directly below it
  every way down from the top passes the same number of black words
  so one way can be at most twice as long as another: black, red, black, red beside black, black

New words come in red
  a red word does not change the number of black ones, so only the first rule can break
  ant and bee, as (left, word, right), with a star for red: (- ant bee*)

Two reds in a row: turn
  cat comes below bee, and both are red, so bee comes up and turns black
  (ant* bee cat*)

Reds on both sides: change colours
  dog comes below cat, and both are red, but ant is red as well
  ant and cat turn black, and nothing has to move: (ant bee (- cat dog*))

The next words
  eel: (ant bee (cat* dog eel*))
  fox: (ant bee (cat dog* (- eel fox*)))
  gnu: (ant bee (cat dog* (eel* fox gnu*)))
  hen: ((ant bee* cat) dog (eel fox* (- gnu hen*)))
  8 words in 4 rows, with 2 black words on every way down
  hen, the last word typed in, is found after looking at 4 words

Words taken out
  hen is red, so it just goes: ((ant bee* cat) dog (eel fox* gnu))
  ant is black, so the ways through it are now one black short, and colours change to make up for it
  ((- bee cat*) dog (eel fox* gnu))

Any key with an order
  a tree of structs, ordered by the word: elm = another tree, ivy = a climber, oak = a tree

Good days and bad days
  1,000 words that arrived in a mixed order: best 1, average 9.2, worst 12 words looked at
  1,000 words that arrived from A to Z: best 1, average 9.4, worst 17 words looked at
  a plain search tree looks at 1,000 words to find the last of those
  the price: at most two turns for each new word and three for each one taken out, each O(1)
  contains, insert and delete: O(log n) on average and at worst; best O(1), when the first word is the one sought
  call stack: 18 calls deep to look for a word beyond the last one
  it cannot overflow: a million words never make more than 39 rows
  space: O(n), two pointers and one colour for each word
  already in C: nothing in the standard library
```

[Back to the project](../README.md)

# Rope, explained

**A long text in many pieces: an edit changes a few nodes and never moves a letter.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## A word is missing in a novel

![all of it would have to move](images/a-word-is-missing-in-a-novel.svg)

*all of it would have to move*

A writer has finished a novel, and finds that a word is missing on the first page. When the text is one long row of letters, the new word pushes all letters of the novel on. That is a hundred thousand moves for one word. Can we do it without moving a single letter?

```text
in one long row of letters, a new word on the first page pushes all letters of the novel on
in a novel of 100,000 letters, that is 100,000 moves for one word
```

## A text in pieces

![three pieces and two joints](images/a-text-in-pieces.svg)

*three pieces and two joints*

Let us look at one sentence: The fox ran home at night. The fox is old, so the word old has to go in before fox. We cut the text there, and put the new word between the two pieces. The pieces hang below a small tree. Each joint of the tree knows how many letters are below it. No letter has moved.

```text
The fox ran home at night.
the fox is old, so cut the text at place 4, and put the new word between the two pieces:
The |old |fox ran home at night.
no letter has moved; a tree joins the 3 pieces, and each joint knows how many letters are below it
```

## Finding a letter

![8 letters on the left, so go to the right](images/finding-a-letter.svg)

*8 letters on the left, so go to the right*

But now the letters are spread over many pieces. What is at place eight? We begin at the top. On the left there are eight letters, that is the places zero to seven. So place eight is on the right, and there it is the first letter: an F. The search calls itself for the right side, and that call has only that side to think about.

```text
what is at place 8? below the top there are 8 letters on the left, places 0 to 7
so go to the right, and there it is the first one: f, after 1 step
and place 5 is on the left, then on the right: l, after 2 steps
```

## Deleting a word

![one piece becomes two](images/deleting-a-word.svg)

*one piece becomes two*

Now the word home shall go. It is in the middle of a piece. So this piece is cut in two, and the word is just left out. Again, nothing is moved.

```text
the word home goes, from place 16 up to 21
The |old |fox ran |at night.
its piece is cut in two, and the word is just left out
each piece is a window on a text that was typed once, and that is still there as it was:
The fox ran home at night.
```

## Pieces are windows

![home is outside of all windows](images/pieces-are-windows.svg)

*home is outside of all windows*

What has happened to the letters of the word home? They are still there. A piece is only a window on a text that was typed once. It knows where it begins, and how long it is. So a cut only changes these two numbers.

```text
the word home goes, from place 16 up to 21
The |old |fox ran |at night.
its piece is cut in two, and the word is just left out
each piece is a window on a text that was typed once, and that is still there as it was:
The fox ran home at night.
```

## Never leaning to one side

![six pieces: five steps before, three steps after](images/never-leaning-to-one-side.svg)

*six pieces: five steps before, three steps after*

The writer goes on, and puts in one word after another at the end. Then all the new pieces are on the right, and the ways get long there. So each joint looks after its two sides. When one side has more than about two thirds of the pieces, they are hung anew, in halves. No letter moves here either, only the joints.

```text
eight more words, each put in at the end
The old fox ran at night. He slept until the sun came up again.
when one side of a joint has more than about two thirds of the pieces, they are hung anew, in halves
12 pieces, and at most 6 steps to each of them
```

## What it costs

![O(log p) for p pieces](images/what-it-costs.svg)

*O(log p) for p pieces*

What does it cost? In a novel of a hundred thousand letters, a few words are put in one thousand times. After that there are about two thousand pieces, and a letter is found after eleven steps on average, and fifteen at most. So putting in and deleting are O of log P on average, for P pieces, however long the text is. When all pieces are hung anew, it is O of P, but that is rare. The best case is O of one, with a single piece. In a plain text, reading one letter is always O of one, so that is the price. The space is the letters that were typed, and two nodes for each piece. The calls are only as deep as the tree, so the call stack cannot overflow. To sum up: do not move the text, move the borders.

```text
a novel of 100,000 letters in one piece: a letter is found after 0 steps
1,000 times, a few words are put in, somewhere: now there are 111000 letters in 1996 pieces
letters all over the novel are found after: best 9, average 11.4, worst 15 steps
call stack: one call for each step and one for the piece, 16 deep at most, so it cannot overflow
letter_at: best O(1), average and worst O(log p) for p pieces, and in a plain text it is always O(1)
insert_text: O(log p) on average, however long the text is, and O(p) when all pieces are hung anew
delete_text: the same for each piece that is touched
space: O(n + p), the letters that were typed, and two nodes for each piece
already in C: nothing
```

## Everything the demo prints

```text
A word is missing in a novel
  in one long row of letters, a new word on the first page pushes all letters of the novel on
  in a novel of 100,000 letters, that is 100,000 moves for one word

A text in pieces
  The fox ran home at night.
  the fox is old, so cut the text at place 4, and put the new word between the two pieces:
  The |old |fox ran home at night.
  no letter has moved; a tree joins the 3 pieces, and each joint knows how many letters are below it

Finding a letter
  what is at place 8? below the top there are 8 letters on the left, places 0 to 7
  so go to the right, and there it is the first one: f, after 1 step
  and place 5 is on the left, then on the right: l, after 2 steps

Deleting a word
  the word home goes, from place 16 up to 21
  The |old |fox ran |at night.
  its piece is cut in two, and the word is just left out
  each piece is a window on a text that was typed once, and that is still there as it was:
  The fox ran home at night.

Never leaning to one side
  eight more words, each put in at the end
  The old fox ran at night. He slept until the sun came up again.
  when one side of a joint has more than about two thirds of the pieces, they are hung anew, in halves
  12 pieces, and at most 6 steps to each of them

Good days and bad days
  a novel of 100,000 letters in one piece: a letter is found after 0 steps
  1,000 times, a few words are put in, somewhere: now there are 111000 letters in 1996 pieces
  letters all over the novel are found after: best 9, average 11.4, worst 15 steps
  call stack: one call for each step and one for the piece, 16 deep at most, so it cannot overflow
  letter_at: best O(1), average and worst O(log p) for p pieces, and in a plain text it is always O(1)
  insert_text: O(log p) on average, however long the text is, and O(p) when all pieces are hung anew
  delete_text: the same for each piece that is touched
  space: O(n + p), the letters that were typed, and two nodes for each piece
  already in C: nothing
```

[Back to the project](../README.md)

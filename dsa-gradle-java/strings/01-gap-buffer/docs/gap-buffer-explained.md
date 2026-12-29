# Gap Buffer, explained

**A text editor keeps its free places at the cursor, so typing moves nothing.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Typing in the middle

![all later letters would have to move](images/typing-in-the-middle.svg)

*all later letters would have to move*

A text is a row of letters. When somebody types a letter in the middle, all later letters have to make room for it. In a text of ten thousand letters, that would be five thousand moves for every key that is pressed. A text editor has to do better.

```text
a text is a row of letters, and in a plain array, a new letter in the middle pushes all later ones on
in the middle of a text of 10,000 letters, that is 5,000 moves for every key that is pressed
```

## A gap at the cursor

![eight letters and four free places](images/a-gap-at-the-cursor.svg)

*eight letters and four free places*

The trick is to keep some free places, and to keep them where the cursor is. Here somebody has typed eight letters, and there are four free places right behind them. This is called the gap. The next letter just goes into it.

```text
the trick: keep the free places where the cursor is, shown as dots here
[Dear An,....]  8 letters, 4 free places
```

## The cursor moves

![one letter jumps over the gap](images/the-cursor-moves.svg)

*one letter jumps over the gap*

But an N is missing in the name Ann. So the cursor goes one place back. The gap has to be where the cursor is, so the comma jumps over the gap to the other side. That is one move.

```text
an n is missing, so the cursor goes one place back, and the comma jumps over the gap: 1 move
[Dear An....,]
the n goes into the gap: 0 moves
[Dear Ann...,]
```

## The letter goes into the gap

![no moves at all](images/the-letter-goes-into-the-gap.svg)

*no moves at all*

Now the N is typed. It goes into the first free place, and nothing else moves. The gap is one place smaller.

```text
an n is missing, so the cursor goes one place back, and the comma jumps over the gap: 1 move
[Dear An....,]
the n goes into the gap: 0 moves
[Dear Ann...,]
```

## The cursor goes further back

![four moves for four places](images/the-cursor-goes-further-back.svg)

*four moves for four places*

Then the first word shall be changed. The cursor goes behind it, and so four places back. Four letters jump over the gap, one after another.

```text
the cursor goes behind the first word: 4 moves
[Dear... Ann,]
the word is deleted, and the gap just begins earlier: 0 moves
[....... Ann,]
another word is typed
[Hello.. Ann,]
```

## Deleting makes the gap larger

![the gap begins earlier, that is all](images/deleting-makes-the-gap-larger.svg)

*the gap begins earlier, that is all*

Now the word is deleted, with four strokes of the delete key. Nothing is moved. The gap just begins four places earlier, so it is larger now.

```text
the cursor goes behind the first word: 4 moves
[Dear... Ann,]
the word is deleted, and the gap just begins earlier: 0 moves
[....... Ann,]
another word is typed
[Hello.. Ann,]
```

## Another word is typed

![five letters, no moves](images/another-word-is-typed.svg)

*five letters, no moves*

And another word is typed: Hello. Its five letters fill five free places, and two are left.

```text
the cursor goes behind the first word: 4 moves
[Dear... Ann,]
the word is deleted, and the gap just begins earlier: 0 moves
[....... Ann,]
another word is typed
[Hello.. Ann,]
```

## The gap is full

![the array is doubled, and all is copied once](images/the-gap-is-full.svg)

*the array is doubled, and all is copied once*

Five more letters are typed, but there are only two free places. When the gap is full, the array is doubled, and all letters are copied once. Since it is doubled each time, that happens very rarely. The text is now: Hello dear Ann.

```text
five more letters, but only 2 free places: the array is doubled, and 12 letters are copied once
[Hello dear......... Ann,]
the text is: Hello dear Ann,
```

## What it costs

![O(1) to type, O(n) for a far jump](images/what-it-costs.svg)

*O(1) to type, O(n) for a far jump*

What does it cost? In a text of ten thousand letters, a jump to the middle takes five thousand moves, but only once. Then one thousand letters are typed there without a single move. So typing is O of one on average, and O of n when the gap is full. Deleting is O of one. Moving the cursor is O of n for a far jump. If each letter is typed at quite another place, that is more than three thousand moves each time. But nobody writes like that. The space is O of n, the text and the gap. To sum up: keep the free places where the work is.

```text
a text of 10,000 letters: a jump to the middle takes 5,000 moves, once
1,000 letters typed there, one after another: best 0, average 0.0, worst 0 moves
```

## Everything the demo prints

```text
Typing in the middle of a text
  a text is a row of letters, and in a plain array, a new letter in the middle pushes all later ones on
  in the middle of a text of 10,000 letters, that is 5,000 moves for every key that is pressed

A gap at the cursor
  the trick: keep the free places where the cursor is, shown as dots here
  [Dear An,....]  8 letters, 4 free places

The cursor moves
  an n is missing, so the cursor goes one place back, and the comma jumps over the gap: 1 move
  [Dear An....,]
  the n goes into the gap: 0 moves
  [Dear Ann...,]

Deleting makes the gap larger
  the cursor goes behind the first word: 4 moves
  [Dear... Ann,]
  the word is deleted, and the gap just begins earlier: 0 moves
  [....... Ann,]
  another word is typed
  [Hello.. Ann,]

The gap is full
  five more letters, but only 2 free places: the array is doubled, and 12 letters are copied once
  [Hello dear......... Ann,]
  the text is: Hello dear Ann,

Good days and bad days
  a text of 10,000 letters: a jump to the middle takes 5,000 moves, once
  1,000 letters typed there, one after another: best 0, average 0.0, worst 0 moves
  1,000 letters, each typed at quite another place: best 12, average 3,608.2, worst 10,515 moves
  type: O(1) on average, O(n) when the gap is full; deleteBefore, deleteAfter and charAt: O(1)
  moveTo: best O(1), average and worst O(n), but a cursor mostly stays close to where it was
  space: O(n), the text and the gap, and never more than twice the longest text so far
  already in Java: javax.swing.text.GapContent, for the text fields of Swing
```

[Back to the project](../README.md)

# Suffix Array, explained

**Sort all endings of a text as in a dictionary, and any phrase is found by halves.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## A phrase can begin anywhere

![where does it say: ea and?](images/a-phrase-can-begin-anywhere.svg)

*where does it say: ea and?*

A reader looks for a phrase in a book. It can begin at any letter, even in the middle of a word. Without help, we have to read the whole book, and for the next phrase we have to read it all again. How can we prepare the book, so that every phrase is found quickly?

```text
a reader looks for a phrase in a book, and it can begin at any letter, also in the middle of a word
without help, the whole book has to be read, for every phrase again
```

## All endings of a text

![six letters, six endings](images/all-endings-of-a-text.svg)

*six letters, six endings*

Let us take a very short text: banana. We look at all its endings. One begins at the first letter, and that is the whole word. The next one begins at the second letter: anana. And so on, down to a single A. There are six endings, one for each letter.

```text
take the text banana; it has 6 endings, one from each letter on:
0 banana
1 anana
2 nana
3 ana
4 na
5 a
every phrase in the text is the beginning of one of them
```

## A phrase begins an ending

![nan is the beginning of nana](images/a-phrase-begins-an-ending.svg)

*nan is the beginning of nana*

Now look for the phrase N, A, N. It begins at place two, and so it is the beginning of the ending that starts there. That is always so. Every phrase in the text is the beginning of one of the endings.

```text
take the text banana; it has 6 endings, one from each letter on:
0 banana
1 anana
2 nana
3 ana
4 na
5 a
every phrase in the text is the beginning of one of them
```

## Sorted as in a dictionary

![a list of six numbers](images/sorted-as-in-a-dictionary.svg)

*a list of six numbers*

So we sort the endings, as the words in a dictionary. First comes A, then ana, anana, banana, na, and nana. We do not have to store all these letters again. The place where each ending begins is enough: five, three, one, zero, four, two. This list of numbers is the suffix array.

```text
5 a
3 ana
1 anana
0 banana
4 na
2 nana
only the numbers are stored, not the endings: 5 3 1 0 4 2
```

## Finding a phrase

![both places stand together](images/finding-a-phrase.svg)

*both places stand together*

Where is the phrase A, N? We search as in a dictionary. We open the list in the middle, see whether we are too far or not far enough, and go on in that half. All endings that begin with A, N stand together, so we find them all at once. It is at place three, and at place one.

```text
where is an? open the list in the middle, and go on in the half where it must be, as with a dictionary
all endings that begin with it stand together: it is at 3 and 1, after 6 looks
nan is there 1 time, and nab 0 times
```

## What is there twice?

![neighbours share the most letters](images/what-is-there-twice.svg)

*neighbours share the most letters*

The list can answer another question too. What is the longest phrase that is there twice? Endings that begin alike are neighbours. So we just compare each one with the next one. Ana and anana share three letters, and that is the most. So the answer is ana.

```text
endings that begin alike are neighbours, so compare each one with the next
the longest phrase that is there twice: ana
```

## What it costs

![O(m log n) for each phrase](images/what-it-costs.svg)

*O(m log n) for each phrase*

What does it cost? In a book of about five thousand letters, every phrase was found with about twenty-five looks, and at best and at worst it was nearly the same. So a search is O of m times log n, for a phrase of m letters in a text of n letters. Sorting the endings once takes O of n times log n comparisons, and they are slow when long parts of the text are alike. The space is O of n, one number for each letter. And there is a price: when the text changes, we have to sort again. To sum up: prepare the text once, and then ask as often as you like.

```text
a book with 5130 letters: treasure is at 3994, after 24 looks, and reading up to it takes 3994
1,000 other phrases of 20 letters: best 24, average 24.8, worst 26 looks
count_phrase and first_with: O(m log n), for a phrase of m letters in a text of n, at best and at worst
to sort the endings once: O(n log n) comparisons, and slow when long parts of the text are alike
space: O(n), one number for each letter of the text
the price: when the text changes, the endings have to be sorted again
already in C: nothing
```

## Everything the demo prints

```text
A phrase can begin anywhere
  a reader looks for a phrase in a book, and it can begin at any letter, also in the middle of a word
  without help, the whole book has to be read, for every phrase again

All endings of a text
  take the text banana; it has 6 endings, one from each letter on:
    0 banana
    1 anana
    2 nana
    3 ana
    4 na
    5 a
  every phrase in the text is the beginning of one of them

Sorted as in a dictionary
    5 a
    3 ana
    1 anana
    0 banana
    4 na
    2 nana
  only the numbers are stored, not the endings: 5 3 1 0 4 2

Finding a phrase
  where is an? open the list in the middle, and go on in the half where it must be, as with a dictionary
  all endings that begin with it stand together: it is at 3 and 1, after 6 looks
  nan is there 1 time, and nab 0 times

What is there twice
  endings that begin alike are neighbours, so compare each one with the next
  the longest phrase that is there twice: ana

Good days and bad days
  a book with 5130 letters: treasure is at 3994, after 24 looks, and reading up to it takes 3994
  1,000 other phrases of 20 letters: best 24, average 24.8, worst 26 looks
  count_phrase and first_with: O(m log n), for a phrase of m letters in a text of n, at best and at worst
  to sort the endings once: O(n log n) comparisons, and slow when long parts of the text are alike
  space: O(n), one number for each letter of the text
  the price: when the text changes, the endings have to be sorted again
  already in C: nothing
```

[Back to the project](../README.md)

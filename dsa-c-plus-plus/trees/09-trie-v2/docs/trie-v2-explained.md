# Trie, explained

**A phone that suggests the rest of a word: words that begin alike share the same way down a tree of letters.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## The rest of a word

![which words begin with c, a, r?](images/the-rest-of-a-word.svg)

*which words begin with c, a, r?*

You type c, a, r on your phone, and at once it offers card, care and cart. How does it find all words that begin with these letters, and again after every letter you type? Reading through the whole dictionary would be far too slow.

```text
you type c, a, r, and the phone already offers card, care and cart
it must find every word that starts with those letters, again after each letter typed
```

## One letter at a time

![the star says: a word ends here](images/one-letter-at-a-time.svg)

*the star says: a word ends here*

So the words are kept as a tree of letters. It begins with an empty node at the top. For the word car, go down three steps: c, a, r. At the r there is a star, which says: here a word ends.

```text
car is three steps down, with a star where a word ends: (c(a(r*)))
```

## Words share their beginning

![seven words in eleven nodes](images/words-share-their-beginning.svg)

*seven words in eleven nodes*

Card, care and cat begin with the same letters, so they go the same way, and only the ends are new. Then come cart, do and dog. Seven words with twenty three letters fit in eleven nodes. This is called a trie. The word comes from the middle of retrieval, which means finding something again.

```text
card, care and cat share its beginning: (c(a(r*(d* e*) t*)))
cart, do and dog: (c(a(r*(d* e* t*) t*)) d(o*(g*)))
7 words with 23 letters fit in 11 nodes, counting the empty one at the top
```

## Is it a word?

![down the letters, and look for the star](images/is-it-a-word.svg)

*down the letters, and look for the star*

Is care a word? Go down, letter by letter. At the e there is a star, so yes. And c, a? The letters are there, but there is no star, so it is only a beginning. Zebra ends at once, because nothing starts with z.

```text
contains(care) = true after 4 letters
contains(ca) = false: the letters are there, but no star
contains(zebra) = false after 1 letter: nothing starts with z
```

## What the phone suggests

![everything below this node](images/what-the-phone-suggests.svg)

*everything below this node*

Now back to the phone. You type c, a, r. That leads to one node, and every word below it is a suggestion: car, card, care and cart. They are even in alphabetical order. If the screen has room for only two, the phone stops after two.

```text
c, a, r: car, card, care, cart
d: do, dog
only the first two after c, a: car, card
the letters lead to one node, and every word below it is a suggestion, already in order
```

## Taking a word out

![do loses only its star](images/taking-a-word-out.svg)

*do loses only its star*

Without card, its letter d is no longer needed, and goes. Do is different. Its letters are still needed for dog. So only the star is taken away, and the nodes stay.

```text
without card its d goes: (c(a(r*(e* t*) t*)) d(o*(g*)))
without do only a star goes, because dog still needs the letters: (c(a(r*(e* t*) t*)) d(o(g*)))
```

## One call for each letter

![as deep as the word is long](images/one-call-for-each-letter.svg)

*as deep as the word is long*

In this project, each step down is a function that calls itself with the rest of the word. The call that meets the end of the word looks for the star. So the calls are only as many as the word has letters, and one more. That is never dangerous.

```text
call stack: one call for each letter and one for the end of the word, 7 deep here
```

## What it costs

![O(length of the word)](images/what-it-costs.svg)

*O(length of the word)*

What does it cost? A word of six letters takes six steps, whether there are one thousand words or a million. So finding, putting in and taking out are O of the length of the word. The best case is one step, when no word starts with the first letter. The price is the space. Each node has twenty six places, one for each letter of the alphabet, and nearly all of them are empty. To sum up: a trie finds words by their beginning. Phones, search boxes and dictionaries do this all day.

```text
among 1,000 words, finding one of six letters takes 6 steps, and among a million it would too
contains, insert and remove: O(length of the word); best O(1), when nothing starts with its first letter
suggestions: O(letters typed), and then the part of the trie that is shown
space: those 1,000 words need 4111 nodes of 216 bytes, and nearly all their places are empty
already in C++: nothing; std::set with lower_bound can find where the suggestions start
```

## Everything the demo prints

```text
The rest of a word
  you type c, a, r, and the phone already offers card, care and cart
  it must find every word that starts with those letters, again after each letter typed

A tree of letters
  car is three steps down, with a star where a word ends: (c(a(r*)))
  card, care and cat share its beginning: (c(a(r*(d* e*) t*)))
  cart, do and dog: (c(a(r*(d* e* t*) t*)) d(o*(g*)))
  7 words with 23 letters fit in 11 nodes, counting the empty one at the top

Is it a word?
  contains(care) = true after 4 letters
  contains(ca) = false: the letters are there, but no star
  contains(zebra) = false after 1 letter: nothing starts with z

What the phone suggests
  c, a, r: car, card, care, cart
  d: do, dog
  only the first two after c, a: car, card
  the letters lead to one node, and every word below it is a suggestion, already in order

A word taken out
  without card its d goes: (c(a(r*(e* t*) t*)) d(o*(g*)))
  without do only a star goes, because dog still needs the letters: (c(a(r*(e* t*) t*)) d(o(g*)))

Good days and bad days
  among 1,000 words, finding one of six letters takes 6 steps, and among a million it would too
  contains, insert and remove: O(length of the word); best O(1), when nothing starts with its first letter
  suggestions: O(letters typed), and then the part of the trie that is shown
  call stack: one call for each letter and one for the end of the word, 7 deep here
  space: those 1,000 words need 4111 nodes of 216 bytes, and nearly all their places are empty
  already in C++: nothing; std::set with lower_bound can find where the suggestions start
```

[Back to the project](../README.md)

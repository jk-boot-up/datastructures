# Inverted Index, explained

**For each word, the list of the pages it is on, like the index at the back of a book.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## A cookbook without an index

![where are the apples?](images/a-cookbook-without-an-index.svg)

*where are the apples?*

Here is a very small cookbook with five pages. I have some apples. What can I cook? Without help, I have to read the whole book, page by page. With five pages that is easy. With a thousand pages it is not.

```text
page 1: Apple pie with cream
page 2: Pear and apple salad
page 3: Pear pie
page 4: Cream of tomato soup
page 5: Apple soup with cream
I have apples; what can I cook? without help, I have to read the whole book
```

## The index at the back

![from the word to its pages](images/the-index-at-the-back.svg)

*from the word to its pages*

So a program goes through the book once. For each word it writes down on which pages it is. Apple is on the pages one, two and five. Soup is on four and five. You know this from the last pages of a real book. A book goes from the page to its words. This goes from the word to its pages, the other way round. That is why it is called an inverted index.

```text
so go through the book once, and write down for each word on which pages it is
and 2
apple 1, 2, 5
cream 1, 4, 5
of 4
pear 2, 3
pie 1, 3
salad 2
soup 4, 5
tomato 4
with 1, 5
a book goes from the page to its words, and this goes from the word to its pages, so it is called inverted
```

## Looking up a word

![one look, and three pages](images/looking-up-a-word.svg)

*one look, and three pages*

Now the question about the apples is easy. We look up the word apple, and there is the answer: pages one, two and five. The words are kept in a hash table, so the right one is found at once. And what about bananas? The word is not in the index, so it is nowhere in the book.

```text
apple is on the pages 1, 2, 5
banana? it is nowhere in the book
the words are in a hash table, so the right one is found at once
```

## Two words at once

![page 1 is in both lists](images/two-words-at-once.svg)

*page 1 is in both lists*

I also have cream. Which pages have both, apple and cream? We take both lists, and begin at the front of each. Page one is in both, so that is the first answer. Then we go on in both lists.

```text
apples and cream: apple 1, 2, 5 and cream 1, 4, 5
walk through both lists side by side, and always go on where the page is smaller
both words are on the pages 1, 5, found in 4 steps
pears and cream: none
```

## Go on where the page is smaller

![2 is smaller, so go on in the upper list](images/go-on-where-the-page-is-smaller.svg)

*2 is smaller, so go on in the upper list*

Now there is a two above and a four below. The lists are sorted, so the two cannot come any more in the lower list. We always go on where the page is smaller. After the two comes five, and five is more than four, so we go on below.

```text
apples and cream: apple 1, 2, 5 and cream 1, 4, 5
walk through both lists side by side, and always go on where the page is smaller
both words are on the pages 1, 5, found in 4 steps
pears and cream: none
```

## Found in four steps

![pages 1 and 5](images/found-in-four-steps.svg)

*pages 1 and 5*

And there is a five in both lists. So the pages with apple and cream are one and five, and it took four steps. Pears and cream are never together. Not yet.

```text
both words are on the pages 1, 5, found in 4 steps
```

## One more page

![6 goes to the end of each list](images/one-more-page.svg)

*6 goes to the end of each list*

A page is added to the book: pear cake with cream, cream, and more cream. It is page six, and six is larger than all pages before it. So it just goes to the end of each list, and the lists stay sorted. The word cream is there three times, but the page is written down only once.

```text
page 6 is about pear cake with cream, cream, and more cream
6 goes to the end of each list, and only once: cream 1, 4, 5, 6
pears and cream: 6
```

## What it costs

![O(1) on average to find a word](images/what-it-costs.svg)

*O(1) on average to find a word*

What does it cost? In a book with one hundred thousand words, a word is found after about two looks, and five at most. So finding a word is O of one on average. In the worst case, when all words are in the same bucket of the hash table, it is O of W, for W words. For two words we walk through both lists, so that is O of A plus B. The space is one number for each word on each page. Every search engine is built around such an index. To sum up: read everything once, and then just look it up.

```text
a book with 1,000 pages and 100,000 words, 1,000 of them different
each word looked up once: best 1, average 2.3, worst 5 looks, and reading the book takes 100,000
pages with two words: best 137, average 169.9, worst 179 steps
find: best and average O(1), worst O(w) for w words, when all are in the same bucket
pagesWithBoth: O(a + b), for words on a and on b pages; addPage: O(1) on average for each word
space: O(p), one number for each word on each page
every search engine is built around such an index
already in Java: nothing, but the library Lucene is made for it
```

## Everything the demo prints

```text
A cookbook without an index
  page 1: Apple pie with cream
  page 2: Pear and apple salad
  page 3: Pear pie
  page 4: Cream of tomato soup
  page 5: Apple soup with cream
  I have apples; what can I cook? without help, I have to read the whole book

The index at the back
  so go through the book once, and write down for each word on which pages it is
    and 2
    apple 1, 2, 5
    cream 1, 4, 5
    of 4
    pear 2, 3
    pie 1, 3
    salad 2
    soup 4, 5
    tomato 4
    with 1, 5
  a book goes from the page to its words, and this goes from the word to its pages, so it is called inverted

Looking up a word
  apple is on the pages 1, 2, 5
  banana? it is nowhere in the book
  the words are in a hash table, so the right one is found at once

Two words at once
  apples and cream: apple 1, 2, 5 and cream 1, 4, 5
  walk through both lists side by side, and always go on where the page is smaller
  both words are on the pages 1, 5, found in 4 steps
  pears and cream: none

One more page
  page 6 is about pear cake with cream, cream, and more cream
  6 goes to the end of each list, and only once: cream 1, 4, 5, 6
  pears and cream: 6

Good days and bad days
  a book with 1,000 pages and 100,000 words, 1,000 of them different
  each word looked up once: best 1, average 2.3, worst 5 looks, and reading the book takes 100,000
  pages with two words: best 137, average 169.9, worst 179 steps
  find: best and average O(1), worst O(w) for w words, when all are in the same bucket
  pagesWithBoth: O(a + b), for words on a and on b pages; addPage: O(1) on average for each word
  space: O(p), one number for each word on each page
  every search engine is built around such an index
  already in Java: nothing, but the library Lucene is made for it
```

[Back to the project](../README.md)

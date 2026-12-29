# Count-Min Sketch, explained

**A small table of counters that tells which hashtags come most often.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Which hashtags are trending?

![one post after another](images/which-hashtags-are-trending.svg)

*one post after another*

In a social network, many posts come in every second, and each has a hashtag. We want to know which tags come most often right now. We could keep one counter for each tag. But then we need the names of all tags, and most of them come only once. Is there a way with less?

```text
many posts come in every second, each with a hashtag, and we want to know which ones come most often
one counter for each tag would need the names of all tags, and most of them come only once
```

## A small table of counters

![#rain has one counter in each row](images/a-small-table-of-counters.svg)

*#rain has one counter in each row*

We take a table that never grows. Here it has three rows and eight columns. A post comes in with the tag rain. The hash of the tag picks one counter in each row: column seven, column two, and column two again. Each of the three goes up by one. The name of the tag is not stored.

```text
so take a table that never grows, here with 3 rows and 8 columns
a post with #rain: its hash picks one counter in each row, columns 7, 2 and 2, and each goes up by one
row 0:  0 0 0 0 0 0 0 1
row 1:  0 0 1 0 0 0 0 0
row 2:  0 0 1 0 0 0 0 0
```

## Tags share a counter

![5 + 4 + 3 = 12](images/tags-share-a-counter.svg)

*5 + 4 + 3 = 12*

More posts come in: five with rain, four with cats, three with cup, and two with moon. There are more tags than columns, so sometimes tags share a counter. In row one, column two, there is a twelve. Rain, cats and cup are all counted there.

```text
now there were 5 posts with #rain, 4 with #cats, 3 with #cup and 2 with #moon
row 0:  0 0 0 0 0 2 7 5
row 1:  0 0 12 0 2 0 0 0
row 2:  3 2 5 4 0 0 0 0
in row 1, column 2, there are 12: rain, cats and cup share this counter
```

## The smallest one is the best

![the smallest of 5, 12 and 5](images/the-smallest-one-is-the-best.svg)

*the smallest of 5, 12 and 5*

How often was rain there? Its three counters say five, twelve and five. Which one is right? The other tags can only make a counter larger, never smaller. So the smallest one is the closest: five. And that is right.

```text
how often was #rain there? its counters are 5, 12 and 5
the others can only make a counter larger, so take the smallest: 5
and #news? its counters are 2, 12 and 3, so the answer is 2
but it was never there! the answer can be too large, but never too small
```

## It can be too large

![2 instead of 0](images/it-can-be-too-large.svg)

*2 instead of 0*

And the tag news? Its counters say two, twelve and three. So the answer is two. But there was no post with news at all! All three counters are used by others too. So the answer can be too large. But it can never be too small.

```text
how often was #rain there? its counters are 5, 12 and 5
the others can only make a counter larger, so take the smallest: 5
and #news? its counters are 2, 12 and 3, so the answer is 2
but it was never there! the answer can be too large, but never too small
```

## Two countries

![add up the counters](images/two-countries.svg)

*add up the counters*

Another country has counted its own posts, in a table of the same size. It had two posts with rain. To get one table for both countries, we just add up the counters, one by one. Now rain has seven.

```text
another country has counted in a table of its own, 2 posts with #rain
just add up the counters, one by one, and #rain has 7
```

## What is trending now?

![a little too large, never too small](images/what-is-trending-now.svg)

*a little too large, never too small*

Now a real minute, with one hundred thousand posts and seventy-seven thousand different tags. The table has only eight thousand counters. Each post gives us the new count of its tag, and when that is one thousand, the tag goes on the list of trends. All five popular tags are found. And their counts are only a little too large.

```text
#final 8036, really 8000
```

## Any element with a hash

![it only needs a hash](images/any-element-with-a-hash.svg)

*it only needs a hash*

The table works for other things too, for example for a tag together with a country. It never looks at the element itself. It only needs its hash. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a table for tags in a country: #rain in Spain 2, in France 1
```

## What it costs

![O(d) for d rows](images/what-it-costs.svg)

*O(d) for d rows*

What does it cost? To count a tag, or to ask for one, we look at one counter in each row. So that is always O of D, for D rows, at best, on average and at worst. Here it is four. To add up two tables is O of W times D, for W columns. The space is O of W times D too, and it never grows. The price is that the answers are a bit too large, here by thirty-two on average. For a tag that came once, that is useless. For a tag with thousands, it does not matter. To sum up: if only the large numbers are interesting, a small table is enough.

```text
1,000 tags that came once, and the answer is too large by: best 21, average 32.2, worst 43
asking for 1,000 tags: best 4, average 4.0, worst 4 looks at a counter
```

## Everything the demo prints

```text
Which hashtags are trending?
  many posts come in every second, each with a hashtag, and we want to know which ones come most often
  one counter for each tag would need the names of all tags, and most of them come only once

A small table of counters
  so take a table that never grows, here with 3 rows and 8 columns
  a post with #rain: its hash picks one counter in each row, columns 7, 2 and 2, and each goes up by one
    row 0:  0 0 0 0 0 0 0 1
    row 1:  0 0 1 0 0 0 0 0
    row 2:  0 0 1 0 0 0 0 0

Tags share a counter
  now there were 5 posts with #rain, 4 with #cats, 3 with #cup and 2 with #moon
    row 0:  0 0 0 0 0 2 7 5
    row 1:  0 0 12 0 2 0 0 0
    row 2:  3 2 5 4 0 0 0 0
  in row 1, column 2, there are 12: rain, cats and cup share this counter

The smallest one is the best
  how often was #rain there? its counters are 5, 12 and 5
  the others can only make a counter larger, so take the smallest: 5
  and #news? its counters are 2, 12 and 3, so the answer is 2
  but it was never there! the answer can be too large, but never too small

Two countries
  another country has counted in a table of its own, 2 posts with #rain
  just add up the counters, one by one, and #rain has 7

What is trending now?
  100,000 posts with 77,005 different tags, and a table with 4 rows and 2,000 columns
  each post gives the new count of its tag, and with 1,000 it goes on the list of trends:
    #final 8036, really 8000
    #rain 6027, really 6000
    #cats 4035, really 4000
    #cup 3034, really 3000
    #moon 2029, really 2000

Any element with a hash
  a table for tags in a country: #rain in Spain 2, in France 1

Good days and bad days
  1,000 tags that came once, and the answer is too large by: best 21, average 32.2, worst 43 
  that does not matter for a tag with thousands, so only the large counts can be trusted
  asking for 1,000 tags: best 4, average 4.0, worst 4 looks at a counter
  add and count: always O(d) for d rows; merge: always O(w d) for w columns
  space: O(w d), 8,000 counters here, and it never grows
  already in C: nothing
```

[Back to the project](../README.md)

# Bloom Filter, explained

**A row of bits that remembers what it has seen, without storing any of it.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Been there already?

![two links lead to the same page](images/been-there-already.svg)

*two links lead to the same page*

A crawler is a program that reads one web page after another. On each page it finds links to other pages, and it goes there too. But it must not read a page twice. So for each link it asks: have I been there already? A list of a billion addresses would take fifty gigabytes. That is too much. Can it be done with less?

```text
a crawler reads a web page, finds links to others there, reads those, and so on
it must not read a page twice, so for each link it asks: have I been there already?
a list of a billion addresses with 50 letters each would take 50 gigabytes
```

## A row of bits

![24 bits, all off](images/a-row-of-bits.svg)

*24 bits, all off*

We only take a row of bits, and all of them are off. That is a zero. There are twenty-four of them here.

```text
so take only a row of bits, all of them off:  00000000 00000000 00000000
cats.org gets three places, 2, 22 and 6:  00100010 00000000 00000010
cake.org gets three places, 11, 3 and 13:  00110010 00010100 00000010
book.org gets three places, 4, 3 and 0:  10111010 00010100 00000010
the places come from the hash of the address, so they are always the same for the same address
```

## Three places for each address

![cats.org turns on three bits](images/three-places-for-each-address.svg)

*cats.org turns on three bits*

The crawler reads cats dot org. From the hash of this address come three places: two, twenty-two and six. We turn these three bits on. That is all. The address itself is not stored anywhere.

```text
so take only a row of bits, all of them off:  00000000 00000000 00000000
cats.org gets three places, 2, 22 and 6:  00100010 00000000 00000010
cake.org gets three places, 11, 3 and 13:  00110010 00010100 00000010
book.org gets three places, 4, 3 and 0:  10111010 00010100 00000010
the places come from the hash of the address, so they are always the same for the same address
```

## Two more addresses

![place 3 belongs to two addresses](images/two-more-addresses.svg)

*place 3 belongs to two addresses*

Then it reads cake dot org, and book dot org. Each one gets its own three places. Place three belongs to both, and that is fine. The bit is on already, and it stays on.

```text
so take only a row of bits, all of them off:  00000000 00000000 00000000
cats.org gets three places, 2, 22 and 6:  00100010 00000000 00000010
cake.org gets three places, 11, 3 and 13:  00110010 00010100 00000010
book.org gets three places, 4, 3 and 0:  10111010 00010100 00000010
the places come from the hash of the address, so they are always the same for the same address
```

## The answer is no

![one bit is off: certainly not](images/the-answer-is-no.svg)

*one bit is off: certainly not*

Has the crawler been at dogs dot org? Its places are one, fifteen and sixteen. We look at place one, and the bit is off. If the crawler had been there, this bit would be on. So the answer is: certainly not. One look is enough.

```text
dogs.org has the places 1, 15 and 16, and the first one is off
so the crawler has been there: certainly not
```

## The answer is yes, probably

![all three are on, but because of others](images/the-answer-is-yes-probably.svg)

*all three are on, but because of others*

And food dot org? Its places are twenty-two, six and zero, and all three are on. So the answer is: probably yes. But the crawler has never been there! Cats dot org and book dot org have turned these bits on. This answer is wrong.

```text
cake.org: all three are on, so the crawler has been there: probably
food.org has the places 22, 6 and 0, and they are on: probably
but it has never been there! cats.org and book.org have turned these bits on
so now and then a page is left out by mistake, but no page is ever read twice
```

## Which mistakes can happen?

![a no is always right](images/which-mistakes-can-happen.svg)

*a no is always right*

So a yes can be wrong, and then the crawler leaves out a page. That is a pity, but not a disaster. A no is never wrong. So no page is ever read twice. And nothing can be taken out again, because a bit may be needed by several addresses.

```text
cake.org: all three are on, so the crawler has been there: probably
food.org has the places 22, 6 and 0, and they are on: probably
but it has never been there! cats.org and book.org have turned these bits on
so now and then a page is left out by mistake, but no page is ever read twice
```

## How many bits do we need?

![more bits, fewer mistakes](images/how-many-bits-do-we-need.svg)

*more bits, fewer mistakes*

How often is the answer wrong? That depends on how many bits we take. We remember one thousand addresses, and ask for ten thousand others. With five bits for each address, about one thousand answers are wrong. With ten bits, it is only eighty, and with twenty bits it is none at all. With ten bits each, a billion addresses take little more than one gigabyte.

```text
5 bits for each address and 3 places: 1026 wrong answers
10 bits and 7 places: 80 wrong answers
```

## Any element with a hash

![it only needs a hash](images/any-element-with-a-hash.svg)

*it only needs a hash*

The filter works for other things too, for example for a page with a site and a number. It never looks at the element itself. It only needs its hash. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a filter for pages: page 1 of cats.org? probably
```

## What it costs

![O(k) for k places](images/what-it-costs.svg)

*O(k) for k places*

What does it cost? Adding an element takes K looks for K places, so that is always O of K. Here K is seven. For an address that is new, the first bit that is off ends the search. So the best case is one look, the average is two, and the worst is seven. It does not matter how many addresses there are. The space is O of M, for M bits, and nothing for the addresses themselves. To sum up: when a small mistake now and then is fine, a few bits are enough.

```text
1,000 addresses it has seen: best 7, average 7.0, worst 7 looks at a bit
1,000 new ones: best 1, average 2.0, worst 7 looks at a bit
add: always O(k) for k places; might_contain: best O(1), average and worst O(k)
it does not matter how many addresses there are, or how long the list would be
space: O(m) for m bits, and none for the elements
already in C: nothing
```

## Everything the demo prints

```text
Been there already?
  a crawler reads a web page, finds links to others there, reads those, and so on
  it must not read a page twice, so for each link it asks: have I been there already?
  a list of a billion addresses with 50 letters each would take 50 gigabytes

A row of bits
  so take only a row of bits, all of them off:  00000000 00000000 00000000
  cats.org gets three places, 2, 22 and 6:  00100010 00000000 00000010
  cake.org gets three places, 11, 3 and 13:  00110010 00010100 00000010
  book.org gets three places, 4, 3 and 0:  10111010 00010100 00000010
  the places come from the hash of the address, so they are always the same for the same address

The answer is no
  dogs.org has the places 1, 15 and 16, and the first one is off
  so the crawler has been there: certainly not

The answer is yes, probably
  cake.org: all three are on, so the crawler has been there: probably
  food.org has the places 22, 6 and 0, and they are on: probably
  but it has never been there! cats.org and book.org have turned these bits on
  so now and then a page is left out by mistake, but no page is ever read twice

Nothing can be taken out
  to forget book.org, its bits would have to go off, but cake.org needs one of them too

How many bits
  remember 1,000 addresses, and then ask for 10,000 others:
    5 bits for each address and 3 places: 1026 wrong answers
    10 bits and 7 places: 80 wrong answers
    20 bits and 14 places: 0 wrong answers
  with 10 bits each, a billion addresses take little more than one gigabyte

Any element with a hash
  a filter for pages: page 1 of cats.org? probably
  page 2 of cats.org? certainly not

Good days and bad days
  1,000 addresses it has seen: best 7, average 7.0, worst 7 looks at a bit
  1,000 new ones: best 1, average 2.0, worst 7 looks at a bit
  add: always O(k) for k places; might_contain: best O(1), average and worst O(k)
  it does not matter how many addresses there are, or how long the list would be
  space: O(m) for m bits, and none for the elements
  already in C: nothing
```

[Back to the project](../README.md)

# HyperLogLog, explained

**Counts millions of different visitors with a few small numbers, like luck with a coin.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## How many people were here?

![six visits, but four people](images/how-many-people-were-here.svg)

*six visits, but four people*

The owner of a website asks: how many different people were here today? Ann comes once, and Ben comes again and again. So it is not enough to count the visits. We could write down all names, and look whether a name is new. But with a hundred million people, that is a very long list.

```text
a website wants to know how many different people came today, and many of them come again and again
so a counter is not enough, and a list of all names would be very long
```

## Tossing a coin

![five zeros in a row are rare](images/tossing-a-coin.svg)

*five zeros in a row are rare*

Here is a surprising idea. Somebody tosses a coin, zero or one, and says: once I had five zeros in a row, before the first one came. That happens only once in thirty-two times. So you know that they have tossed the coin quite often. A long row of zeros tells us that there were many tries. And the hash of a name looks just like a row of tosses.

```text
somebody says: I have tossed a coin, and there were five zeros in a row before the first one
that happens only once in 32 times, so they have surely tossed it often
the hash of a name is like a row of tosses, and always the same one for the same name
```

## Sixteen drawers

![drawer 7, place 6](images/sixteen-drawers.svg)

*drawer 7, place 6*

But one single row could be just luck. So we take sixteen drawers, and each keeps one small number. Here is the hash of Ben. The first four bits say which drawer: number seven. In the rest we look for the first one. It is at place six. So drawer seven gets a six.

```text
one number alone could be luck, so take 16 drawers; the first four bits pick the drawer
in the other bits, find the place of the first one, and the drawer keeps the largest place:
Ann 0111 1111111010  drawer 7 has 1
Ben 0111 0000010111  drawer 7 has 6
Cat 0111 0010100100  drawer 7 has 6
Dan 0000 0100000010  drawer 0 has 2
Cat has the first one at place 3, but drawer 7 has a 6 already, so it stays
```

## Only the largest place stays

![3 is less than 6, so nothing changes](images/only-the-largest-place-stays.svg)

*3 is less than 6, so nothing changes*

Cat belongs to drawer seven too, and has the first one at place three. But there is a six in this drawer already. The drawer only keeps the largest number, so it stays. Dan goes to drawer zero, with a two.

```text
one number alone could be luck, so take 16 drawers; the first four bits pick the drawer
in the other bits, find the place of the first one, and the drawer keeps the largest place:
Ann 0111 1111111010  drawer 7 has 1
Ben 0111 0000010111  drawer 7 has 6
Cat 0111 0010100100  drawer 7 has 6
Dan 0000 0100000010  drawer 0 has 2
Cat has the first one at place 3, but drawer 7 has a 6 already, so it stays
```

## Coming again

![the same hash, so the same drawer](images/coming-again.svg)

*the same hash, so the same drawer*

Now Ben comes a hundred times more. His name has the same hash each time. So it is the same drawer, and the same place, and nothing changes. That is just what we need: we count people, not visits.

```text
Ben comes 100 times more: the same hash, the same drawer, the same place, so nothing changes
2 0 0 0 0 0 0 6 0 0 0 0 0 0 0 0
```

## How many were there?

![six empty drawers: about 15 people](images/how-many-were-there.svg)

*six empty drawers: about 15 people*

Twelve more people come. Now, how many were there? Six of the sixteen drawers are still empty. From that we can tell: it must have been about fifteen people. Really, it was sixteen. When many more people come, no drawer is empty any more. Then the numbers in the drawers tell us how many there were.

```text
6 drawers are still empty, and from that it says: about 15 people, and there were 16
```

## Monday and Tuesday

![the larger number of each pair](images/monday-and-tuesday.svg)

*the larger number of each pair*

The website counts each day on its own. Sixty thousand people come on Monday, and sixty thousand on Tuesday. But some of them came on both days, so we must not add up. We take each pair of drawers, and keep the larger number. That is exactly what the drawers would be, if we had counted both days together.

```text
now with 1,024 drawers: 60,000 people on Monday, and it says 61341
60,000 on Tuesday, and it says 56882
20,000 of them came on both days, so do not add up; take the larger number of each two drawers
both days together: 96674, and there were 100,000
```

## Any element with a hash

![two different people](images/any-element-with-a-hash.svg)

*two different people*

It works for other things too, for example for visitors with a name and a town. Ann from Rome and Ann from Oslo are two people. And Ann from Rome, coming again, is no new one. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a counter for visitors: Ann from Rome, Ann from Oslo, and Ann from Rome again: 2 people
```

## What it costs

![one kilobyte for millions of people](images/what-it-costs.svg)

*one kilobyte for millions of people*

What does it cost? To note a visitor, we open one drawer. That is O of one, always. To tell how many there were, we look into all M drawers, so that is O of M. The space is O of M too. With one thousand and twenty-four drawers, that is one kilobyte, even for a hundred million people. The price is that the number is not exact. On average it was wrong by twenty-eight of a thousand, about three per cent, and never by more than eleven per cent. With four times as many drawers, the mistakes are about half as large. To sum up: a little luck, measured in many drawers, can count millions.

```text
a million people come, and after each thousand of them, the number is wrong by so many of 1,000:
wrong by: best 0, average 28.2, worst 105 of 1,000
with four times as many drawers, the mistakes are about half as large
add: always O(1), one drawer; estimate and merge: always O(m) for m drawers
space: O(m), 1,024 bytes here, and it never grows, even with a hundred million people
already in C: nothing
```

## Everything the demo prints

```text
How many people were here?
  a website wants to know how many different people came today, and many of them come again and again
  so a counter is not enough, and a list of all names would be very long

Tossing a coin
  somebody says: I have tossed a coin, and there were five zeros in a row before the first one
  that happens only once in 32 times, so they have surely tossed it often
  the hash of a name is like a row of tosses, and always the same one for the same name

Sixteen drawers
  one number alone could be luck, so take 16 drawers; the first four bits pick the drawer
  in the other bits, find the place of the first one, and the drawer keeps the largest place:
    Ann 0111 1111111010  drawer 7 has 1
    Ben 0111 0000010111  drawer 7 has 6
    Cat 0111 0010100100  drawer 7 has 6
    Dan 0000 0100000010  drawer 0 has 2
  Cat has the first one at place 3, but drawer 7 has a 6 already, so it stays

Coming again
  Ben comes 100 times more: the same hash, the same drawer, the same place, so nothing changes
    2 0 0 0 0 0 0 6 0 0 0 0 0 0 0 0

How many were there?
  twelve more people come, Eve to Pam:
    2 5 0 2 0 3 6 6 0 0 3 1 0 0 2 2
  6 drawers are still empty, and from that it says: about 15 people, and there were 16
  with more people, no drawer is empty, and then the numbers in the drawers tell how many there were

Monday and Tuesday
  now with 1,024 drawers: 60,000 people on Monday, and it says 61341
  60,000 on Tuesday, and it says 56882
  20,000 of them came on both days, so do not add up; take the larger number of each two drawers
  both days together: 96674, and there were 100,000

Any element with a hash
  a counter for visitors: Ann from Rome, Ann from Oslo, and Ann from Rome again: 2 people

Good days and bad days
  a million people come, and after each thousand of them, the number is wrong by so many of 1,000:
    wrong by: best 0, average 28.2, worst 105 of 1,000
  with four times as many drawers, the mistakes are about half as large
  add: always O(1), one drawer; estimate and merge: always O(m) for m drawers
  space: O(m), 1,024 bytes here, and it never grows, even with a hundred million people
  already in C: nothing
```

[Back to the project](../README.md)

# Sparse Matrix, explained

**A huge table that is nearly all zeros, so only the other numbers are stored.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Who follows whom

![8 of 36 places are used](images/who-follows-whom.svg)

*8 of 36 places are used*

A social network stores who follows whom. Here is a table with a row for each user, and a column for each one they may follow. A one means following. A two means following with the bell on, so each post also comes as a message. Only eight of the thirty-six places are used. And with a million users, there would be a million times a million places. Nearly all of them would be zero.

```text
a row for each user, and a column for each one they may follow
1 is for following, and 2 for following with the bell on, so each post also comes as a message
Ann Ben Cat Dan Eve Fay
Ann  .   1   .   .   2   .
Ben  .   .   1   .   .   .
Cat  1   .   .   .   1   .
Dan  .   .   .   .   .   .
Eve  2   .   .   .   .   .
Fay  .   1   .   .   1   .
36 places, and only 8 of them are not zero
with a million users, there would be a million times a million places, and nearly all of them zero
```

## Store only what is there

![Ann follows Ben, and Eve with the bell on](images/store-only-what-is-there.svg)

*Ann follows Ben, and Eve with the bell on*

So we do not store the zeros at all. We write down only the entries, one row after another. For each entry we need its column and its number. First come the two of Ann, then the one of Ben, and so on.

```text
so write down only the entries, one row after another: Ben 1, Eve 2, Cat 1, Ann 1, Eve 1, Ann 2, Ben 1, Eve 1
and where each row begins: 0 2 3 5 5 6 8
Dan begins at 5, and the next row does too, so Dan follows nobody
```

## Where does each row begin?

![Dan&#x27;s row has no entries](images/where-does-each-row-begin.svg)

*Dan's row has no entries*

But where does a row begin? That is the second list. Ann begins at zero, Ben at two, Cat at three. Dan begins at five, and the next row begins at five too. So the row of Dan is empty, and Dan follows nobody. These two lists are the whole matrix.

```text
so write down only the entries, one row after another: Ben 1, Eve 2, Cat 1, Ann 1, Eve 1, Ann 2, Ben 1, Eve 1
and where each row begins: 0 2 3 5 5 6 8
Dan begins at 5, and the next row does too, so Dan follows nobody
```

## Whom does Fay follow?

![from 6 up to 8](images/whom-does-fay-follow.svg)

*from 6 up to 8*

Whom does Fay follow? Her row begins at six, and ends before eight. So there are two entries: Ben and Eve. And does Fay follow Cat? The columns in a row are in order, so we search by halves in this short row. There is no Cat, so the answer is no.

```text
the entries from 6 up to 8: Ben, Eve
```

## Who follows Eve?

![a column becomes a row](images/who-follows-eve.svg)

*a column becomes a row*

The other way round is harder. Who follows Eve? Her column is spread all over the list. So we change over the rows and the columns, once, for the whole matrix. In the new one, Eve has a row of her own: Ann, Cat and Fay.

```text
the entries of a column are all over the list, so change over the rows and the columns, once
then Eve has a row of her own: Ann, Cat, Fay
```

## How much is there to read?

![1 times 1, plus 2 times 2](images/how-much-is-there-to-read.svg)

*1 times 1, plus 2 times 2*

How many posts does each user get in a day? Ben writes one, and Eve writes two. Ann follows Ben, and Eve with the bell on. So Ann gets one, plus two times two, that is five. In the same way we go through all rows. A zero would add nothing, so we never miss it. That takes eight steps, one for each entry, and not thirty-six.

```text
Ann 5, Ben 4, Cat 5, Dan 0, Eve 6, Fay 3
```

## What it costs

![nothing is spent on zeros](images/what-it-costs.svg)

*nothing is spent on zeros*

What does it cost? To ask for one place, we search in one row. That is O of one at best, and O of log K on average and at worst, for K entries in the row. Here it was about four looks. In a full table it would be just one, so this is slower. But to go through everything is O of R plus E, for R rows and E entries, and a full table would need a million steps. The space is O of R plus E too, and nothing for the zeros. The price: one more entry would move all that come behind it. So the matrix is made anew from time to time. To sum up: do not store what is not there.

```text
1,000 users who follow up to 63 others: 31020 entries, and a full table would have a million places
1,000 times, does this one follow that one: best 0, average 4.2, worst 6 looks
get: best O(1), average and worst O(log k) for k entries in the row, and in a full table it is always O(1)
all entries of a row: O(k); times: always O(r + e) for r rows and e entries, not O(r c)
to make a matrix, and turned: always O(r + c + e)
space: O(r + e), and nothing for the zeros
the price: for one more entry, all behind it would have to move, so it is made anew from time to time
already in C++: nothing
```

## Everything the demo prints

```text
Who follows whom
  a row for each user, and a column for each one they may follow
  1 is for following, and 2 for following with the bell on, so each post also comes as a message
        Ann Ben Cat Dan Eve Fay
    Ann  .   1   .   .   2   .
    Ben  .   .   1   .   .   .
    Cat  1   .   .   .   1   .
    Dan  .   .   .   .   .   .
    Eve  2   .   .   .   .   .
    Fay  .   1   .   .   1   .
  36 places, and only 8 of them are not zero
  with a million users, there would be a million times a million places, and nearly all of them zero

Store only what is there
  so write down only the entries, one row after another: Ben 1, Eve 2, Cat 1, Ann 1, Eve 1, Ann 2, Ben 1, Eve 1
  and where each row begins: 0 2 3 5 5 6 8
  Dan begins at 5, and the next row does too, so Dan follows nobody

Whom does Fay follow?
  the entries from 6 up to 8: Ben, Eve
  does Fay follow Cat? search in this short row: no

Who follows Eve?
  the entries of a column are all over the list, so change over the rows and the columns, once
  then Eve has a row of her own: Ann, Cat, Fay

How much is there to read?
  posts each day: Ann 3, Ben 1, Cat 4, Dan 9, Eve 2, Fay 5
  for each user, add up the posts of all they follow, each times 1 or 2:
  Ann 5, Ben 4, Cat 5, Dan 0, Eve 6, Fay 3
  Ann: 1 from Ben, and two times 2 from Eve; that took 8 steps, one for each entry, not 36

Good days and bad days
  1,000 users who follow up to 63 others: 31020 entries, and a full table would have a million places
  1,000 times, does this one follow that one: best 0, average 4.2, worst 6 looks
  get: best O(1), average and worst O(log k) for k entries in the row, and in a full table it is always O(1)
  all entries of a row: O(k); times: always O(r + e) for r rows and e entries, not O(r c)
  to make a matrix, and turned: always O(r + c + e)
  space: O(r + e), and nothing for the zeros
  the price: for one more entry, all behind it would have to move, so it is made anew from time to time
  already in C++: nothing
```

[Back to the project](../README.md)

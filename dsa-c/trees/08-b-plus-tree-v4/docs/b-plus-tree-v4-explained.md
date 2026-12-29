# B+ Tree, explained

**A bank's payments by day: every payment lies in the lowest row, and each page leads on to the next one.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## From this day to that day

![all payments between two days](images/from-this-day-to-that-day.svg)

*all payments between two days*

A bank keeps every payment under its day of the year. People rarely ask for one payment. They ask for all payments between two days. So two things must be quick: finding the first one, and going on to the next, and the next.

```text
a bank keeps every payment under its day of the year, 1 to 365
people rarely ask for one payment; they ask for all of them between two days
so finding the first one must be quick, and so must going on to the next, and the next
```

## A page is split

![signposts above, payments below](images/a-page-is-split.svg)

*signposts above, payments below*

Payments are kept on pages, and ours have room for three. Day five, twelve and twenty fill the first page. Then day thirty three does not fit, and the page is split. A twelve is put above the two pages. But it is only a signpost: before twelve go left, from twelve on go right. The payment of day twelve itself is still below, with all the others. This is the difference to a plain B-tree.

```text
our pages are small, with room for 3 payments: [5 12 20]
day 33 does not fit, so the page is split: ([5] 12 [12 20 33])
the 12 at the top is only a signpost, before 12 to the left, from 12 on to the right
the payment of day 12 is still below, with all the others
```

## All payments in the lowest row

![each page points to the next](images/all-payments-in-the-lowest-row.svg)

*each page points to the next*

With more payments there are more pages, and more signposts above them. Every payment is in the lowest row. And each page there points to the page after it. In the picture, these are the arrows at the bottom.

```text
(([5] 12 [12]) 20 ([20] 33 [33]) 36 ([36] 41 [41] 48 [48] 54 [54 64 70]))
every payment is in the lowest row, and each page there points to the page after it
```

## One day

![three pages, one in each row](images/one-day.svg)

*three pages, one in each row*

What was paid on day forty one? Follow the signposts. From thirty six on, go right. From forty one, and before forty eight, take this page. There it is: a train ticket, after opening three pages, one in each row. Day forty two leads to the same page, but nothing is there for it.

```text
get 41: train, after opening 3 pages, one in each row
get 42: nothing
```

## Now read on

![find the first, then follow the arrows](images/now-read-on.svg)

*find the first, then follow the arrows*

And now the question for which this tree is made. All payments from day thirty to day sixty. Find the page where day thirty would be. That takes three pages. Then just read on, from page to page, along the arrows, until a day is larger than sixty. We never have to go up again.

```text
33 bread, 36 rent, 41 train, 48 lamp, 54 soap
8 pages opened: 3 on the way down, and the others by reading on to the next page
```

## A payment taken back

![a signpost may outlive its payment](images/a-payment-taken-back.svg)

*a signpost may outlive its payment*

When payments are taken back, pages with too little on them are joined with a neighbour. Look at the signpost thirty six. The payment of that day is gone, but the signpost may stay. It still points the right way, and it never said that there is a payment.

```text
without 36: (([5] 12 [12]) 20 ([20] 33 [33]) 36 ([41] 48 [48] 54 [54 64 70]))
without 41 and 48: (([5] 12 [12]) 20 ([20] 33 [33] 36 [54] 64 [64 70]))
a signpost may keep a day that is gone, because it still points the right way
from 1 to 365: 5 rent, 12 books, 20 shoes, 33 bread, 54 soap, 64 rent, 70 chair
```

## Any key, any value

![a date as the key, an amount as the value](images/any-key-any-value.svg)

*a date as the key, an amount as the value*

The key can be a real date, with a month and a day, and the value can be anything, such as the amount. How much was paid in March? That is again a question from one day to another. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
structs as keys and numbers as values: 2 payments in March, 760 in total
```

## Finding one payment

![O(log n), always](images/finding-one-payment.svg)

*O(log n), always*

What does it cost? With up to ninety nine payments on a page, any of one thousand payments is found with two pages, always. The payments are all in the lowest row, so the best, the average and the worst case are nearly the same: O of log n.

```text
1,000 payments, up to 99 on a page, finding one: best 2, average 2.0, worst 2 pages opened
get, put and delete: O(log n) in every case, since the entries are always in the lowest row
```

## Reading many in a row

![6 pages instead of 400](images/reading-many-in-a-row.svg)

*6 pages instead of 400*

The great strength is reading in order. Two hundred payments in a row need six pages. Finding each one separately would open four hundred. For a range of m payments, that is O of log n plus m. The space is O of n, and a few signposts. To sum up: signposts above, everything below, and a way from each page to the next. Most databases keep their tables like this.

```text
reading 200 in a row opens 6 pages; finding each one on its own would open 400
a range of m entries: O(log n + m)
space: O(n) for the entries, and a few signposts more
already in C: nothing; most databases use B+ trees for this question
```

## Everything the demo prints

```text
Everything from this day to that day
  a bank keeps every payment under its day of the year, 1 to 365
  people rarely ask for one payment; they ask for all of them between two days
  so finding the first one must be quick, and so must going on to the next, and the next

Pages, and signposts to pages
  our pages are small, with room for 3 payments: [5 12 20]
  day 33 does not fit, so the page is split: ([5] 12 [12 20 33])
  the 12 at the top is only a signpost, before 12 to the left, from 12 on to the right
  the payment of day 12 is still below, with all the others

More payments
  (([5] 12 [12]) 20 ([20] 33 [33]) 36 ([36] 41 [41] 48 [48] 54 [54 64 70]))
  every payment is in the lowest row, and each page there points to the page after it

One day
  get 41: train, after opening 3 pages, one in each row
  get 42: nothing

From day 30 to day 60
  33 bread, 36 rent, 41 train, 48 lamp, 54 soap
  8 pages opened: 3 on the way down, and the others by reading on to the next page

A payment taken back
  without 36: (([5] 12 [12]) 20 ([20] 33 [33]) 36 ([41] 48 [48] 54 [54 64 70]))
  without 41 and 48: (([5] 12 [12]) 20 ([20] 33 [33] 36 [54] 64 [64 70]))
  a signpost may keep a day that is gone, because it still points the right way
  from 1 to 365: 5 rent, 12 books, 20 shoes, 33 bread, 54 soap, 64 rent, 70 chair

Any key with an order, and any value
  structs as keys and numbers as values: 2 payments in March, 760 in total

Good days and bad days
  1,000 payments, up to 99 on a page, finding one: best 2, average 2.0, worst 2 pages opened
  get, put and delete: O(log n) in every case, since the entries are always in the lowest row
  reading 200 in a row opens 6 pages; finding each one on its own would open 400
  a range of m entries: O(log n + m)
  call stack: one call for each row, 2 deep here, so it cannot overflow
  space: O(n) for the entries, and a few signposts more
  already in C: nothing; most databases use B+ trees for this question
```

[Back to the project](../README.md)

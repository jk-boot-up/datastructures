# Bit Set, explained

**One bit for each seat in a cinema, and 64 seats in a single step.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## A row in a cinema

![16 seats, 16 bits, one number](images/a-row-in-a-cinema.svg)

*16 seats, 16 bits, one number*

A row in a cinema has sixteen seats, from zero to fifteen. Each seat is booked, or it is free. That is a yes or a no, so one bit is enough for it. The whole row is just one number in the computer, with one bit for each seat. All of them are zero, so nobody has booked yet.

```text
a row has 16 seats, from 0 to 15, and each is booked or free: that is one bit for each seat
0000000000000000  nobody has booked yet, and all 16 seats are in one number
```

## Booking a seat

![a one is a booked seat](images/booking-a-seat.svg)

*a one is a booked seat*

Somebody books seat three. We turn bit three on, and that is all. Some more people come, and take the seats zero, two, four, five and eight. Is seat four taken? We look at bit four, and it is on. So yes. Seat seven is off, so it is free.

```text
0001000000000000  seat 3 is booked: turn bit 3 on
1011110010000000  and then the seats 0, 2, 4, 5 and 8
is seat 4 taken? yes; and seat 7? no
```

## Two seats side by side

![all bits turned around](images/two-seats-side-by-side.svg)

*all bits turned around*

Ann and Ben want to sit together. Seat one is free, but its neighbours are not. Do we have to look at each seat? There is a nice trick. First we turn all bits around, so that a one is a free seat.

```text
the first free seat is 1, but Ann and Ben want to sit together
0100001101111111  turn all bits around: 1 is free now
1000011011111110  and move them one place to the left, so that each seat sees its neighbour
where both have a 1, two seats are free: the first ones are 6 and 7
```

## Everybody looks at the neighbour

![seats 6 and 7](images/everybody-looks-at-the-neighbour.svg)

*seats 6 and 7*

Then we move a copy of all bits one place to the left. Now each seat sees its neighbour right below it. Where both have a one, two seats side by side are free. The first such place is six. So Ann and Ben get the seats six and seven. And all sixteen seats were done in the same few steps.

```text
the first free seat is 1, but Ann and Ben want to sit together
0100001101111111  turn all bits around: 1 is free now
1000011011111110  and move them one place to the left, so that each seat sees its neighbour
where both have a 1, two seats are free: the first ones are 6 and 7
```

## The same seat twice

![seat 9 is free both times](images/the-same-seat-twice.svg)

*seat 9 is free both times*

Cat comes twice, in the afternoon and in the evening, and wants the same seat both times. We put both rows together: a seat is on, when it is booked in the afternoon, or in the evening, or in both. The computer does this for all seats in one single step. The first seat that is still off is number nine.

```text
Cat comes in the afternoon and in the evening, and wants the same seat
1011110010000000  the afternoon
0100001100000000  the evening
1111111110000000  booked in one of them, or in both; that is one single step for all seats
the first seat that is free both times is 9
```

## How many are booked?

![six bits are on](images/booking-a-seat.svg)

*six bits are on*

How many seats are booked? We turn off the last bit that is on, again and again, until none is left. That takes six times, so six seats are booked. The seats that are free cost us nothing.

```text
turn off the last bit that is on, again and again, until none is left: 6 times, so 6 seats
```

## What it costs

![64 seats in one step](images/what-it-costs.svg)

*64 seats in one step*

What does it cost? To book a seat, or to ask for one, is always O of one. The bits are packed into numbers of sixty-four bits. So a million seats take only fifteen thousand six hundred and twenty-five of them, and two such halls are put together in that many steps. To find the next free seat is O of one at best, when it is near. At worst, it is O of N, but divided by sixty-four, because a full number is skipped at once. In our hall, only each ten thousandth seat is free, and that took eighty-seven looks on average. The space is one bit for each number that could be in the set, even when it is not. So for a few very large numbers it is a bad choice. To sum up: when the answer is only yes or no, pack the bits.

```text
to put two such sets together takes 15625 steps, for each does 64 seats at once
```

## Everything the demo prints

```text
A row in a cinema
  a row has 16 seats, from 0 to 15, and each is booked or free: that is one bit for each seat
  0000000000000000  nobody has booked yet, and all 16 seats are in one number

Booking a seat
  0001000000000000  seat 3 is booked: turn bit 3 on
  1011110010000000  and then the seats 0, 2, 4, 5 and 8
  is seat 4 taken? yes; and seat 7? no

Two seats side by side
  the first free seat is 1, but Ann and Ben want to sit together
  0100001101111111  turn all bits around: 1 is free now
  1000011011111110  and move them one place to the left, so that each seat sees its neighbour
  where both have a 1, two seats are free: the first ones are 6 and 7

The same seat twice
  Cat comes in the afternoon and in the evening, and wants the same seat
  1011110010000000  the afternoon
  0100001100000000  the evening
  1111111110000000  booked in one of them, or in both; that is one single step for all seats
  the first seat that is free both times is 9

How many are booked?
  turn off the last bit that is on, again and again, until none is left: 6 times, so 6 seats

Good days and bad days
  a million seats take 125,000 bytes, and with one byte for each it would be a million
  to put two such sets together takes 15625 steps, for each does 64 seats at once
  only each 10,000th seat is free; the next free one is found after: best 16, average 86.8, worst 157 looks
  contains, add and take_out: always O(1)
  next_free: best O(1), worst O(n / 64); add_all and keep_common: always O(n / 64)
  space: O(n), one bit for each number that could be in the set, whether it is or not
  so it is a bad choice for a few very large numbers
  already in C: nothing for a set, but the operators for bits: and, or, not, and moving to the left and right
```

[Back to the project](../README.md)

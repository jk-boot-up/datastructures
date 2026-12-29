# Skip List, explained

**A railway line with express trains above it: ride the fastest one as far as you can, then change to a slower one.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## A train that stops everywhere

![thirteen steps to Marden](images/a-train-that-stops-everywhere.svg)

*thirteen steps to Marden*

Here is a railway line with sixteen stations, in the order of their kilometres. The picture shows only the first letter of each name, from A for Ashford to P for Pinner. They are kept in a sorted linked list. To find the station at kilometre fifty seven, the train starts at the beginning and stops everywhere. It takes thirteen steps to reach Marden. A sorted array could be searched by halves, but a list has no middle to jump to.

```text
16 stations in order of kilometre, in one sorted linked list
find Marden, km 57: Marden after 13 steps, one station at a time
binary search cannot help: a linked list has no middle to jump to
```

## Express lines above it

![each level skips about half of the one below](images/express-lines-above-it.svg)

*each level skips about half of the one below*

So we build express lines above it. The slow line, level one, stops everywhere. On level two, a train stops at about half of the stations. On level three at about a quarter, and on level four at even fewer. This is a skip list. Each station has one pointer for each level that it stands on.

```text
level 4: Hailey Pinner
level 3: Denby Hailey Lydd Pinner
level 2: Bexley Denby Farley Hailey Jarrow Lydd Norley Pinner
```

## A coin decides

![about two pointers for each station](images/a-coin-decides.svg)

*about two pointers for each station*

Who decides which stations get an express? A coin. Each new station is on the lowest line. Then a coin is tossed: heads, and it is on the next line as well; tails, and it is not. No planning is needed. With many stations, chance makes each level about half as long as the one below. Sixteen stations need only thirty pointers.

```text
30 forward pointers for 16 stations, instead of 16
```

## Ride the express, then change

![Hailey, Lydd, Marden: three steps](images/ride-the-express-then-change.svg)

*Hailey, Lydd, Marden: three steps*

Now we look for kilometre fifty seven again. Take the top line, and ride as long as the next stop is not too far. Hailey is fine, but Pinner is past it. So change to the line below, and ride to Lydd. Go down again, and the next stop is Marden. Three steps instead of thirteen.

```text
find km 57: Marden after 3 steps, 6 calls deep: each call is one move, forward or down
```

## A station that is not there

![Norley is too far, so there is none](images/a-station-that-is-not-there.svg)

*Norley is too far, so there is none*

And kilometre sixty? The way is the same, and it goes on from Marden to the next stop. That is Norley, at kilometre sixty two, which is already too far. On the lowest line nothing lies in between, so there is no such station. Four steps are enough to be sure.

```text
find km 60: not found after 4 steps, because Norley at km 62 is already too far
```

## A station opens

![two pointers set, and nothing moves](images/a-station-opens.svg)

*two pointers set, and nothing moves*

A new station opens at kilometre fifty. On the way to its place, we remember where we changed lines. The coin puts Quarry on the lowest line only, so two pointers are set. No other station moves, and no other station changes its lines.

```text
insert Quarry at km 50: the coin puts it on 1 level, 2 pointers set
nothing is shifted, and no other station changes its levels
```

## A station closes

![one pointer on each of its four lines](images/a-station-closes.svg)

*one pointer on each of its four lines*

Hailey is closed, although it stands on all four lines. On each line, the station before it now points past it. That is four pointers. A tree would have to be put back in balance now, but a skip list leaves everything to chance, and needs no repair.

```text
delete Hailey, which was on 4 levels: 4 pointers changed, one on each, and the node is freed
```

## An unlucky coin

![one line, and no express](images/a-train-that-stops-everywhere.svg)

*one line, and no express*

What if the coin always shows tails? Then there is only the slow line, and it takes thirteen steps to Marden again. This can happen, but with many stations it hardly ever does. And it depends only on the coin. No unlucky order of the stations can cause it.

```text
every toss is tails, so there is 1 level and no express: 13 steps to Marden again
the shape depends on the coin and never on the order the stations are added
```

## Each move is a call

![six moves, six calls](images/each-move-is-a-call.svg)

*six moves, six calls*

Here the ride is written with a function that calls itself. Each move is one call: either one station further, or one line down. To Marden, that is six calls. With normal luck, the calls stay few. Only with the unlucky coin, and a million stations, there would be one call for each station, and the memory for waiting calls would run out.

```text
find km 57: Marden after 3 steps, 6 calls deep: each call is one move, forward or down
```

## Any key that has an order

![now sorted by name](images/any-key-that-has-an-order.svg)

*now sorted by name*

The stations are found by their kilometre, but any key will do that can be put in order. Here is the same structure from the name of a station to its kilometre. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
from a name to its kilometre, with a comparison that calls strcmp: Marden is at 57
void * is never checked, so the keys and the comparison have to agree on the type
```

## What a search costs

![O(log n) on average](images/what-a-search-costs.svg)

*O(log n) on average*

The demo looks for each of one thousand stations. It takes one step at best, about ten on average, and twenty four at worst. The plain list needs five hundred on average. So finding, adding and taking out are O of log n on average. The worst case is O of n, when the coin always shows tails.

```text
find among 1,000: best 1, average 9.7, worst 24 steps
one sorted linked list: best 1, average 500.5, worst 1000 steps
find, insert and delete: O(log n) on average, O(n) if every toss is tails, which hardly ever happens
```

## The memory it needs

![about two pointers for each station](images/the-memory-it-needs.svg)

*about two pointers for each station*

And the memory? One thousand stations have about two thousand pointers, two for each: O of n. The recursive search also keeps one waiting call for each move, thirty four at most here. To sum up: a skip list is a sorted linked list with express lines, and a coin decides who gets one. It is as fast as a balanced tree, and much easier to write.

```text
space: 2031 forward pointers for 1,000 stations, about 2 each: O(n)
already in C: nothing; the standard library has no sorted structure that grows
```

## Everything the demo prints

```text
A train that stops everywhere
  16 stations in order of kilometre, in one sorted linked list
  find Marden, km 57: Marden after 13 steps, one station at a time
  binary search cannot help: a linked list has no middle to jump to

Express lines above it
  level 4: Hailey Pinner
  level 3: Denby Hailey Lydd Pinner
  level 2: Bexley Denby Farley Hailey Jarrow Lydd Norley Pinner
  level 1: Ashford Bexley Carlton Denby Elstow Farley Garston Hailey Ickford Jarrow Kelby Lydd Marden Norley Oakley Pinner
  30 forward pointers for 16 stations, instead of 16

Ride the express, then change
  find km 57: Marden after 3 steps, 6 calls deep: each call is one move, forward or down
  find km 60: not found after 4 steps, because Norley at km 62 is already too far

A station opens, and one closes
  insert Quarry at km 50: the coin puts it on 1 level, 2 pointers set
  delete Hailey, which was on 4 levels: 4 pointers changed, one on each, and the node is freed
  nothing is shifted, and no other station changes its levels
  insert at km 50 again: duplicate, refused

Any key that has an order
  from a name to its kilometre, with a comparison that calls strcmp: Marden is at 57
  void * is never checked, so the keys and the comparison have to agree on the type

An unlucky coin
  every toss is tails, so there is 1 level and no express: 13 steps to Marden again
  the shape depends on the coin and never on the order the stations are added
  the recursive search of 1,000,000 stations with that coin: the call stack overflowed and the operating system stopped the process

Good days and bad days
  find among 1,000: best 1, average 9.7, worst 24 steps
  one sorted linked list: best 1, average 500.5, worst 1000 steps
  find, insert and delete: O(log n) on average, O(n) if every toss is tails, which hardly ever happens
  call stack: at most 34 calls deep, one for each move; the loop needs O(1)
  space: 2031 forward pointers for 1,000 stations, about 2 each: O(n)
  already in C: nothing; the standard library has no sorted structure that grows
```

[Back to the project](../README.md)

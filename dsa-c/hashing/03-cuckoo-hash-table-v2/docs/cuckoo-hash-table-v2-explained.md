# Cuckoo Hash Table, explained

**A cloakroom where each coat can only be in one of two lockers, so two looks always settle it.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## A promise

![never more than two looks](images/a-promise.svg)

*never more than two looks*

An ordinary hash table is quick on most days. But unlucky keys pile up, and then one search may walk past all of them. This cloakroom makes a promise. Each coat is in one of two lockers. If it is in neither, it is not here. So two looks always settle it, even on the worst day.

```text
in an ordinary hash table, unlucky keys pile up, and one search may walk past them all
this cloakroom promises more: any coat is in one of two lockers, so two looks always settle it
```

## Two lockers for every guest

![one possible locker in each row](images/two-lockers-for-every-guest.svg)

*one possible locker in each row*

There are two rows of lockers, A and B. The name of the guest is turned into two numbers, one for each row. Ann may use locker one in row A, or locker two in row B. Cat may use locker six in row A, or two in row B. Both lockers in row A are free, so the coats go in there.

```text
Ann has locker A1 or B2
Cat has locker A6 or B2
both row A lockers are free, so the coats go in:
row A: - Ann - - - - Cat -
row B: - - - - - - - -
```

## Pushed out

![Ann&#x27;s coat moves to its other locker](images/pushed-out.svg)

*Ann's coat moves to its other locker*

Dan may use locker one in row A, but Ann's coat is in it. Dan's coat goes in anyway, and Ann's is pushed out. It has a second locker, two in row B, and moves there. The cuckoo does the same: it lays its egg in another bird's nest, and the other egg is pushed out. That is where the name comes from.

```text
Dan has locker A1 or B0
Dan's coat takes A1, and Ann's moves to its other locker: 1 move
```

## One pushes the next

![three moves, and all coats hang](images/one-pushes-the-next.svg)

*three moves, and all coats hang*

Then Leo comes, and locker six is taken by Cat. Leo's coat goes in. Cat's coat moves to row B and pushes out Ann's. Ann's goes back to row A and pushes out Dan's. And Dan's finds a free locker in row B. Three moves, and everybody is in one of their own two lockers again.

```text
Leo has locker A6 or B2
Leo's takes A6, Cat's moves to B2, Ann's back to A1, and Dan's to B0: 3 moves
```

## Two looks

![two looks, and never more](images/two-looks.svg)

*two looks, and never more*

Now somebody asks for Dan's coat. Look in locker one of row A. It is not there. Look in locker zero of row B, and there it is. All the pushing happens when a coat comes in. When it is collected, it is always quick.

```text
get Dan: grey coat, from locker A1, then B0: 2 looks, and never more
```

## Round and round

![Ida, Leo and Cat want the same two](images/round-and-round.svg)

*Ida, Leo and Cat want the same two*

Ida may use six in row A, or two in row B. But so may Leo and Cat. Three coats, and only two lockers: they would push each other round for ever. So after a number of moves the cloakroom gives up, and doubles its rows. With more lockers the three get different ones. Only if three names had exactly the same hash, no size would help, and the third is refused.

```text
Ida has locker A6 or B2
so have Leo and Cat: the three would push each other round for ever
after 32 moves the cloakroom gives up and doubles its rows, and then once more, to 32 lockers:
but no number of lockers can part three names with one hash: the third is refused
```

## Any key with a hash

![one hash gives two lockers](images/any-key-with-a-hash.svg)

*one hash gives two lockers*

The key can also be the number on a ticket. Both lockers are worked out from one hash, so a new kind of key needs nothing extra. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
whole numbers as keys, by ticket number: 107 hangs on the right wall
both slots are worked out from the one hash function, so a key type needs nothing extra
```

## Finding a coat

![O(1), even at worst](images/finding-a-coat.svg)

*O(1), even at worst*

How fast is it? Finding a coat takes one look at best, one point three on average, and two at worst. That is O of one, even in the worst case, and this is the promise that other hash tables cannot make. Taking a coat away is just as quick.

```text
get among 1,000: best 1, average 1.3, worst 2 looks
get and delete: O(1) even in the worst case; put: O(1) on average, O(n) at worst
```

## Hanging one up

![O(1) on average, and half the lockers empty](images/hanging-one-up.svg)

*O(1) on average, and half the lockers empty*

Hanging up a new coat is less than two moves on average. But when the rows have to grow, all coats are placed again, which is O of n. And there is a price in space. More than half of the lockers must stay empty, or the pushing never ends. To sum up: a cuckoo hash table works harder when something is put in, so that finding it is always quick.

```text
put, 1,000 times: best 0, average 1.7, worst 33 moves before it fits or the rows grow
get and delete: O(1) even in the worst case; put: O(1) on average, O(n) at worst
space: O(n), with 4096 lockers for 1,000 coats: more than half must stay empty, or the moves never end
already in C: nothing
```

## Everything the demo prints

```text
A quick table with slow days
  in an ordinary hash table, unlucky keys pile up, and one search may walk past them all
  this cloakroom promises more: any coat is in one of two lockers, so two looks always settle it

Two lockers for every guest
  Ann has locker A1 or B2
  Cat has locker A6 or B2
  both row A lockers are free, so the coats go in:
    row A: - Ann - - - - Cat -
    row B: - - - - - - - -

Pushed out, like an egg from a nest
  Dan has locker A1 or B0
  Dan's coat takes A1, and Ann's moves to its other locker: 1 move
    row A: - Dan - - - - Cat -
    row B: - - Ann - - - - -
  Leo has locker A6 or B2
  Leo's takes A6, Cat's moves to B2, Ann's back to A1, and Dan's to B0: 3 moves
    row A: - Ann - - - - Leo -
    row B: Dan - Cat - - - - -
  get Dan: grey coat, from locker A1, then B0: 2 looks, and never more

Three coats, two lockers
  Ida has locker A6 or B2
  so have Leo and Cat: the three would push each other round for ever
  after 32 moves the cloakroom gives up and doubles its rows, and then once more, to 32 lockers:
    row A: - Ann - - - - Ida - - - - - - - - - - Dan - - - - Leo - - - - - - - - -
    row B: - - - - - - - - - - Cat - - - - - - - - - - - - - - - - - - - - -
  with more lockers the three have different ones, and 5 coats hang safely
  delete Cat, and get Cat: not found
  but no number of lockers can part three names with one hash: the third is refused

Any key with a hash
  whole numbers as keys, by ticket number: 107 hangs on the right wall
  both slots are worked out from the one hash function, so a key type needs nothing extra

Good days and bad days
  get among 1,000: best 1, average 1.3, worst 2 looks
  put, 1,000 times: best 0, average 1.7, worst 33 moves before it fits or the rows grow
  get and delete: O(1) even in the worst case; put: O(1) on average, O(n) at worst
  space: O(n), with 4096 lockers for 1,000 coats: more than half must stay empty, or the moves never end
  already in C: nothing
```

[Back to the project](../README.md)

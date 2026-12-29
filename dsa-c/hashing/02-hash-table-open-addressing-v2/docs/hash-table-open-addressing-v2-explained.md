# Hash Table with Open Addressing, explained

**A car park where the number plate names the bay, and a car whose bay is taken drives on to the next free one.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Where did I park?

![the plate names the bay](images/where-did-i-park.svg)

*the plate names the bay*

In a big car park, cars are left anywhere. To find one, you walk past half of the bays on average. Here it is done in another way. The plate decides the bay. A sum is made from its letters and digits, which is called the hash, it is divided by the number of bays, and the remainder is the bay.

```text
with cars left anywhere, finding one means walking past half of them on average
here the plate decides the bay: its hash, divided by the number of bays, and the remainder
```

## The bay is taken

![taken? then the next one along](images/the-bay-is-taken.svg)

*taken? then the next one along*

The first two cars find their bays free. Then comes one whose bay is number three, but another car is standing there. It simply drives on, and takes the next free bay, number four. The next car belongs in bay four, which is now taken as well, and so it parks in bay five. This is called open addressing, or probing.

```text
KAB7 belongs in bay 3, which is free
FOX1 belongs in bay 2, which is free
RED4 belongs in bay 3, which is taken: it parks in bay 4
SUN8 belongs in bay 4, which is taken: it parks in bay 5
```

## Finding a car

![an empty bay ends the search](images/finding-a-car.svg)

*an empty bay ends the search*

To find a car, do the same. Go to its bay, and walk on until you see it. Here the last car is found at the second bay. And if you come to an empty bay, you can stop. The car is not here, because it would not have driven past an empty bay.

```text
SUN8 belongs in bay 4, which is taken: it parks in bay 5
bays: 0=- 1=- 2=FOX1 3=KAB7 4=RED4 5=SUN8 6=- 7=-
get SUN8: Dan, after 2 bays looked at, from bay 4 onwards
get ZIP3: not found, after 5 bays looked at, because a car would not have driven past an empty one
```

## A gap would mislead us

![a left bay is marked, not empty](images/a-gap-would-mislead-us.svg)

*a left bay is marked, not empty*

Now the car in bay four drives off. If the bay just looked empty, a search for the car in bay five would begin at bay four, see nothing, and stop. The car would be there, and never be found. So the bay gets a mark, which says: somebody left, walk on. A new car may park there.

```text
RED4 drives off from bay 4, where the search for SUN8 begins
if bay 4 looked empty, that search would stop there and never reach SUN8 in bay 5
so the bay is marked as left, and searches walk on past it
bays: 0=- 1=- 2=FOX1 3=KAB7 4=(left) 5=SUN8 6=- 7=-
get SUN8: Dan
OWL0 belongs in bay 4, which is free
bays: 0=- 1=- 2=FOX1 3=KAB7 4=OWL0 5=SUN8 6=- 7=-
```

## Getting full

![16 bays, and everyone parks again](images/getting-full.svg)

*16 bays, and everyone parks again*

The fuller the car park, the longer the walk. So it never gets quite full. When three quarters of the bays would be taken, it is made twice as large, with sixteen bays. All cars are parked again, by the new sum, and the marks are gone.

```text
with 6 of 8 bays taken, the free ones are hard to find
one more car, and there are 16 bays: 6 cars are parked again, and no markers are left
bays: 0=- 1=- 2=FOX1 3=RED4 4=- 5=- 6=- 7=- 8=- 9=- 10=- 11=KAB7 12=OWL0 13=SUN8 14=OWL2 15=OWL3
```

## Any key with a hash

![from a permit to a car](images/any-key-with-a-hash.svg)

*from a permit to a car*

The key can be something else than a plate. Here it is a parking permit, with a street and a house number. A new kind of key needs a hash, and a way to compare two of them, and equal keys must have equal hashes. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a struct with a street and a number as the key: the car for Mill Lane 14 is FOX1
the table is given a hash function and a comparison, and both use the street and the number
```

## How full is it?

![the fuller, the slower](images/how-full-is-it.svg)

*the fuller, the slower*

How fast is it? When half of the bays are taken, finding a car takes one point four looks on average. When three quarters are taken, it is two point four. Looking for a car that is not there takes longer, seven on average. Taken bays grow into rows, and each new car makes a row longer. That is why it stops at three quarters.

```text
1,000 cars in 2,048 bays, finding one: best 1, average 1.4, worst 14 bays looked at
1,536 cars in 2,048 bays, finding one: best 1, average 2.4, worst 33 bays looked at
1,536 cars, looking for one that is not there: best 1, average 7.3, worst 59 bays looked at
cars grow into rows, and every car in a row slows the next: that is why it stops at 3 in 4
```

## Unlucky plates

![O(1) on average, O(n) at worst](images/unlucky-plates.svg)

*O(1) on average, O(n) at worst*

Plates that look alike get neighbouring bays, and make long rows, even when half of the car park is empty. And if all plates had the same hash, every search would walk along all of them: O of n. On average, getting, putting and taking away are O of one. The space is O of n. There are no pointers and no chains, only arrays, which a computer reads very quickly. To sum up: work out the place, and if it is taken, walk on.

```text
1,000 plates that look alike, car 0 to car 999: best 1, average 9.8, worst 181 bays looked at
their hashes are neighbours, so they make long rows even when half the bays are free
1,024 plates chosen to have one hash: best 1, average 512.5, worst 1024 bays looked at
get, put and delete: O(1) on average, O(n) at worst
space: O(n), all of it in one array, with no pointer for each entry
already in C: nothing in the standard library; POSIX has a fixed-size one, hsearch
```

## Everything the demo prints

```text
Where did I park?
  with cars left anywhere, finding one means walking past half of them on average
  here the plate decides the bay: its hash, divided by the number of bays, and the remainder

The next bay along
  KAB7 belongs in bay 3, which is free
  FOX1 belongs in bay 2, which is free
  RED4 belongs in bay 3, which is taken: it parks in bay 4
  SUN8 belongs in bay 4, which is taken: it parks in bay 5
  bays: 0=- 1=- 2=FOX1 3=KAB7 4=RED4 5=SUN8 6=- 7=-
  get SUN8: Dan, after 2 bays looked at, from bay 4 onwards
  get ZIP3: not found, after 5 bays looked at, because a car would not have driven past an empty one

A car leaves
  RED4 drives off from bay 4, where the search for SUN8 begins
  if bay 4 looked empty, that search would stop there and never reach SUN8 in bay 5
  so the bay is marked as left, and searches walk on past it
  bays: 0=- 1=- 2=FOX1 3=KAB7 4=(left) 5=SUN8 6=- 7=-
  get SUN8: Dan
  OWL0 belongs in bay 4, which is free
  bays: 0=- 1=- 2=FOX1 3=KAB7 4=OWL0 5=SUN8 6=- 7=-

Getting full
  with 6 of 8 bays taken, the free ones are hard to find
  one more car, and there are 16 bays: 6 cars are parked again, and no markers are left
  bays: 0=- 1=- 2=FOX1 3=RED4 4=- 5=- 6=- 7=- 8=- 9=- 10=- 11=KAB7 12=OWL0 13=SUN8 14=OWL2 15=OWL3

Any key with a hash
  a struct with a street and a number as the key: the car for Mill Lane 14 is FOX1
  the table is given a hash function and a comparison, and both use the street and the number

Good days and bad days
  1,000 cars in 2,048 bays, finding one: best 1, average 1.4, worst 14 bays looked at
  1,536 cars in 2,048 bays, finding one: best 1, average 2.4, worst 33 bays looked at
  1,536 cars, looking for one that is not there: best 1, average 7.3, worst 59 bays looked at
  cars grow into rows, and every car in a row slows the next: that is why it stops at 3 in 4
  1,000 plates that look alike, car 0 to car 999: best 1, average 9.8, worst 181 bays looked at
  their hashes are neighbours, so they make long rows even when half the bays are free
  1,024 plates chosen to have one hash: best 1, average 512.5, worst 1024 bays looked at
  get, put and delete: O(1) on average, O(n) at worst
  space: O(n), all of it in one array, with no pointer for each entry
  already in C: nothing in the standard library; POSIX has a fixed-size one, hsearch
```

[Back to the project](../README.md)

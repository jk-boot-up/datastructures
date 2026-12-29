# Hash Set, explained

**A guest list that answers one question at once, is this name in, and never holds a name twice.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## A queue at the door

![one name after another](images/a-queue-at-the-door.svg)

*one name after another*

There is a party with one thousand guests, and somebody stands at the door with a list on paper. For each guest, the list is read from the top, five hundred names on average. For someone who is not invited, all one thousand are read. Outside, the queue is getting longer.

```text
1,000 names on paper, and each guest waits while the list is read: 500.5 names on average
someone who is not invited waits longest, for all 1,000
```

## The name leads to its place

![in, or not in](images/the-name-leads-to-its-place.svg)

*in, or not in*

A set does this better. The letters of a name are turned into a number, the hash, and the number leads to a small box. Only that box is looked into. Cat is found with one comparison. Zoe leads to an empty box, so the answer is no, without a single comparison. A set keeps no order, and no second piece of information. It only knows what is in it.

```text
the family's list: {Dan, Ann, Ben, Cat}
the order comes from the hashes, not from who was written down first
contains(Cat) = true: 1 comparison
contains(Zoe) = false: 0 comparisons
```

## Never in twice

![each name at most once](images/never-in-twice.svg)

*each name at most once*

Ann is added again, but Ann is in already, and the set stays as it is. It tells us so, which is useful: adding is also a question. Eve is new, and goes in. Dan is taken out. A second try to take Dan out finds nothing.

```text
add(Ann) = false, because Ann is in already, and there are still 4 names
add(Eve) = true, and now there are 5
remove(Dan) = true, and remove(Dan) again = false
```

## Everybody on either list

![the union: nobody is invited twice](images/everybody-on-either-list.svg)

*the union: nobody is invited twice*

Now there are two lists, the family's and the friends'. Whom do we invite? Everybody on either list, but nobody twice, although Eve and Cat are on both. This is called the union. Put the first list in a new set, then the second, and the set leaves out the doubles by itself.

```text
family: {Ann, Ben, Eve, Cat}
friends: {Eve, Gus, Fay, Cat}
union, for the invitations: {Ann, Ben, Eve, Gus, Fay, Cat}, with nobody invited twice
```

## On both lists

![the intersection: Eve and Cat](images/on-both-lists.svg)

*the intersection: Eve and Cat*

And who is on both lists? Go through one list, and ask the other set about each name. This is called the intersection. Here it is Eve and Cat. Each question is quick, so the whole answer is quick too.

```text
intersection, on both lists: {Eve, Cat}
```

## Two guests called Ann

![a name and a street together](images/two-guests-called-ann.svg)

*a name and a street together*

There are two guests called Ann, from different streets. So a guest is now a name and a street together, and the set takes both. The hash and the comparison must use the same parts, or a guest would be in the set and not be found. In Java, the type is written in angle brackets, and the compiler refuses to put anything else in.

```text
GenericRecursiveChainedHashSet<Guest> holds 2 guests called Ann, from different streets
contains(Ann from Mill Lane) = true, though it is asked with a new Guest object
with a class that has no equals and hashCode of its own, that answer would be false
```

## What it costs

![O(1) on average, O(n) at worst](images/what-it-costs.svg)

*O(1) on average, O(n) at worst*

What does it cost? Among one thousand guests, about one comparison, whether the name is in or not. That is O of one on average. At worst, all names have the same hash and stand in one long chain, which is O of n. Here each step along a chain is a function call that waits, so then the calls would pile up too. Union and intersection go once through the lists. The space is one node for each name. To sum up: when the only question is whether something is in, and never how often or where, a set is the right structure.

```text
1,000 guests, asking for one who is in: best 1, average 1.4, worst 3 comparisons
1,000 guests, asking for one who is not: best 0, average 1.2, worst 3 comparisons
1,024 names chosen to have one hash: best 1, average 512.5, worst 1,024 comparisons
contains, add and remove: O(1) on average, O(n) at worst; union and intersection: O(n + m) on average
call stack: one call for each node of a chain, up to 1,024 deep on the unlucky list
space: O(n), one node for each name
already in Java: java.util.HashSet, which is a HashMap that ignores its values
```

## Everything the demo prints

```text
A queue at the door
  1,000 names on paper, and each guest waits while the list is read: 500.5 names on average
  someone who is not invited waits longest, for all 1,000

Is this name in?
  the family's list: {Dan, Ann, Ben, Cat}
  the order comes from the hashes, not from who was written down first
  contains(Cat) = true: 1 comparison
  contains(Zoe) = false: 0 comparisons

Never in twice
  add(Ann) = false, because Ann is in already, and there are still 4 names
  add(Eve) = true, and now there are 5
  remove(Dan) = true, and remove(Dan) again = false

Two lists, one party
  family: {Ann, Ben, Eve, Cat}
  friends: {Eve, Gus, Fay, Cat}
  union, for the invitations: {Ann, Ben, Eve, Gus, Fay, Cat}, with nobody invited twice
  intersection, on both lists: {Eve, Cat}

Any element with a hash code
  GenericRecursiveChainedHashSet<Guest> holds 2 guests called Ann, from different streets
  contains(Ann from Mill Lane) = true, though it is asked with a new Guest object
  with a class that has no equals and hashCode of its own, that answer would be false

Good days and bad days
  1,000 guests, asking for one who is in: best 1, average 1.4, worst 3 comparisons
  1,000 guests, asking for one who is not: best 0, average 1.2, worst 3 comparisons
  1,024 names chosen to have one hash: best 1, average 512.5, worst 1,024 comparisons
  contains, add and remove: O(1) on average, O(n) at worst; union and intersection: O(n + m) on average
  call stack: one call for each node of a chain, up to 1,024 deep on the unlucky list
  space: O(n), one node for each name
  already in Java: java.util.HashSet, which is a HashMap that ignores its values
```

[Back to the project](../README.md)

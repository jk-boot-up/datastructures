# Splay Tree, explained

**Contacts on a phone: whoever you call moves to the top of the tree, so the people you call often are found at once.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Ann, and the plumber

![not everyone is needed equally often](images/ann-and-the-plumber.svg)

*not everyone is needed equally often*

You call Ann every day, and the plumber once a year. A tree that keeps all its sides even makes both of them equally hard to find. The splay tree has another idea. It keeps nothing even. It simply puts the person you have just called at the top.

```text
you call Ann every day and the plumber once a year
a tree that keeps all its sides even makes both of them equally hard to find
this one keeps no sides even: it puts whoever you just called at the top
```

## Seven contacts

![one long line, for now](images/seven-contacts.svg)

*one long line, for now*

Seven contacts are typed in, from Ann to Gus. Each new one goes to the top as well. So they make one long line, with Gus at the top and Ann at the bottom. That looks bad, but wait.

```text
a new contact goes on top, so from Ann to Gus they make one long line
as (left, name, right): ((((((Ann Ben -) Cat -) Dan -) Eve -) Fay -) Gus -)
```

## Calling Ann

![Ann is at the top, and the line is folded](images/calling-ann.svg)

*Ann is at the top, and the line is folded*

You call Ann. The search goes down the whole line, and looks at seven contacts. Then Ann is brought to the top by turns. These turns do more than that: they fold the long line together. Now Ann is found at once. And Ben, who was sixth, needs only four looks. The whole path became shorter.

```text
Ann is at the bottom, so the search looks at 7 contacts
then turns bring Ann to the top: (- Ann (((- Ben Cat) Dan Eve) Fay Gus))
calling Ann again looks at 1
Ben was just above Ann, sixth from the top, and now needs 4: the whole path became shorter
```

## Those called lately stay near

![Ann, and Dan just below](images/those-called-lately-stay-near.svg)

*Ann, and Dan just below*

Next you call Dan, and then Ann again. Each time, the one you call comes to the top. The people you called lately are always near the top, and the others sink slowly. The tree learns your habits, without counting anything.

```text
Dan: ((- Ann (- Ben Cat)) Dan (Eve Fay Gus))
Ann: (- Ann ((- Ben Cat) Dan (Eve Fay Gus)))
those called lately are near the top, and the rest sink slowly
```

## Bob is not there

![Bob goes right at the top](images/bob-is-not-there.svg)

*Bob goes right at the top*

You look for Bob, who is not there. The last contact on the way, Cat, comes to the top instead. Cat is a neighbour of Bob in the alphabet. So when Bob is put in, the new contact can go right at the top, with the smaller names on the left, and the larger ones on the right.

```text
contains Bob: no, and the last contact looked at, Cat, comes to the top
that is a neighbour of Bob, so Bob can go right above: ((Ann Ben -) Bob (- Cat (- Dan (Eve Fay Gus))))
```

## A contact deleted

![two parts, joined again](images/a-contact-deleted.svg)

*two parts, joined again*

To delete Bob, bring Bob to the top and take the top off. Two trees are left. All names in the left one are smaller than all in the right one. So bring the largest of the left tree to its top, and hang the right tree below it.

```text
Bob comes to the top and is taken off, and the two sides are joined: (Ann Ben (- Cat (- Dan (Eve Fay Gus))))
```

## Names with numbers

![ordered by name, the newest at the top](images/names-with-numbers.svg)

*ordered by name, the newest at the top*

Real contacts have a telephone number. Here a key is a name and a number together, ordered by the name. Dan was added last, and so is at the top. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a tree of structs, ordered by name: Ann on 555 0101, Dan on 555 0102, Gus on 555 0103
at the top, the last one added: Dan
```

## One slow call, many quick ones

![O(n) for one call, O(log n) on average](images/one-slow-call-many-quick-ones.svg)

*O(n) for one call, O(log n) on average*

How fast is it? In a line of one thousand, calling the first person looks at all one thousand. But calling the same one again looks at one. A single call can be slow, O of n. But each slow call folds the tree, so over many calls the average is O of log n.

```text
1,000 contacts typed in from A to Z make a line: calling the first looks at 1000
calling the same one again looks at 1
calling everyone once, in a mixed order: best 5, average 14.2, worst 214 contacts looked at
```

## Where it shines

![often used, quickly found](images/where-it-shines.svg)

*often used, quickly found*

And when nine calls in ten go to the same five people, the average is less than four looks. There, it beats a tree with even sides. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped. So the recursive form should not be used for a very long line. There is one thing to remember. Even a search changes the tree, so two parts of a program must not search at the same time. The space is O of n. To sum up: what you use often is always close at hand.

```text
1,000 calls, nine in ten to the same five: best 1, average 3.8, worst 19 contacts looked at
space: O(n), two pointers for each contact and nothing to keep the tree in shape
the price: even a search changes the tree, so two threads cannot search at the same time
already in C: nothing in the standard library
```

## Everything the demo prints

```text
Some contacts are called more than others
  you call Ann every day and the plumber once a year
  a tree that keeps all its sides even makes both of them equally hard to find
  this one keeps no sides even: it puts whoever you just called at the top

Seven contacts
  a new contact goes on top, so from Ann to Gus they make one long line
  as (left, name, right): ((((((Ann Ben -) Cat -) Dan -) Eve -) Fay -) Gus -)

Calling Ann
  Ann is at the bottom, so the search looks at 7 contacts
  then turns bring Ann to the top: (- Ann (((- Ben Cat) Dan Eve) Fay Gus))
  calling Ann again looks at 1
  Ben was just above Ann, sixth from the top, and now needs 4: the whole path became shorter

Calling two others
  Dan: ((- Ann (- Ben Cat)) Dan (Eve Fay Gus))
  Ann: (- Ann ((- Ben Cat) Dan (Eve Fay Gus)))
  those called lately are near the top, and the rest sink slowly

Someone who is not there
  contains Bob: no, and the last contact looked at, Cat, comes to the top
  that is a neighbour of Bob, so Bob can go right above: ((Ann Ben -) Bob (- Cat (- Dan (Eve Fay Gus))))

A contact deleted
  Bob comes to the top and is taken off, and the two sides are joined: (Ann Ben (- Cat (- Dan (Eve Fay Gus))))

Any key with an order
  a tree of structs, ordered by name: Ann on 555 0101, Dan on 555 0102, Gus on 555 0103
  at the top, the last one added: Dan

Good days and bad days
  1,000 contacts typed in from A to Z make a line: calling the first looks at 1000
  calling the same one again looks at 1
  calling everyone once, in a mixed order: best 5, average 14.2, worst 214 contacts looked at
  1,000 calls, nine in ten to the same five: best 1, average 3.8, worst 19 contacts looked at
  contains, insert and delete: best O(1), average O(log n) over many calls, worst O(n) for a single one
  call stack: one call for two rows, so about 500 calls deep for that line of 1,000
  a line of 1,000,000: the call stack overflowed and the operating system stopped the process
  space: O(n), two pointers for each contact and nothing to keep the tree in shape
  the price: even a search changes the tree, so two threads cannot search at the same time
  already in C: nothing in the standard library
```

[Back to the project](../README.md)

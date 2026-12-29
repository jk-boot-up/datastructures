# Consistent Hash Ring, explained

**Books are shared among library branches on a circle, so when a branch opens, only its own share of books moves.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## One branch more

![752 of 1,000 books must move](images/one-branch-more.svg)

*752 of 1,000 books must move*

One thousand books are shared among three branches of a library. The title of a book is turned into a number, it is divided by three, and the remainder names the branch. That is simple. But then a fourth branch opens. Now the number is divided by four, nearly every remainder changes, and seven hundred and fifty two books have to move. For one new branch!

```text
1,000 books among 3 branches: the title's hash, divided by 3, and the remainder names the branch
a fourth branch opens, so now it is divided by 4, and 752 of the 1,000 books have to move
```

## A circle

![each branch has a place on the circle](images/a-circle.svg)

*each branch has a place on the circle*

So let us forget the remainder, and draw a circle. The name of each branch is turned into a number too, and the number is a place on the circle. West is at one hundred and five degrees, East at two hundred and thirty four, and North at two hundred and eighty five.

```text
West is at 105 degrees
East is at 234 degrees
North is at 285 degrees
Emma is at 153 degrees, and goes round to East
Persuasion is at 21 degrees, and goes round to West
Dubliners is at 302 degrees, and goes round to West
```

## Go on to the next branch

![clockwise to the next branch](images/go-on-to-the-next-branch.svg)

*clockwise to the next branch*

Each book gets a place on the same circle. From there, go round clockwise, until you meet a branch. Emma is at one hundred and fifty three, and the next branch is East. Dubliners is behind the last branch, so it goes past the top, and on to West. This is a consistent hash ring.

```text
Emma is at 153 degrees, and goes round to East
Persuasion is at 21 degrees, and goes round to West
Dubliners is at 302 degrees, and goes round to West
```

## Fair shares

![many places make fair shares](images/fair-shares.svg)

*many places make fair shares*

But the branches do not stand evenly on the circle. The gap before West is large, so West gets five hundred and fourteen books, and North only one hundred and thirty six. The remedy is simple. Each branch gets not one place on the circle, but one hundred. Large and small gaps even out, and the shares become nearly equal.

```text
with 1 point each: North 136, East 350, West 514 books, because the gaps are not equal
with 100 points each: North 337, East 281, West 382, because many gaps even out
```

## The fourth branch opens

![only 241 books move, all to South](images/the-fourth-branch-opens.svg)

*only 241 books move, all to South*

Now the fourth branch opens, and is called South. Its one hundred points go on the circle. Each of them takes over only the books just before it. Two hundred and forty one books move, and all of them move to South. Every other book stays where it was. Before, it was seven hundred and fifty two.

```text
North 293, East 225, West 241, South 241
241 books move, all of them to South; every other book stays where it was
```

## A branch closes

![exactly the books that East had](images/a-branch-closes.svg)

*exactly the books that East had*

And when a branch closes? East goes, and its points leave the circle. Its two hundred and twenty five books each go on to the next branch. The books of the other branches do not move at all.

```text
North 391, West 314, South 295
225 books move: exactly the ones East had
```

## Customers and machines

![from a customer to a machine](images/customers-and-machines.svg)

*from a customer to a machine*

The ring is not only for books. In a data centre, the numbers of customers are shared among machines in the same way. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
whole numbers for both, from a customer to a machine: customer 5001 is on machine 2
a branch is found by its name alone, so changing its shelves does not move its books
```

## What it costs

![O(log p) for p points](images/what-it-costs.svg)

*O(log p) for p points*

What does it cost? The points are kept in a sorted array, and the next one is found by halving. Among three hundred points, that takes eight or nine comparisons, in the best, the average and the worst case. That is O of log p, for p points. Each halving is a function call here, so only a handful of calls ever wait. Opening or closing one of n branches moves about one book in n. The space is one place for each point. To sum up: when the number of places changes, a ring moves only what has to move. Large websites and databases share their data like this.

```text
the ring has 300 points
finding a book's branch: best 8, average 8.3, worst 9 comparisons
that is O(log p) for p points, in the best, average and worst case alike
call stack: one call for each comparison and one more to stop, because every call halves what is left
opening or closing one of n branches moves about 1 book in n; with remainders it moves nearly all
space: O(p); more points mean fairer shares and a bigger array
already in C: nothing
```

## Everything the demo prints

```text
One branch more, and every book moves
  1,000 books among 3 branches: the title's hash, divided by 3, and the remainder names the branch
  a fourth branch opens, so now it is divided by 4, and 752 of the 1,000 books have to move

Branches and books on one circle
  West is at 105 degrees
  East is at 234 degrees
  North is at 285 degrees
  Emma is at 153 degrees, and goes round to East
  Persuasion is at 21 degrees, and goes round to West
  Dubliners is at 302 degrees, and goes round to West

Fair shares
  with 1 point each: North 136, East 350, West 514 books, because the gaps are not equal
  with 100 points each: North 337, East 281, West 382, because many gaps even out

The fourth branch opens
  North 293, East 225, West 241, South 241
  241 books move, all of them to South; every other book stays where it was

A branch closes
  North 391, West 314, South 295
  225 books move: exactly the ones East had

Any node, any key
  whole numbers for both, from a customer to a machine: customer 5001 is on machine 2
  a branch is found by its name alone, so changing its shelves does not move its books

Good days and bad days
  the ring has 300 points
  finding a book's branch: best 8, average 8.3, worst 9 comparisons
  that is O(log p) for p points, in the best, average and worst case alike
  call stack: one call for each comparison and one more to stop, because every call halves what is left
  opening or closing one of n branches moves about 1 book in n; with remainders it moves nearly all
  space: O(p); more points mean fairer shares and a bigger array
  already in C: nothing
```

[Back to the project](../README.md)

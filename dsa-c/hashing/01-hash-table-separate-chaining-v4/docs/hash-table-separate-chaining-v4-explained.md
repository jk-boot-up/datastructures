# Hash Table with Separate Chaining, explained

**A library where a small sum with the letters of the title names the shelf, so nobody has to search.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Looking along every shelf

![must we really search?](images/looking-along-every-shelf.svg)

*must we really search?*

A library has one thousand books, in the order they arrived. To find one, somebody walks along the shelves and reads titles, five hundred of them on average. Sorting the books helps, but then each new book must be squeezed into its place. Could the title itself tell us the shelf?

```text
1,000 books in the order they arrived: finding one takes 500.5 comparisons on average
sorting them helps, but then every new book has to be squeezed into its place
```

## From letters to a number

![2,163,804 divided by 8 leaves 4](images/from-letters-to-a-number.svg)

*2,163,804 divided by 8 leaves 4*

It can. Inside a computer, each letter is a number. We take the first letter's number, multiply it by thirty one, add the next letter, and go on like that. For Emma, this gives a little more than two million. This number is called the hash. Now divide it by the number of shelves, which is eight, and keep the remainder. It is four, so Emma goes on shelf four.

```text
"Emma": E is 69, m is 109, m is 109, a is 97
divided by 8 shelves, the remainder is 4: Emma goes on shelf 4
shelf 4: Emma
```

## Each book on its own shelf

![the sum leads straight to the shelf](images/each-book-on-its-own-shelf.svg)

*the sum leads straight to the shelf*

The same sum is done for every book. When somebody asks for Dracula, the sum is done again, and it leads straight to shelf two. No searching at all, whether the library has five books or five million. This is a hash table.

```text
divided by 8 shelves, the remainder is 4: Emma goes on shelf 4
five books, each on the shelf its title gives:
shelf 0: Ulysses
shelf 2: Dracula
shelf 4: Emma
shelf 6: Middlemarch
shelf 7: Persuasion
```

## Two books, one shelf

![books with the same shelf make a chain](images/two-books-one-shelf.svg)

*books with the same shelf make a chain*

But Ivanhoe leads to shelf four too, where Emma already is. This is called a collision. It cannot be avoided, because there are far more titles than shelves. So each shelf holds a chain: a small linked list. Emma now takes two comparisons. And a book on an empty shelf is known to be missing at once.

```text
Ivanhoe gives shelf 4 too, so the two make a chain:
shelf 4: Ivanhoe -> Emma
get Emma: Austen, after 2 comparisons, one call for each, because Ivanhoe is looked at first
get Walden: not found, after 0 comparisons, because its shelf is empty
```

## One call for each book in the chain

![two calls for two books](images/one-call-for-each-book-in-the-chain.svg)

*two calls for two books*

Here the chain is searched by a function that calls itself. Is this the book? If not, ask the same question for the rest of the chain. If the chain is at its end, the book is not here. For Emma, that is two calls. Chains are short, so the calls stay few.

```text
get Emma: Austen, after 2 comparisons, one call for each, because Ivanhoe is looked at first
```

## More shelves

![twice the shelves, and every book is placed again](images/more-shelves.svg)

*twice the shelves, and every book is placed again*

If books keep coming, the chains grow, and the table gets slow. So there is a rule: at most three books for every four shelves. A seventh book would be too many, so the number of shelves is doubled to sixteen. Now every sum is divided by sixteen instead of eight, and each book goes to its new shelf. Emma and Ivanhoe are no longer together.

```text
a seventh book would be more than 3 for every 4 shelves, so there are now 16 shelves
every title is divided by 16 instead of 8, and 6 books are put in place again:
shelf 0: Ulysses
shelf 4: Ivanhoe
shelf 7: Persuasion
shelf 10: Dracula
shelf 12: Emma
shelf 14: Middlemarch
shelf 15: Beloved
Emma and Ivanhoe are no longer together
```

## Changed and taken away

![always the same three steps](images/changed-and-taken-away.svg)

*always the same three steps*

Putting Emma in a second time does not add a book. The table finds the old one and changes its author. To take Dracula away, go to its shelf, and take it out of the chain. Every operation begins in the same way: do the sum, go to the shelf, and look only there.

```text
put Emma again, by Jane Austen: replaced, and there are still 7 books
delete Dracula: its node is freed, and 6 are left
get Dracula: not found
```

## Any key with a hash

![equal keys, equal hashes](images/any-key-with-a-hash.svg)

*equal keys, equal hashes*

The key does not have to be a title. Here it is an edition, with a title and a year. Two things are needed for a new kind of key: a way to work out its hash, and a way to compare two of them. And they must agree. Equal keys must always have the same hash, or they are sent to different shelves, and never found. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a struct with a title and a year as the key: where is the 1815 Emma? basement
the table is given a hash function and a comparison, and both use the title and the year
if they disagreed, equal keys could be sent to different shelves
```

## A good day

![O(1) on average](images/a-good-day.svg)

*O(1) on average*

How fast is it? Among one thousand books, one comparison is the best case, the average is one point four, and the worst is three. Ten times as many books would not change that, because the shelves grow with them. So getting, putting and taking away are O of one on average.

```text
get among 1,000 ordinary titles: best 1, average 1.4, worst 3 comparisons
get, put and delete: O(1) on average, O(n) at worst; a put that has to grow costs O(n), but rarely
space: O(n), with 2048 shelves for 1,000 books
```

## A very bad day

![O(n) at worst](images/a-very-bad-day.svg)

*O(n) at worst*

And the worst case? If all keys had the same hash, they would all be in one chain, and the table would be only a slow list: O of n. This hardly ever happens by itself, but such keys can be chosen on purpose. The recursive search would then also need one waiting call for each of them. The space is O of n, with some empty shelves. To sum up: a hash table works out where a thing is, instead of looking for it. It is one of the most useful structures there are.

```text
get among 1,024 titles chosen to have one hash: best 1, average 512.5, worst 1024 comparisons
"Aa" and "BB" have the same hash, so any mixture of them does too: one chain of 1,024
space: O(n), with 2048 shelves for 1,000 books
already in C: nothing in the standard library; POSIX has a fixed-size one, hsearch
```

## Everything the demo prints

```text
Looking along every shelf
  1,000 books in the order they arrived: finding one takes 500.5 comparisons on average
  sorting them helps, but then every new book has to be squeezed into its place

A sum that names the shelf
  "Emma": E is 69, m is 109, m is 109, a is 97
  ((69 x 31 + 109) x 31 + 109) x 31 + 97 = 2163804
  divided by 8 shelves, the remainder is 4: Emma goes on shelf 4
  five books, each on the shelf its title gives:
    shelf 0: Ulysses
    shelf 2: Dracula
    shelf 4: Emma
    shelf 6: Middlemarch
    shelf 7: Persuasion

Two books, one shelf
  Ivanhoe gives shelf 4 too, so the two make a chain:
    shelf 0: Ulysses
    shelf 2: Dracula
    shelf 4: Ivanhoe -> Emma
    shelf 6: Middlemarch
    shelf 7: Persuasion
  get Emma: Austen, after 2 comparisons, one call for each, because Ivanhoe is looked at first
  get Walden: not found, after 0 comparisons, because its shelf is empty

More shelves
  a seventh book would be more than 3 for every 4 shelves, so there are now 16 shelves
  every title is divided by 16 instead of 8, and 6 books are put in place again:
    shelf 0: Ulysses
    shelf 4: Ivanhoe
    shelf 7: Persuasion
    shelf 10: Dracula
    shelf 12: Emma
    shelf 14: Middlemarch
    shelf 15: Beloved
  Emma and Ivanhoe are no longer together

Changed and taken away
  put Emma again, by Jane Austen: replaced, and there are still 7 books
  delete Dracula: its node is freed, and 6 are left
  get Dracula: not found

Any key with a hash
  a struct with a title and a year as the key: where is the 1815 Emma? basement
  the table is given a hash function and a comparison, and both use the title and the year
  if they disagreed, equal keys could be sent to different shelves

Good days and bad days
  get among 1,000 ordinary titles: best 1, average 1.4, worst 3 comparisons
  get among 1,024 titles chosen to have one hash: best 1, average 512.5, worst 1024 comparisons
  "Aa" and "BB" have the same hash, so any mixture of them does too: one chain of 1,024
  get, put and delete: O(1) on average, O(n) at worst; a put that has to grow costs O(n), but rarely
  call stack: one call for each node, so 3 deep in the fair table and 1,024 in the unlucky one
  space: O(n), with 2048 shelves for 1,000 books
  already in C: nothing in the standard library; POSIX has a fixed-size one, hsearch
```

[Back to the project](../README.md)

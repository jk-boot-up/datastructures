# Adjacency Matrix, explained

**Five friends in a table: one look tells whether two of them know each other.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Five people and their friends

![five vertices and four edges](images/five-people-and-their-friends.svg)

*five vertices and four edges*

Here are five people. A line between two of them means that they know each other. Ann, Ben and Cat all know each other, Cat also knows Dan, and Eve knows nobody yet. Such a picture of things and connections is called a graph. The things are its vertices, and the connections are its edges.

```text
five people, with a row and a column for each, and an x where two know each other
Ann Ben Cat Dan Eve
Ann   .   x   x   .   .
Ben   x   .   x   .   .
Cat   x   x   .   x   .
Dan   .   .   x   .   .
Eve   .   .   .   .   .
```

## The same as a table

![one row and one column for each](images/the-same-as-a-table.svg)

*one row and one column for each*

A computer needs this in another form. So we make a table, with one row and one column for each person. Where two people know each other, we put an X. This table is called an adjacency matrix.

```text
five people, with a row and a column for each, and an x where two know each other
Ann Ben Cat Dan Eve
Ann   .   x   x   .   .
Ben   x   .   x   .   .
Cat   x   x   .   x   .
Dan   .   .   x   .   .
Eve   .   .   .   .   .
```

## One look is enough

![Ann and Cat: yes. Ben and Dan: no.](images/one-look-is-enough.svg)

*Ann and Cat: yes. Ben and Dan: no.*

Does Ann know Cat? We go to row Ann, column Cat, and there is an X. Yes. Does Ben know Dan? Row Ben, column Dan. The cell is empty, so no. That is one look each time, and it would be the same with a thousand people.

```text
does Ann know Cat? row Ann, column Cat: yes
does Ben know Dan? row Ben, column Dan: no
one look each, however many people there are
```

## Every X is there twice

![two cells for one edge](images/every-x-is-there-twice.svg)

*two cells for one edge*

Now Dan meets Eve. If Dan knows Eve, then Eve knows Dan. So we put two X's, one in row Dan, and one in row Eve. One half of the table is the mirror image of the other half.

```text
Dan meets Eve, so there is an x in row Dan and one in row Eve
Ann Ben Cat Dan Eve
Ann   .   x   x   .   .
Ben   x   .   x   .   .
Cat   x   x   .   x   .
Dan   .   .   x   .   x
Eve   .   .   .   x   .
one half of the table is the mirror image of the other
```

## All friends of one

![five looks for three friends](images/all-friends-of-one.svg)

*five looks for three friends*

Who are all the friends of Cat? For that, we read the whole row. There are Ann, Ben and Dan. It took five looks to find three friends. With a thousand people, it would always be a thousand looks, even for somebody with no friends at all.

```text
Cat knows Ann, Ben, Dan
to find them, the whole row is read: 5 looks for 3 friends
```

## How news travels

![Ann, Ben, Cat, Dan, Eve](images/how-news-travels.svg)

*Ann, Ben, Cat, Dan, Eve*

Ann hears some news, and everybody tells it on. Who will hear it? We read the row of Ann, and the first one is Ben. We go straight on to Ben, and from Ben to Cat, then to Dan, then to Eve. When there is nobody new, we go one step back. This is called depth-first search.

```text
Ann hears some news, and everybody tells it on: Ann, Ben, Cat, Dan, Eve
always on to somebody who has not heard it, and one step back when there is nobody
each row is read once: 25 looks
Cat and Dan fall out, and now it only gets to Ann, Ben, Cat
```

## Cat and Dan fall out

![only three hear it now](images/cat-and-dan-fall-out.svg)

*only three hear it now*

Then Cat and Dan fall out, and two X's are wiped away. Now the news only gets to Ann, Ben and Cat. Dan and Eve never hear it.

```text
Ann hears some news, and everybody tells it on: Ann, Ben, Cat, Dan, Eve
always on to somebody who has not heard it, and one step back when there is nobody
each row is read once: 25 looks
Cat and Dan fall out, and now it only gets to Ann, Ben, Cat
```

## The way back

![a list instead of open calls](images/the-way-back.svg)

*a list instead of open calls*

To find the way back, we keep a list of the people on the way from Ann to here. For each of them, we also remember which column comes next. When a whole row has been read, that person is taken off the list, and we go on with the one before.

```text
Ann hears some news, and everybody tells it on: Ann, Ben, Cat, Dan, Eve
always on to somebody who has not heard it, and one step back when there is nobody
each row is read once: 25 looks
Cat and Dan fall out, and now it only gets to Ann, Ben, Cat
```

## Any type of vertex

![Ann from Oslo knows Ben from Rome](images/any-type-of-vertex.svg)

*Ann from Oslo knows Ben from Rome*

The vertices can be of any type. The table only works with their numbers. Here they are people with a name and a town: Ann from Oslo knows Ben from Rome. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a graph of structs: Ann from Oslo knows Ben from Rome
```

## What it costs

![one look for two people, a whole row for all friends](images/what-it-costs.svg)

*one look for two people, a whole row for all friends*

What does it cost? Asking about two people, adding an edge and removing one are O of one, always. Finding all friends of one is always O of n. And letting the news travel is O of n squared, since each row is read once. The space is O of n squared as well. For one thousand people with ten friends each, that is a million cells, and only ten thousand have an X. So this table is good for a small group where many know each other, and bad for a whole country. To sum up: a table answers at once, but it also stores everything that is not there.

```text
1,000 people with 10 friends each: do these two know each other? always 1 look
all friends of one: always 1,000 looks, also for somebody without friends
news that gets to everybody: 1,000,000 looks
has_edge, add_edge and remove_edge: O(1), always
neighbours: O(n), and reachable_from: O(n squared), for n people
space: O(n squared), 1,000,000 cells here, and only 10,000 of them have an x
good for a small group where many know each other, and bad for a whole country
already in C: nothing
```

## Everything the demo prints

```text
Who knows whom
  five people, with a row and a column for each, and an x where two know each other
        Ann Ben Cat Dan Eve
    Ann   .   x   x   .   .
    Ben   x   .   x   .   .
    Cat   x   x   .   x   .
    Dan   .   .   x   .   .
    Eve   .   .   .   .   .

One look is enough
  does Ann know Cat? row Ann, column Cat: yes
  does Ben know Dan? row Ben, column Dan: no
  one look each, however many people there are

Every x is there twice
  Dan meets Eve, so there is an x in row Dan and one in row Eve
        Ann Ben Cat Dan Eve
    Ann   .   x   x   .   .
    Ben   x   .   x   .   .
    Cat   x   x   .   x   .
    Dan   .   .   x   .   x
    Eve   .   .   .   x   .
  one half of the table is the mirror image of the other

All friends of one
  Cat knows Ann, Ben, Dan
  to find them, the whole row is read: 5 looks for 3 friends

How news travels
  Ann hears some news, and everybody tells it on: Ann, Ben, Cat, Dan, Eve
  always on to somebody who has not heard it, and one step back when there is nobody
  each row is read once: 25 looks
  Cat and Dan fall out, and now it only gets to Ann, Ben, Cat

Any type of vertex
  a graph of structs: Ann from Oslo knows Ben from Rome

Good days and bad days
  1,000 people with 10 friends each: do these two know each other? always 1 look
  all friends of one: always 1,000 looks, also for somebody without friends
  news that gets to everybody: 1,000,000 looks
  has_edge, add_edge and remove_edge: O(1), always
  neighbours: O(n), and reachable_from: O(n squared), for n people
  space: O(n squared), 1,000,000 cells here, and only 10,000 of them have an x
  good for a small group where many know each other, and bad for a whole country
  already in C: nothing
```

[Back to the project](../README.md)

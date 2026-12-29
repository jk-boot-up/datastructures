# Adjacency List, explained

**A city of one-way streets: each place keeps a list of the streets that begin there.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## One-way streets

![seven streets, all one-way](images/one-way-streets.svg)

*seven streets, all one-way*

This is a small city, and every street is a one-way street. An arrow from the Station to the Market means that you can drive that way, but not back. In a graph, such edges are called directed.

```text
each place has a list of the streets that begin there
Station: -> Market -> Museum
Market: -> Park
Museum: -> Park
Park: -> Station -> Harbour
Harbour:
Castle: -> Station
7 streets, and 7 entries; a table would have 36 cells
```

## A list for each place

![seven streets, seven entries](images/a-list-for-each-place.svg)

*seven streets, seven entries*

A table with a row and a column for each place would be mostly empty. So instead, each place gets a list of the streets that begin there. The Station has two, to the Market and to the Museum. The Harbour has none. There are seven streets, so there are seven entries, and nothing is stored for a street that does not exist.

```text
each place has a list of the streets that begin there
Station: -> Market -> Museum
Market: -> Park
Museum: -> Park
Park: -> Station -> Harbour
Harbour:
Castle: -> Station
7 streets, and 7 entries; a table would have 36 cells
```

## Is there a street?

![yes, after two looks; and back: no](images/is-there-a-street.svg)

*yes, after two looks; and back: no*

Is there a street from the Station to the Museum? We go to the list of the Station and read it from the front. The Market is not it. The Museum is. So yes, after two looks. And back? The list of the Museum has only the Park, so no.

```text
from the Station to the Museum? yes, after 2 looks into the list of the Station
and back? no, because these are one-way streets
```

## Where can I drive?

![Station, Market, Park, Harbour, Museum](images/where-can-i-drive.svg)

*Station, Market, Park, Harbour, Museum*

Where can I drive from the Station? We always go straight on to a new place: the Market, the Park, the Harbour. That is a dead end, so we go back until there is another street, and that leads to the Museum. The Castle cannot be reached. This is a depth-first search.

```text
from the Station, always straight on, and back only at a dead end: Station, Market, Park, Harbour, Museum
each street is looked at once: 6 looks
the Castle is not there: a street begins at it, but none leads to it
```

## How far is it?

![one street away, then two, then three](images/how-far-is-it.svg)

*one street away, then two, then three*

How far is each place from the Station, counted in streets? Now we do not rush ahead. First we take all places that are one street away, the Market and the Museum. Then all that are two away, the Park. Then three, the Harbour. This is a breadth-first search, and it finds the way with the fewest streets.

```text
first all places one street away, then two, then three: Station 0, Market 1, Museum 1, Park 2, Harbour 3, Castle never
```

## A street is closed

![Station, Market, Museum, Park, Harbour](images/a-street-is-closed.svg)

*Station, Market, Museum, Park, Harbour*

The street from the Market to the Park is closed. We take it out of the list of the Market. Now the drive is another one: from the Market we have to go back, and we get to the Park through the Museum.

```text
no way from the Market to the Park now, so the drive is Station, Market, Museum, Park, Harbour
```

## The search calls itself

![one open call for each place on the way](images/the-search-calls-itself.svg)

*one open call for each place on the way*

Here the depth-first search calls itself. To visit a place, we make a note of it, and then visit each new place that a street leads to. The calls that are still open are the way back to the Station. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. On one road through a million crossings it is full, and the program is stopped.

```text
call stack: one call for each crossing on the way, 1,000 deep here
```

## Any type of place

![Castle, 900 visitors, to Harbour, 400](images/any-type-of-place.svg)

*Castle, 900 visitors, to Harbour, 400*

The places can be of any type. The lists only work with their numbers. Here each place has a name and a number of visitors. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a graph of structs: Castle (900 visitors) -> Harbour (400 visitors)
```

## What it costs

![O(n + e) for a whole drive, and for the space](images/what-it-costs.svg)

*O(n + e) for a whole drive, and for the space*

What does it cost? In a city with one thousand crossings and three streets at each, finding a street takes one look at best, two on average, and three at worst. But if a street begins at one square to every other crossing, the last one takes nine hundred and ninety-nine looks. So it is O of d, where d is the number of streets that begin there. A drive through the whole city looks at each street once. That is three thousand looks, where a table needs a million. It is O of n plus e, for n places and e streets, and so is the space. To sum up: store only what is there, and most real maps fit easily.

```text
a drive to all of them: 3,000 looks, where a table needs 1,000,000
a square where a street begins to every other crossing: 999 looks for the last one
```

## Everything the demo prints

```text
One-way streets
  each place has a list of the streets that begin there
    Station: -> Market -> Museum
    Market: -> Park
    Museum: -> Park
    Park: -> Station -> Harbour
    Harbour:
    Castle: -> Station
  7 streets, and 7 entries; a table would have 36 cells

Is there a street
  from the Station to the Museum? yes, after 2 looks into the list of the Station
  and back? no, because these are one-way streets

Where can I drive
  from the Station, always straight on, and back only at a dead end: Station, Market, Park, Harbour, Museum
  each street is looked at once: 6 looks
  the Castle is not there: a street begins at it, but none leads to it

How far is it
  first all places one street away, then two, then three: Station 0, Market 1, Museum 1, Park 2, Harbour 3, Castle never

A street is closed
  no way from the Market to the Park now, so the drive is Station, Market, Museum, Park, Harbour

Any type of vertex
  a graph of structs: Castle (900 visitors) -> Harbour (400 visitors)

Good days and bad days
  1,000 crossings with 3 streets each: is there a street?: best 1, average 2.0, worst 3 looks
  a drive to all of them: 3,000 looks, where a table needs 1,000,000
  call stack: one call for each crossing on the way, 1,000 deep here
  a square where a street begins to every other crossing: 999 looks for the last one
  add_vertex: O(1) on average; add_edge, has_edge and remove_edge: best O(1), worst O(d) for d streets that begin there
  reachable_from and distances_from: O(n + e), for n places and e streets
  one road through 1,000,000 crossings: the call stack overflowed and the operating system stopped the process
  space: O(n + e), only for streets that exist
  already in C: nothing
```

[Back to the project](../README.md)

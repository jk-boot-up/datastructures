# Edge List, explained

**All roads in one list, sorted by length, to plan the shortest cable for five villages.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Every road with its length

![seven roads, seven entries](images/every-road-with-its-length.svg)

*seven roads, seven entries*

Here are five villages and seven roads, and each road has a length in kilometres. The simplest way to store them is one list. Each entry says from where, to where, and how long. The order does not matter yet, and a new road just goes to the end.

```text
five villages and 7 roads, each with its length in kilometres, just one after another:
Ash-Bay 5, Cove-Elm 9, Bay-Cove 4, Cove-Dale 8, Dale-Elm 6, Ash-Cove 3, Bay-Dale 7
```

## Is there a road?

![five looks to find it, seven to be sure](images/is-there-a-road.svg)

*five looks to find it, seven to be sure*

Is there a road from Elm to Dale? We have to read the list from the front, and find it at the fifth look. From Ash to Elm? There is none, but to be sure, we have to look at all seven. So for such questions, this list is not good.

```text
from Elm to Dale? yes, at place 4, after 5 looks from the front
from Ash to Elm? no, and to be sure, all 7 have to be looked at
```

## The shortest road first

![sorted by the length](images/the-shortest-road-first.svg)

*sorted by the length*

But there is one thing it can do very well. We can sort it. Now the shortest road is first, from Ash to Cove, and the longest one is last.

```text
now the list is sorted by the length: Ash-Cove 3, Bay-Cove 4, Ash-Bay 5, Dale-Elm 6, Bay-Dale 7, Cove-Dale 8, Cove-Elm 9
```

## The cable gets planned

![take the shortest roads first](images/the-cable-gets-planned.svg)

*take the shortest roads first*

What is that good for? Each village needs a cable for the internet, and the cable runs along the roads. It should be as short as possible. So we take the shortest road first, from Ash to Cove. Then the next one, from Bay to Cove.

```text
each village needs the cable, and it should be as short as possible
so take the shortest road first, and leave out each road between two that are connected already
Ash-Cove 3: take it
Bay-Cove 4: take it
Ash-Bay 5: leave it out
Dale-Elm 6: take it
Bay-Dale 7: take it
Cove-Dale 8: leave it out
Cove-Elm 9: leave it out
4 roads connect five villages, with 20 km of cable
```

## One is left out

![Ash and Bay are connected already](images/one-is-left-out.svg)

*Ash and Bay are connected already*

The next one is from Ash to Bay. But these two are connected already, through Cove. So this road is not needed, and we leave it out.

```text
each village needs the cable, and it should be as short as possible
so take the shortest road first, and leave out each road between two that are connected already
Ash-Cove 3: take it
Bay-Cove 4: take it
Ash-Bay 5: leave it out
Dale-Elm 6: take it
Bay-Dale 7: take it
Cove-Dale 8: leave it out
Cove-Elm 9: leave it out
4 roads connect five villages, with 20 km of cable
```

## Four roads are enough

![four roads, 20 kilometres](images/four-roads-are-enough.svg)

*four roads, 20 kilometres*

We take Dale to Elm, and then Bay to Dale. Now all five villages are connected, and the two longest roads are left out. Four roads and twenty kilometres of cable, and there is no shorter way. This method is called Kruskal's algorithm.

```text
each village needs the cable, and it should be as short as possible
so take the shortest road first, and leave out each road between two that are connected already
Ash-Cove 3: take it
Bay-Cove 4: take it
Ash-Bay 5: leave it out
Dale-Elm 6: take it
Bay-Dale 7: take it
Cove-Dale 8: leave it out
Cove-Elm 9: leave it out
4 roads connect five villages, with 20 km of cable
```

## A road is closed

![the last entry fills the gap](images/a-road-is-closed.svg)

*the last entry fills the gap*

Then the road from Ash to Cove is closed. We take it out, and the last entry goes to its place, so that nothing else has to move. Then we sort and plan again. Now it is twenty-two kilometres.

```text
the road from Ash to Cove is taken out, and the last one in the list goes to its place
Cove-Elm 9, Bay-Cove 4, Ash-Bay 5, Dale-Elm 6, Bay-Dale 7, Cove-Dale 8
sorted and planned again: 22 km
```

## Any type of village

![Ash with 300 people, Bay with 120](images/any-type-of-village.svg)

*Ash with 300 people, Bay with 120*

The villages can be of any type, because the list only works with their numbers. Here each village has a name and a number of people. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a graph of structs: Ash (300 people) and Bay (120 people), 5 km
```

## What it costs

![O(e) to find one, O(e log e) to sort](images/what-it-costs.svg)

*O(e) to find one, O(e log e) to sort*

What does it cost? We looked for each of one thousand roads once. That took one look at best, five hundred on average, and a thousand at worst. So finding a road is O of e, where e is the number of roads. Adding one is O of one on average. Sorting is O of e times log e. The space is O of n plus e, with just one entry for each road. So this list is good when all roads are needed one after another, and bad when somebody asks about a single one. To sum up: the simplest form is often enough, when you go through everything anyway.

```text
1,000 roads, and each is looked for once: best 1, average 500.5, worst 1000 looks
```

## Everything the demo prints

```text
Every road with its length
  five villages and 7 roads, each with its length in kilometres, just one after another:
  Ash-Bay 5, Cove-Elm 9, Bay-Cove 4, Cove-Dale 8, Dale-Elm 6, Ash-Cove 3, Bay-Dale 7

Is there a road
  from Elm to Dale? yes, at place 4, after 5 looks from the front
  from Ash to Elm? no, and to be sure, all 7 have to be looked at

The shortest road first
  now the list is sorted by the length: Ash-Cove 3, Bay-Cove 4, Ash-Bay 5, Dale-Elm 6, Bay-Dale 7, Cove-Dale 8, Cove-Elm 9

The cable gets planned
  each village needs the cable, and it should be as short as possible
  so take the shortest road first, and leave out each road between two that are connected already
    Ash-Cove 3: take it
    Bay-Cove 4: take it
    Ash-Bay 5: leave it out
    Dale-Elm 6: take it
    Bay-Dale 7: take it
    Cove-Dale 8: leave it out
    Cove-Elm 9: leave it out
  4 roads connect five villages, with 20 km of cable

A road is closed
  the road from Ash to Cove is taken out, and the last one in the list goes to its place
  Cove-Elm 9, Bay-Cove 4, Ash-Bay 5, Dale-Elm 6, Bay-Dale 7, Cove-Dale 8
  sorted and planned again: 22 km

Any type of vertex
  a graph of structs: Ash (300 people) and Bay (120 people), 5 km

Good days and bad days
  1,000 roads, and each is looked for once: best 1, average 500.5, worst 1000 looks
  sorted, the first one has length 1 and the last one 1000
  add_edge: O(1) on average, for the entry goes to the end
  find_edge, remove_edge and all roads of one village: best O(1), average and worst O(e) for e roads
  sort_by_length: O(e log e); shortest_network: O(e log e + n squared) for n villages
  space: O(n + e), just one entry for each road, and nothing is simpler
  good when all roads are needed one after another, and bad when somebody asks about a single one
  already in C: nothing for the graph, but qsort for the sorting
```

[Back to the project](../README.md)

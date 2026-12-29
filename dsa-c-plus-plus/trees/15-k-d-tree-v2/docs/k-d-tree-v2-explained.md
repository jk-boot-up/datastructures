# K-D Tree, explained

**The nearest bus stop: the map is cut in two again and again, so most of the stops need not be looked at.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Which one is nearest?

![six stops on the map](images/which-one-is-nearest.svg)

*six stops on the map*

A town has six bus stops. Each has a place on the map: how far to the right, and how far up. Which one is the nearest to you? With a list, the way to every stop must be measured, and a big city has thousands. Sorting them from left to right does not help enough. A stop that is close from left to right may still be far away up or down.

```text
a town has six stops, each with an x and a y on the map: Harbour 2,3, School 4,7, Library 5,4, Station 7,2, Market 8,1, Park 9,6
a list would have to measure the way to every stop, and a big city has thousands
sorting them by x alone is no help: a stop with nearly the same x can be far away in y
```

## The first cut

![left and right of the Station](images/the-first-cut.svg)

*left and right of the Station*

So we cut the map. The Station is the middle one from left to right. A line through it cuts the map in two. Harbour, School and Library are on the left, and Market and Park on the right.

```text
Station has the middle x, so a line through it cuts the map into left and right
```

## The next cuts go the other way

![below and above, then left and right again](images/the-next-cuts-go-the-other-way.svg)

*below and above, then left and right again*

Each half is cut again, but now in the other direction, into below and above. On the left the cut goes through the Library, and on the right through the Park. The next cuts would be left and right again, and so on. K, D stands for k dimensions, which here are two.

```text
the left part is cut by y through Library, the right part by y through Park
```

## The cuts make a tree

![each row cuts in the other direction](images/the-cuts-make-a-tree.svg)

*each row cuts in the other direction*

The cuts form a tree. The Station is at the top. Everything on its left lies to the left on the map, and everything on its right lies to the right. One row further down, left means below, and right means above.

```text
as (left stop right): ((Harbour Library School) Station (Market Park -))
```

## A whole half left out

![the line is farther away than the Market](images/a-whole-half-left-out.svg)

*the line is farther away than the Market*

You stand at nine, two. Go down the tree to your part of the map. The best there is the Market, just around the corner. Could a stop on the other side of the Station's line be nearer? The line itself is farther away than the Market. So nothing behind it can win, and the whole left half is left out.

```text
nearest: Market, after looking at 3 stops of 6
Station's line is 2 away and Market is nearer, so nothing to the left of the line can win
```

## Looking across a line

![the line is near, so look behind it](images/looking-across-a-line.svg)

*the line is near, so look behind it*

Now you stand at two, five. In your part, above the Library's line, the best stop is far away. But the line is only one step from you. Behind it there could be something nearer. So the search has to look there too, and finds the Harbour. That is the rule: look across a line only if it is nearer than the best stop so far.

```text
nearest: Harbour, after looking at 4
on this side of Library's line the best is School, but the line is only 1 away
so the other side is looked at too, and Harbour is there
```

## A part of the map

![three stops in the frame](images/a-part-of-the-map.svg)

*three stops in the frame*

The tree can also answer: which stops are in this part of the map? At each line, ask if the part lies on one side only. If it does, the other side is left out. Here Station, Library and Market are found.

```text
x from 4 to 8 and y from 1 to 4: Station, Library, Market
```

## One call for each row

![one waiting call for each row](images/one-call-for-each-row.svg)

*one waiting call for each row*

In this project, the search is a function that calls itself for the near side, and then, if needed, for the far side. There is one waiting call for each row. In the city that is ten. But if stops are added along a straight road, from end to end, the tree is a line, and one thousand calls wait.

```text
call stack: one call for each row, 10 deep in the city and 1000 on the road
```

## What it costs

![O(log n) in a low tree, O(n) at worst](images/what-it-costs.svg)

*O(log n) in a low tree, O(n) at worst*

What does it cost? Among one thousand stops all over a city, fifteen are looked at on average, and thirty seven at worst. That is O of log n. On one straight road, added from end to end, the tree becomes a line, and the average is half of all stops. The worst case is O of n. It also happens when all stops are equally far away, in a circle around you. The space is O of n. To sum up: cut the space in two, and skip every part that is too far away.

```text
1,000 stops all over a city, the middle one first, in 10 rows: best 10, average 15.3, worst 37 stops looked at
1,000 stops on one straight road, added from end to end, in 1000 rows: best 2, average 501.5, worst 1000 stops looked at
36 stops in a circle, and you in the middle: 36 looked at, since all are equally far
nearest, in a low tree: best and average O(log n), since it always goes down to the last row; worst O(n)
insert: best O(1), average O(log n), worst O(n) when the tree is a line; all at once, middle first: O(n log n)
space: O(n), one node for each stop
already in C++: nothing
```

## Everything the demo prints

```text
Which bus stop is nearest?
  a town has six stops, each with an x and a y on the map: Harbour 2,3, School 4,7, Library 5,4, Station 7,2, Market 8,1, Park 9,6
  a list would have to measure the way to every stop, and a big city has thousands
  sorting them by x alone is no help: a stop with nearly the same x can be far away in y

Cut the map in two, again and again
  Station has the middle x, so a line through it cuts the map into left and right
  the left part is cut by y through Library, the right part by y through Park
  as (left stop right): ((Harbour Library School) Station (Market Park -))

Standing at 9,2
  nearest: Market, after looking at 3 stops of 6
  Station's line is 2 away and Market is nearer, so nothing to the left of the line can win

Standing at 2,5
  nearest: Harbour, after looking at 4
  on this side of Library's line the best is School, but the line is only 1 away
  so the other side is looked at too, and Harbour is there

Stops on a part of the map
  x from 4 to 8 and y from 1 to 4: Station, Library, Market

Good days and bad days
  1,000 stops all over a city, the middle one first, in 10 rows: best 10, average 15.3, worst 37 stops looked at
  1,000 stops on one straight road, added from end to end, in 1000 rows: best 2, average 501.5, worst 1000 stops looked at
  36 stops in a circle, and you in the middle: 36 looked at, since all are equally far
  nearest, in a low tree: best and average O(log n), since it always goes down to the last row; worst O(n)
  insert: best O(1), average O(log n), worst O(n) when the tree is a line; all at once, middle first: O(n log n)
  call stack: one call for each row, 10 deep in the city and 1000 on the road
  space: O(n), one node for each stop
  already in C++: nothing
```

[Back to the project](../README.md)

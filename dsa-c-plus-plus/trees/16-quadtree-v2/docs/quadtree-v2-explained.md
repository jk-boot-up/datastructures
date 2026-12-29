# Quadtree, explained

**A map that is cut into smaller squares only where there is much to see, so a phone finds the trees on its screen without looking at all of them.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## A map of a park

![ten trees, each with its place](images/a-map-of-a-park.svg)

*ten trees, each with its place*

A quadtree is a way to store things that have a place on a map, so that everything near one spot can be found quickly. Quad means four, and you will soon see why. Here is a park with ten trees. Each tree has a name, and two numbers: how far it is to the right, and how far it is up.

```text
the map of a park is 16 wide and 16 high, and has ten trees: Oak 2,3, Ash 12,4, Elm 5,13, Fir 10,11, Yew 3,1, Lime 1,2, Pine 6,2, Birch 2,1, Maple 13,14, Beech 5,6
```

## The phone shows only a part

![only Pine and Beech are on the screen](images/the-phone-shows-only-a-part.svg)

*only Pine and Beech are on the screen*

A visitor opens the map on a phone. The screen shows only a part of the park, and the phone must find the trees on that part. It could go through a list of all trees, and check each one. With ten trees that is fine. But a big park has thousands, and the list would be checked again each time the visitor moves the map.

```text
the screen of a phone shows a part of the map, and has to find the trees on that part
a list would have to look at every tree each time the map moves, and a big park has thousands
```

## One big square

![four trees fit in one square](images/one-big-square.svg)

*four trees fit in one square*

So let us sort the trees by where they stand. We begin with one square, which is the whole park. A square has room for four trees. Oak, Ash, Elm and Fir fit in, and nothing else is needed yet.

```text
a square has room for four trees, so at first the whole park is one square: [Oak Ash Elm Fir]
```

## The fifth tree

![one full square becomes four quarters](images/the-fifth-tree.svg)

*one full square becomes four quarters*

Now Yew is planted, and the square is full. So the square is split into four quarters, and each tree moves to the quarter where it stands. That is the four in the name. Oak and Yew stand close together, so they share the quarter at the bottom left, the south-west.

```text
Yew is the fifth, so the square is split into four quarters, and each tree moves to its own
as (south-west south-east north-west north-east): ([Oak Yew] [Ash] [Elm] [Fir])
```

## The crowded corner

![only the crowded quarter is split again](images/the-crowded-corner.svg)

*only the crowded quarter is split again*

Five more trees come. Most quarters still have room. But the south-west gets its fifth tree, so it is split in the same way, into four smaller quarters. The rest of the map stays as it is. Small squares appear only where many trees stand together, and an empty meadow stays one big square.

```text
with all ten trees: (([Oak Yew Lime Birch] [Pine] - [Beech]) [Ash] [Elm] [Fir Maple])
only the south-west was too full, so only the south-west was split again
```

## The same map as a tree

![each square knows how many trees it has](images/the-same-map-as-a-tree.svg)

*each square knows how many trees it has*

This is how the computer keeps it. The whole park is at the top. Below it are its four quarters, and below the crowded quarter are four more. Each square also keeps a number: how many trees it has in total. The squares form a tree, and that is why this is called a quadtree.

```text
with all ten trees: (([Oak Yew Lime Birch] [Pine] - [Beech]) [Ash] [Elm] [Fir Maple])
```

## Zoomed out

![no tree had to be looked at](images/zoomed-out.svg)

*no tree had to be looked at*

When the visitor zooms out, the names would not fit on the screen. So the phone shows one number for each quarter: six, one, one and two. The squares already know these numbers, so the phone does not look at a single tree.

```text
zoomed out, there is one number for each quarter: 6, 1, 1, 2
each square knows how many trees it has, so no tree had to be looked at
```

## Zoomed in

![Ash was looked at, but it is not on the screen](images/zoomed-in.svg)

*Ash was looked at, but it is not on the screen*

Now the visitor zooms in, on the part in amber. The phone starts with the whole park, and opens only squares that touch the screen. The two quarters at the top do not touch it, so they are left out at once. The small crowded corner does not touch it either, so its four trees are never looked at. Five squares are opened, and Pine and Beech are found.

```text
zoomed in on x from 4 to 11 and y from 0 to 7: Pine, Beech, after opening 5 squares of 9
the crowded corner is not on the screen, so its four trees were never looked at
```

## A square asks its quarters

![one call for each row of squares](images/a-square-asks-its-quarters.svg)

*one call for each row of squares*

How is this written? A function looks at one square. If the square does not touch the screen, it stops at once. If the square is split, the function calls itself for each of the four quarters. If it is not split, it checks the few trees inside. Each call waits until the smaller one below it is done, so there is never more than one waiting call for each row of squares.

```text
zoomed in on x from 4 to 11 and y from 0 to 7: Pine, Beech, after opening 5 squares of 9
```

## Two trees are cut down

![four trees fit in one square again](images/two-trees-are-cut-down.svg)

*four trees fit in one square again*

Pine and Lime are cut down. Now the south-west has only four trees left, and four fit in one square. So the small quarters are taken away, and their trees move back together. The map is always as simple as the trees allow.

```text
without Pine and Lime the south-west has four trees left, and they fit in one square again
now: ([Oak Yew Birch Beech] [Ash] [Elm] [Fir Maple])
```

## A good day

![average O(log n), best O(1)](images/a-good-day.svg)

*average O(log n), best O(1)*

How fast is it? The demo plants one thousand trees all over a big map. To find one of them by its place, only five or six squares are opened, and never more than seven. Each step down leaves three quarters of the map behind. So the average time grows with the logarithm of the number of trees: four times as many trees need only about one more step. In the best case, a tree stands almost alone in a big square, and the time does not grow at all.

```text
1,000 trees all over a map of 1,024 by 1,024 make 713 squares in 7 rows
finding one of them by its place: best 5, average 5.6, worst 7 squares opened
```

## The trees on one screen

![only the squares that the screen touches](images/the-trees-on-one-screen.svg)

*only the squares that the screen touches*

To find all trees on a small screen, about twenty squares are opened, out of more than seven hundred. If only their number is wanted, it is a little less, because a square that is wholly on the screen answers without being opened. In the worst case the screen shows the whole park, and then of course every tree must be listed.

```text
all trees on a screen of 100 by 100: best 8, average 19.9, worst 32 squares opened
only the number of trees on it: best 8, average 17.7, worst 28 squares opened
trees on a screen: best O(1), average the few squares that the screen touches, worst all squares
```

## A bad day

![worst O(log s), for a map with a side of s](images/a-bad-day.svg)

*worst O(log s), for a map with a side of s*

The bad day comes when trees stand very close together on a very large map. Here are five trees side by side in one corner. The map is halved, and all five are still in the same quarter. It is halved again, and again. It takes nineteen squares to reach a tree, although there are only five trees. So the worst time does not depend on the number of trees, but on how often the side of the map can be halved.

```text
five trees side by side on a map of 1,048,576 by 1,048,576: 19 squares opened to find one of them
they stay together in the same quarter, so the squares are halved again and again
find, insert, remove: best O(1), average O(log n) with trees all over the map, worst O(log s) for a map with a side of s
```

## The memory it needs

![small squares only where it is crowded](images/the-memory-it-needs.svg)

*small squares only where it is crowded*

And the memory? With trees all over the map, the number of squares grows with the number of trees. When trees stand in tight groups, there are more rows of squares, and so more memory. Each row also needs one waiting call while a function runs, but there are never more than thirty rows. To sum up: a quadtree cuts a map into quarters, but only where it is crowded, and a search leaves out every square that it does not touch. Maps, games and drawing programs all use this idea.

```text
call stack: one call for each row, 19 deep here, and never more than 30
space: average O(n), worst O(n log s), when crowded places need many rows of squares
already in C++: nothing
```

## Everything the demo prints

```text
Which trees are on the screen?
  the map of a park is 16 wide and 16 high, and has ten trees: Oak 2,3, Ash 12,4, Elm 5,13, Fir 10,11, Yew 3,1, Lime 1,2, Pine 6,2, Birch 2,1, Maple 13,14, Beech 5,6
  the screen of a phone shows a part of the map, and has to find the trees on that part
  a list would have to look at every tree each time the map moves, and a big park has thousands

One square, until it is full
  a square has room for four trees, so at first the whole park is one square: [Oak Ash Elm Fir]
  Yew is the fifth, so the square is split into four quarters, and each tree moves to its own
  as (south-west south-east north-west north-east): ([Oak Yew] [Ash] [Elm] [Fir])

Small squares only where it is crowded
  with all ten trees: (([Oak Yew Lime Birch] [Pine] - [Beech]) [Ash] [Elm] [Fir Maple])
  only the south-west was too full, so only the south-west was split again

Zooming in
  zoomed out, there is one number for each quarter: 6, 1, 1, 2
  each square knows how many trees it has, so no tree had to be looked at
  zoomed in on x from 4 to 11 and y from 0 to 7: Pine, Beech, after opening 5 squares of 9
  the crowded corner is not on the screen, so its four trees were never looked at

Two trees are cut down
  without Pine and Lime the south-west has four trees left, and they fit in one square again
  now: ([Oak Yew Birch Beech] [Ash] [Elm] [Fir Maple])

Good days and bad days
  1,000 trees all over a map of 1,024 by 1,024 make 713 squares in 7 rows
  finding one of them by its place: best 5, average 5.6, worst 7 squares opened
  all trees on a screen of 100 by 100: best 8, average 19.9, worst 32 squares opened
  only the number of trees on it: best 8, average 17.7, worst 28 squares opened
  five trees side by side on a map of 1,048,576 by 1,048,576: 19 squares opened to find one of them
  they stay together in the same quarter, so the squares are halved again and again
  find, insert, remove: best O(1), average O(log n) with trees all over the map, worst O(log s) for a map with a side of s
  trees on a screen: best O(1), average the few squares that the screen touches, worst all squares
  call stack: one call for each row, 19 deep here, and never more than 30
  space: average O(n), worst O(n log s), when crowded places need many rows of squares
  already in C++: nothing
```

[Back to the project](../README.md)

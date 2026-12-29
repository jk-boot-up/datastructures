# Indexed Priority Queue, explained

**An airport board: the next flight is always in front, and a delayed flight is found at once and moved.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Where is the delayed flight?

![a heap only knows the first one](images/where-is-the-delayed-flight.svg)

*a heap only knows the first one*

An airport wants to know which flight leaves next. A heap is good at that, because the earliest one is always in front. But then a flight is delayed. Its time has changed, so its place must change too. And here a heap has a problem. It knows who is first, but it cannot say where any other flight is. Among one thousand flights, we would look at five hundred on average.

```text
an airport wants to know which flight leaves next, and a heap has that one always at the front
but then a flight is delayed, and a heap cannot say where that flight is
among 1,000 flights, looking for it takes 500.5 looks on average
```

## Every flight knows its place

![a heap, and a list of places](images/every-flight-knows-its-place.svg)

*a heap, and a list of places*

So we keep a second array beside the heap. It has one entry for each flight, and says at which place of the heap that flight is now. Rome is at place zero, in front. Cairo is at place five, the last one. Whenever a flight moves in the heap, its new place is written down. This is an indexed priority queue.

```text
the heap, row by row: Rome 9:05 / Lima 9:10, Delhi 9:20 / Oslo 9:30, Paris 9:40, Cairo 9:50
a second array has the place of each flight: Oslo 3, Rome 0, Cairo 5, Lima 1, Paris 4, Delhi 2
whenever a flight moves in the heap, its place is written down again
```

## A flight is delayed

![found in one step, and two moves down](images/a-flight-is-delayed.svg)

*found in one step, and two moves down*

Rome was to leave at five past nine, and now it is a quarter to ten. Where is it? The second array says, at place zero. One look, and no search. Rome is later than those below it now, so it sinks, always changing places with the earlier of the two. After two moves, Lima is in front.

```text
Rome is now at 9:45; it is found at place 0 in one step, and sinks: 2 moves
Lima 9:10 / Oslo 9:30, Delhi 9:20 / Rome 9:45, Paris 9:40, Cairo 9:50
```

## A flight is brought forward

![found in one step, and two moves up](images/a-flight-is-brought-forward.svg)

*found in one step, and two moves up*

It also works the other way. Cairo will leave earlier, at nine o'clock. It is found at place five, in the lowest row. Now it is earlier than the ones above, so it climbs, two rows up to the front.

```text
Cairo is now at 9:00; it is found at place 5, and climbs: 2 moves
Cairo 9:00 / Oslo 9:30, Lima 9:10 / Rome 9:45, Paris 9:40, Delhi 9:20
```

## A flight is cancelled

![the last one takes the empty place](images/a-flight-is-cancelled.svg)

*the last one takes the empty place*

Oslo is cancelled. It is at place one, in the middle of the heap. The last flight, Delhi, is put there, as always in a heap. From there it might have to climb, or to sink. Here it is right already. So any flight can be taken out, and not only the first.

```text
Oslo is taken out of place 1, and the last flight in the heap, Delhi, goes there
it would climb or sink from there, but here it is right already: Cairo 9:00 / Delhi 9:20, Lima 9:10 / Rome 9:45, Paris 9:40
```

## One after another they leave

![in the order of the new times](images/one-after-another-they-leave.svg)

*in the order of the new times*

The flights leave, always the earliest one first: Cairo, Lima, Delhi, Paris, and Rome at the end. All changes were respected, and nothing had to be sorted again.

```text
Cairo 9:00, Lima 9:10, Delhi 9:20, Paris 9:40, Rome 9:45
and once more: underflow
```

## Another kind of time

![first the day, then the hour](images/another-kind-of-time.svg)

*first the day, then the hour*

The time can be of any type that has an order. Here it has a day and an hour, and the day counts first. Cairo was to leave first, but is moved to the third day, so now Rome is in front. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
structs with a day and an hour: Cairo was first, and is moved to day 3 at 6
now the first is Rome, on day 1 at 17
```

## What it costs

![O(log n) for every change](images/what-it-costs.svg)

*O(log n) for every change*

What does it cost? One thousand flights each got a new time. That took one move on average, and nine at worst. So a change is O of log n, and in a plain heap it would be O of n, because of the search. Finding a flight, and seeing who is first, are O of one. The price is space: three arrays instead of one, which is still O of n. When a satnav looks for the shortest way, it uses such a queue. Each time it finds a better way to a town, that town moves forward. To sum up: write down where things are, and you never have to look for them.

```text
1,000 flights, and each gets a new time: best 0, average 1.2, worst 9 moves
first, contains and an item's place: O(1); insert: O(1) on average, O(log n) at worst
change, remove_item and remove_first: O(log n) at worst
in a plain heap, a change is O(n), because the flight has to be looked for
space: O(n), three arrays with one place for each flight
a satnav looks for the shortest way like this: a better way to a town changes its place in the queue
already in C: nothing
```

## Everything the demo prints

```text
A board that keeps changing
  an airport wants to know which flight leaves next, and a heap has that one always at the front
  but then a flight is delayed, and a heap cannot say where that flight is
  among 1,000 flights, looking for it takes 500.5 looks on average

Every flight knows its place
  the heap, row by row: Rome 9:05 / Lima 9:10, Delhi 9:20 / Oslo 9:30, Paris 9:40, Cairo 9:50
  a second array has the place of each flight: Oslo 3, Rome 0, Cairo 5, Lima 1, Paris 4, Delhi 2
  whenever a flight moves in the heap, its place is written down again

A flight is delayed
  Rome is now at 9:45; it is found at place 0 in one step, and sinks: 2 moves
  Lima 9:10 / Oslo 9:30, Delhi 9:20 / Rome 9:45, Paris 9:40, Cairo 9:50

A flight is brought forward
  Cairo is now at 9:00; it is found at place 5, and climbs: 2 moves
  Cairo 9:00 / Oslo 9:30, Lima 9:10 / Rome 9:45, Paris 9:40, Delhi 9:20

A flight is cancelled
  Oslo is taken out of place 1, and the last flight in the heap, Delhi, goes there
  it would climb or sink from there, but here it is right already: Cairo 9:00 / Delhi 9:20, Lima 9:10 / Rome 9:45, Paris 9:40

One after another they leave
  Cairo 9:00, Lima 9:10, Delhi 9:20, Paris 9:40, Rome 9:45
  and once more: underflow

Any priority with an order
  structs with a day and an hour: Cairo was first, and is moved to day 3 at 6
  now the first is Rome, on day 1 at 17

Good days and bad days
  1,000 flights, and each gets a new time: best 0, average 1.2, worst 9 moves
  first, contains and an item's place: O(1); insert: O(1) on average, O(log n) at worst
  change, remove_item and remove_first: O(log n) at worst
  in a plain heap, a change is O(n), because the flight has to be looked for
  space: O(n), three arrays with one place for each flight
  a satnav looks for the shortest way like this: a better way to a town changes its place in the queue
  already in C: nothing
```

[Back to the project](../README.md)

# Dynamic Array, explained

**A playlist that never says it is full: when the array has no room left, everything moves to one twice as long.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## How long should it be?

![too short, or far too long](images/how-long-should-it-be.svg)

*too short, or far too long*

A music player keeps a playlist in an array. But an array has a fixed length, and nobody knows how many songs will be added. With four places, the fifth song has nowhere to go. With ten thousand places, nearly all of them stay empty. We want an array that grows when it has to.

```text
a plain array of 4 songs is full after 4, and the fifth has nowhere to go
room for 10,000 songs would nearly always be empty
```

## Size and capacity

![four songs, and the array is full](images/size-and-capacity.svg)

*four songs, and the array is full*

A dynamic array has a plain array inside, and remembers two numbers. The size is how many songs there are. The capacity is how many would fit. The new playlist has a capacity of four. The first four each song with its length go straight into the next free place, one step for each.

```text
a new playlist: size 0, capacity 4
four songs: [Sunrise (3:00), Rainfall (3:35), Midnight (4:02), Harbour (3:19)]
size 4, capacity 4: full
```

## Twice the room

![four songs copied, one written](images/twice-the-room.svg)

*four songs copied, one written*

Now comes the fifth song, and there is no room. So a new array is made, twice as long, with eight places. The four songs are copied over one by one, the fifth is written behind them, and the old array is given back. That was five steps instead of one.

```text
appending Lanterns: a new array of 8, 4 songs copied, 1 written
```

## Why twice as long?

![room for two more](images/why-twice-as-long.svg)

*room for two more*

The next song is easy again: there is room, and nothing is copied. Why twice as long, and not just one place longer? With one more place, every single song would mean copying the whole list again. By doubling, each copy buys as many free places as there were songs. The longer the list, the rarer the copying.

```text
appending Fireflies: capacity still 8, so nothing is copied
```

## Moving a song to the front

![five songs move to make room](images/moving-a-song-to-the-front.svg)

*five songs move to make room*

Everything else works as in any array. To find Harbour, we look at one song after another, four in all. To move it to the front, it is taken out, and two songs close the gap. Then five songs make room at the front. Reading a song by its number is still one single step.

```text
linear_search for Harbour: index 3, 4 comparisons
delete_at 3: 2 shifts left
insert_at 0: 5 shifts right
[Harbour (3:19), Sunrise (3:00), Rainfall (3:35), Midnight (4:02), Lanterns (3:21), Fireflies (3:08)]
```

## Giving room back

![a quarter full: half as long](images/giving-room-back.svg)

*a quarter full: half as long*

When songs are taken off, the array should not stay long for ever. When only a quarter of it is used, it is made half as long. Why not already at one half? Because then one song more and one song less could mean copying every time. And from an empty playlist, nothing can be taken: the program says so.

```text
down to 2 songs in 8 places: only a quarter full, so the array halves to 4
delete_at_end on an empty playlist: underflow
```

## Songs, numbers, anything

![written once, used for any type](images/songs-numbers-anything.svg)

*written once, used for any type*

The array does not care what it holds. Here it keeps whole songs, and in the next moment plain numbers, the lengths in seconds. The growing and the copying are the same. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
the same array for lengths in seconds: [180, 215, 242]
a song is 20 bytes and a length 4: the size is all the array knows about its elements
```

## One call for each song

![one waiting call for each song](images/one-call-for-each-song.svg)

*one waiting call for each song*

Here the copying is written without a loop: copy one song, and then let the function call itself for the rest. For a playlist that is fine. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped. A loop needs only one variable, so long lists are copied with loops.

```text
copying one song per call works for a playlist; for 1,000,000 songs the call stack overflowed and the operating system stopped the process
each waiting call keeps a frame, so copying n songs needs O(n) of call stack; a loop needs none
```

## Adding a song

![O(1), spread over many songs](images/adding-a-song.svg)

*O(1), spread over many songs*

What does it cost to add a song? The demo adds one thousand and twenty five. Nearly always it is one step. At worst it is one thousand and twenty five, when everything is copied. But that is so rare that the average is only three steps. So adding at the end is called O of one, amortised: a single one may be slow, but spread over all of them, each one is cheap.

```text
append, 1,025 times: best 1, average 3.0, worst 1025 copies and writes
the worst one doubled the array; doubling is so rare that the average stays small: O(1) amortised
```

## Searching, and space

![space O(n), at most about twice the songs](images/searching-and-space.svg)

*space O(n), at most about twice the songs*

Searching looks at one song at best, at half of them on average, and at all of them at worst: O of n. Adding or taking out at the front moves every song, and at the end none. For space, the array may have twice as many places as songs, just after it has grown. The copying function also needs one waiting call for each song. To sum up: a dynamic array is an ordinary array that moves to a longer one before it is too late. Every programming language has one, and it is the list that you will use most.

```text
search: best 1, average 513.0, worst 1025 comparisons
insert or delete at the beginning: every song shifts, O(n); at the end: none
space: O(n), with 1025 songs in 2048 places just after doubling: the most waste there is while growing
already in C: only the parts; malloc and realloc make room, and the rest is written by hand
```

## Everything the demo prints

```text
A playlist with a fixed length
  a plain array of 4 songs is full after 4, and the fifth has nowhere to go
  room for 10,000 songs would nearly always be empty

Songs are added
  a new playlist: size 0, capacity 4
  four songs: [Sunrise (3:00), Rainfall (3:35), Midnight (4:02), Harbour (3:19)]
  size 4, capacity 4: full

The fifth song
  appending Lanterns: a new array of 8, 4 songs copied, 1 written
  appending Fireflies: capacity still 8, so nothing is copied

Finding and moving songs
  linear_search for Harbour: index 3, 4 comparisons
  delete_at 3: 2 shifts left
  insert_at 0: 5 shifts right
  [Harbour (3:19), Sunrise (3:00), Rainfall (3:35), Midnight (4:02), Lanterns (3:21), Fireflies (3:08)]

Songs are taken off
  down to 2 songs in 8 places: only a quarter full, so the array halves to 4
  delete_at_end on an empty playlist: underflow

One dynamic array, any type
  the same array for lengths in seconds: [180, 215, 242]
  a song is 20 bytes and a length 4: the size is all the array knows about its elements

How deep the calls go
  copying one song per call works for a playlist; for 1,000,000 songs the call stack overflowed and the operating system stopped the process
  each waiting call keeps a frame, so copying n songs needs O(n) of call stack; a loop needs none

Good days and bad days
  append, 1,025 times: best 1, average 3.0, worst 1025 copies and writes
  the worst one doubled the array; doubling is so rare that the average stays small: O(1) amortised
  search: best 1, average 513.0, worst 1025 comparisons
  insert or delete at the beginning: every song shifts, O(n); at the end: none
  space: O(n), with 1025 songs in 2048 places just after doubling: the most waste there is while growing
  already in C: only the parts; malloc and realloc make room, and the rest is written by hand
```

[Back to the project](../README.md)

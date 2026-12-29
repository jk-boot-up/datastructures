# Circular Buffer, explained

**A dash camera keeps only the newest clips: when the memory card is full, the oldest clip is written over.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Too many clips

![every clip would move, every time](images/too-many-clips.svg)

*every clip would move, every time*

A camera in a car records one short clip after another. Nearly all of them are never watched, but after a bump, the last few matter very much. So only the newest clips should be kept. If they stand in an array in order, each new clip means moving all the others one place. That is hundreds of thousands of moves in an hour, for nothing.

```text
one clip a second is 3600 clips an hour, and nearly all are never watched
keeping only the last 60 by shifting an array: 3600 x 59 = 212400 shifts an hour
```

## The end meets the beginning

![after the last place comes place 0](images/the-end-meets-the-beginning.svg)

*after the last place comes place 0*

Here is a better way. The array has five places, and all are taken. Where does the next clip go? Think of the array as a ring, where place zero comes after the last place. The computer divides by five and takes the remainder. Zero plus five, divided by five, leaves zero. So the next clip goes to place zero, where the oldest clip lies.

```text
five clips in five places: | 8:01@41 | 8:02@42 | 8:03@43 | 8:04@44 | 8:05@45 |
head = 0 (the oldest), and the next write goes to (0 + 5) % 5 = 0
```

## The oldest makes room

![one write, and nothing moves](images/the-oldest-makes-room.svg)

*one write, and nothing moves*

Two more clips are recorded. The first one replaces the oldest clip, and the next one replaces the second oldest. Each is one write, and nothing moves. In memory, the clips now look mixed up. But the buffer remembers where the oldest one is, and from there it reads them in the right order, round the ring.

```text
writing 8:06@46 replaces 8:01@41: 1 write, 0 shifts
writing 8:07@47 replaces 8:02@42: 1 write, 0 shifts
in memory: | 8:06@46 | 8:07@47 | 8:03@43 | 8:04@44 | 8:05@45 |
in order:  [8:03@43, 8:04@44, 8:05@45, 8:06@46, 8:07@47], starting at head = 2
```

## What happened just before?

![any clip is found by calculation](images/what-happened-just-before.svg)

*any clip is found by calculation*

There was a bump. What happened just before it? We want the newest clip. In time order that is number four. The oldest is at place two. Two plus four is six, and divided by five that leaves one. At place one lies the clip of seven minutes past eight. One small calculation, and no search.

```text
what happened just before? get 4 gives 8:07@47
and first? get 0 gives 8:03@43, at index (2 + 0) % 5
```

## Saving the clips

![read from the oldest to the newest](images/saving-the-clips.svg)

*read from the oldest to the newest*

At home the clips are saved, the oldest first. Each read takes one clip and moves the start one place on, past the end and round to the beginning again. After five, the buffer is empty, and one more read is refused.

```text
reading takes the oldest first: 8:03@43 8:04@44 8:05@45 8:06@46 8:07@47
reading again: underflow
```

## Clips, speeds, anything

![the last three speeds](images/clips-speeds-anything.svg)

*the last three speeds*

The ring does not care what lies in it. The same buffer can keep the last three speeds of the car, which are plain numbers. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
elem_size 12 for clips, 4 for speeds; the last three speeds: [50, 51, 52]
the buffer copies elem_size bytes and never knows what they mean
```

## What it costs

![O(1), and the space never grows](images/what-it-costs.svg)

*O(1), and the space never grows*

What does it cost? Writing, reading and looking at any clip take one step, in the best, the average and the worst case: O of one. And the space never grows, however long the camera runs. It is only the places it began with. To sum up: a circular buffer keeps the newest things and forgets the oldest, without moving anything. Sound cards, cameras and log files all use it.

```text
write, read and get: 1 step in the best, average and worst case, empty or full
space: the places it began with, O(capacity), however much is written
already in C: nothing in the standard library, though many C programs contain one
```

## Everything the demo prints

```text
A memory card that fills up
  one clip a second is 3600 clips an hour, and nearly all are never watched
  keeping only the last 60 by shifting an array: 3600 x 59 = 212400 shifts an hour

Joining the end to the beginning
  five clips in five places: | 8:01@41 | 8:02@42 | 8:03@43 | 8:04@44 | 8:05@45 |
  head = 0 (the oldest), and the next write goes to (0 + 5) % 5 = 0

One more clip than there is room for
  writing 8:06@46 replaces 8:01@41: 1 write, 0 shifts
  writing 8:07@47 replaces 8:02@42: 1 write, 0 shifts
  in memory: | 8:06@46 | 8:07@47 | 8:03@43 | 8:04@44 | 8:05@45 |
  in order:  [8:03@43, 8:04@44, 8:05@45, 8:06@46, 8:07@47], starting at head = 2

A bump in the road
  what happened just before? get 4 gives 8:07@47
  and first? get 0 gives 8:03@43, at index (2 + 0) % 5

Saving the clips
  reading takes the oldest first: 8:03@43 8:04@44 8:05@45 8:06@46 8:07@47
  reading again: underflow

One buffer, any type
  elem_size 12 for clips, 4 for speeds; the last three speeds: [50, 51, 52]
  the buffer copies elem_size bytes and never knows what they mean

Good days and bad days
  write, read and get: 1 step in the best, average and worst case, empty or full
  space: the places it began with, O(capacity), however much is written
  already in C: nothing in the standard library, though many C programs contain one
```

[Back to the project](../README.md)

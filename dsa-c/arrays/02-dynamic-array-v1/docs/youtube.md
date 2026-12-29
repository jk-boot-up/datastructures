# YouTube — Dynamic Array

Everything needed to publish `video/dynamic-array-v1-explained.mp4`. Copy the fields straight out of this file.

Chapter timings come from the video's `.srt`; they are regenerated whenever the video is rebuilt.

## Title

```
Dynamic Array in C - How a Growable Array Works, and What realloc Does
```

70 characters (YouTube shows about 60 before cutting a title off in search).

## Description

The first two lines are what a viewer sees above the fold, so they carry the hook rather than the boilerplate.

```
Dynamic Array in C, explained with a music playlist that grows as songs are added. We start with a fixed array of four songs and see a fifth song fail, then count what growing one place at a time would cost: 499,494 copies for 1,000 songs. Then we build the fix by hand: an array with spare capacity, and when it is full, a new array twice as big with every song copied across. We count the real steps, 1,020 copies for 1,000 songs, about one per song, then insert_at and delete_at in the middle, find that a spare place is not an element, and see the capacity halve when deletions leave it a quarter full. We finish with the bill: up to half the places unused, and one slow append now and then.

CHAPTERS
00:00 Introduction
00:49 The Everyday Idea
01:22 Two Numbers To Keep Apart
01:47 How long should it be?
02:12 Size and capacity
02:36 Twice the room
02:59 Why twice as long?
03:27 Moving a song to the front
03:52 Giving room back
04:18 Adding a song
04:51 Searching, and space
05:27 Time and Space Complexity
06:03 Common Mistakes
06:33 When To Use It
07:07 Thanks for Watching

SOURCE CODE, WRITTEN NOTES AND AN INTERACTIVE ANIMATION
https://github.com/jk-boot-up/datastructures/tree/main/dsa-c/arrays/02-dynamic-array-v1

WHAT YOU NEED FIRST
C basics: variables, loops, functions, structs and pointers. No data-structures knowledge is assumed; START-HERE.md in the repository explains memory, pointers and counting steps.
```

## Chapters

YouTube shows these as chapters because there are at least three and the first is at `00:00`.

```
00:00 Introduction
00:49 The Everyday Idea
01:22 Two Numbers To Keep Apart
01:47 How long should it be?
02:12 Size and capacity
02:36 Twice the room
02:59 Why twice as long?
03:27 Moving a song to the front
03:52 Giving room back
04:18 Adding a song
04:51 Searching, and space
05:27 Time and Space Complexity
06:03 Common Mistakes
06:33 When To Use It
07:07 Thanks for Watching
```

## Tags

```
dynamic array, arraylist, resizable array, amortized, capacity vs size, data structures, c data structures, c programming, c17, algorithms, computer science, programming tutorial, beginner, big o
```

195 characters, under YouTube's 500 limit.

## Thumbnail

![Thumbnail](thumbnail.png)

Upload `docs/thumbnail.png` (1280×720) under **Details → Thumbnail → Upload file**. It is made for the small size YouTube shows in search: the name, one line of promise and one piece of code.

## Upload checklist

- [ ] Upload `video/dynamic-array-v1-explained.mp4` (1080p, H.264, 30 fps, AAC 48 kHz)
- [ ] Set the video language to **English**, then add subtitles: *Upload file → With timing* → `video/dynamic-array-v1-explained.srt`
- [ ] Upload `docs/thumbnail.png` as the thumbnail
- [ ] Paste the title, description and tags from above
- [ ] Add to the **Data Structures in C** playlist
- [ ] Wait for 1080p processing before sharing the link

## Runtime

07:47.

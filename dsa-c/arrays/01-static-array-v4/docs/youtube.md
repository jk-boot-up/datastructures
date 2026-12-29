# YouTube — Static Array (Generic, Recursive)

Everything needed to publish `video/static-array-v4-explained.mp4`. Copy the fields straight out of this file.

Chapter timings come from the video's `.srt`; they are regenerated whenever the video is rebuilt.

## Title

```
Generic Recursive Static Array in C - void *, Comparison Functions and the Call Stack
```

85 characters (YouTube shows about 60 before cutting a title off in search).

## Description

The first two lines are what a viewer sees above the fold, so they carry the hook rather than the boilerplate.

```
Generic Recursive Static Array in C, explained with one week held as day names, ints and Reading structs by the same code. We trace a recursive linear search for "Thu" call by call, each call asking the comparison function and passing the rest of the array to the next call, until the match at depth 4. We traverse all three element types at depth 7, binary search the sorted day names in 3 comparisons and 3 calls, and find the hottest reading with a comparison on the way back up the call stack. We insert, delete and reverse recursively, moving whole elements with memcpy, and finish at the limit: binary search on a million ints goes only 20 calls deep, while linear search overflows the call stack and the child process running it is stopped.

CHAPTERS
00:00 Introduction
00:50 The Everyday Idea
01:24 The Words
01:53 Two arrays that must agree
02:17 One array of whole readings
02:56 The hottest day
03:21 One after another
03:42 Half of it at a time
04:13 Making room
04:36 Closing a gap
04:53 No room left
05:17 A million readings
05:55 Reading and searching
06:29 Adding, taking out, and space
07:05 Time and Space Complexity
07:35 The Four Static Arrays
08:06 Common Mistakes
08:27 Thanks for Watching

SOURCE CODE, WRITTEN NOTES AND AN INTERACTIVE ANIMATION
https://github.com/jk-boot-up/datastructures/tree/main/dsa-c/arrays/01-static-array-v4

WHAT YOU NEED FIRST
C basics: variables, loops, functions, structs and pointers. No data-structures knowledge is assumed; START-HERE.md in the repository explains memory, pointers and counting steps.
```

## Chapters

YouTube shows these as chapters because there are at least three and the first is at `00:00`.

```
00:00 Introduction
00:50 The Everyday Idea
01:24 The Words
01:53 Two arrays that must agree
02:17 One array of whole readings
02:56 The hottest day
03:21 One after another
03:42 Half of it at a time
04:13 Making room
04:36 Closing a gap
04:53 No room left
05:17 A million readings
05:55 Reading and searching
06:29 Adding, taking out, and space
07:05 Time and Space Complexity
07:35 The Four Static Arrays
08:06 Common Mistakes
08:27 Thanks for Watching
```

## Tags

```
recursion in c, generic array in c, void pointer, function pointer, call stack, stack overflow, data structures, c data structures, c programming, c17, algorithms, computer science, programming tutorial, beginner, big o
```

219 characters, under YouTube's 500 limit.

## Thumbnail

![Thumbnail](thumbnail.png)

Upload `docs/thumbnail.png` (1280×720) under **Details → Thumbnail → Upload file**. It is made for the small size YouTube shows in search: the name, one line of promise and one piece of code.

## Upload checklist

- [ ] Upload `video/static-array-v4-explained.mp4` (1080p, H.264, 30 fps, AAC 48 kHz)
- [ ] Set the video language to **English**, then add subtitles: *Upload file → With timing* → `video/static-array-v4-explained.srt`
- [ ] Upload `docs/thumbnail.png` as the thumbnail
- [ ] Paste the title, description and tags from above
- [ ] Add to the **Data Structures in C** playlist
- [ ] Wait for 1080p processing before sharing the link

## Runtime

09:12.

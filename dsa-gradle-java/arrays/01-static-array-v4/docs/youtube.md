# YouTube — Static Array (Generic, Recursive)

Everything needed to publish `video/static-array-v4-explained.mp4`. Copy the fields straight out of this file.

Chapter timings come from the video's `.srt`; they are regenerated whenever the video is rebuilt.

## Title

```
Generic Recursive Static Array in Java - equals, compareTo and the Call Stack
```

77 characters (YouTube shows about 60 before cutting a title off in search).

## Description

The first two lines are what a viewer sees above the fold, so they carry the hook rather than the boilerplate.

```
Generic Recursive Static Array in Java, explained with one week held as String day names, Integer temperatures and Reading records by the same class. We trace a recursive linear search for "Thu" call by call, each call asking equals and passing the rest of the array to the next call, until the match at depth 4. We traverse all three element types at depth 7, find a separately made "Fri" that == would miss, binary search the sorted day names with compareTo in 3 calls, and find the hottest reading with compareTo on the way back up the call stack. We insert, delete and reverse recursively, clearing the freed place for the garbage collector, and finish at the limit: binary search on a million Integers goes only 20 calls deep, while linear search throws a real StackOverflowError.

CHAPTERS
00:00 Introduction
00:48 The Everyday Idea
01:26 The Words
01:59 Two arrays that must agree
02:23 One array of whole readings
02:47 The hottest day
03:12 One after another
03:33 Half of it at a time
04:04 Making room
04:26 Closing a gap
04:44 No room left
05:08 A million readings
05:46 Reading and searching
06:20 Adding, taking out, and space
06:56 Time and Space Complexity
07:27 The Four Static Arrays
07:55 Common Mistakes
08:19 Thanks for Watching

SOURCE CODE, WRITTEN NOTES AND AN INTERACTIVE ANIMATION
https://github.com/jk-boot-up/datastructures/tree/main/dsa-gradle-java/arrays/01-static-array-v4

WHAT YOU NEED FIRST
Java basics: variables, loops, classes and methods. No data-structures knowledge is assumed; START-HERE.md in the repository explains memory, references and counting steps.
```

## Chapters

YouTube shows these as chapters because there are at least three and the first is at `00:00`.

```
00:00 Introduction
00:48 The Everyday Idea
01:26 The Words
01:59 Two arrays that must agree
02:23 One array of whole readings
02:47 The hottest day
03:12 One after another
03:33 Half of it at a time
04:04 Making room
04:26 Closing a gap
04:44 No room left
05:08 A million readings
05:46 Reading and searching
06:20 Adding, taking out, and space
06:56 Time and Space Complexity
07:27 The Four Static Arrays
07:55 Common Mistakes
08:19 Thanks for Watching
```

## Tags

```
java generics, recursion, recursive binary search, comparable, call stack, static array, data structures, java data structures, java, algorithms, computer science, programming tutorial, beginner, big o
```

201 characters, under YouTube's 500 limit.

## Thumbnail

![Thumbnail](thumbnail.png)

Upload `docs/thumbnail.png` (1280×720) under **Details → Thumbnail → Upload file**. It is made for the small size YouTube shows in search: the name, one line of promise and one piece of code.

## Upload checklist

- [ ] Upload `video/static-array-v4-explained.mp4` (1080p, H.264, 30 fps, AAC 48 kHz)
- [ ] Set the video language to **English**, then add subtitles: *Upload file → With timing* → `video/static-array-v4-explained.srt`
- [ ] Upload `docs/thumbnail.png` as the thumbnail
- [ ] Paste the title, description and tags from above
- [ ] Add to the **Data Structures in Java** playlist
- [ ] Wait for 1080p processing before sharing the link

## Runtime

09:05.

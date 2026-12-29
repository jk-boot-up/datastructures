# YouTube — Dynamic Array (Recursive)

Everything needed to publish `video/dynamic-array-v2-explained.mp4`. Copy the fields straight out of this file.

Chapter timings come from the video's `.srt`; they are regenerated whenever the video is rebuilt.

## Title

```
Dynamic Array in C, Recursively - Recursive Resize and the Call Stack
```

69 characters (YouTube shows about 60 before cutting a title off in search).

## Description

The first two lines are what a viewer sees above the fold, so they carry the hook rather than the boilerplate.

```
Dynamic Array in C, written recursively, explained with a music playlist that grows one song at a time. We trace a recursive resize call by call: copy_from(0) copies Blue Sky and calls copy_from(1), down to the base case copy_from(4), four copies at depth 4. We grow the playlist to 9 songs with 2 resizes and 12 copies, traverse it at depth 9, insert at the front with 9 recursive shifts, delete from the middle with 4, and search recursively. We shrink to fit with 9 copies at depth 9 and see the capacity halve when deletions leave it a quarter full. We finish at the limit: appending a million songs overflows the call stack inside a resize, and the child process running it is stopped, because a recursive copy needs one frame per element. The loop version is in the Dynamic Array project.

CHAPTERS
00:00 Introduction
00:47 The Everyday Idea
01:25 The Words
01:53 How long should it be?
02:17 Size and capacity
02:42 Twice the room
03:04 Why twice as long?
03:32 Moving a song to the front
03:57 Giving room back
04:24 One call for each song
04:56 Adding a song
05:29 Searching, and space
06:11 Time and Space Complexity
06:41 Recursive or Loop?
07:01 Common Mistakes
07:26 Thanks for Watching

SOURCE CODE, WRITTEN NOTES AND AN INTERACTIVE ANIMATION
https://github.com/jk-boot-up/datastructures/tree/main/dsa-c/arrays/02-dynamic-array-v2

WHAT YOU NEED FIRST
C basics: variables, loops, functions, structs and pointers. No data-structures knowledge is assumed; START-HERE.md in the repository explains memory, pointers and counting steps.
```

## Chapters

YouTube shows these as chapters because there are at least three and the first is at `00:00`.

```
00:00 Introduction
00:47 The Everyday Idea
01:25 The Words
01:53 How long should it be?
02:17 Size and capacity
02:42 Twice the room
03:04 Why twice as long?
03:32 Moving a song to the front
03:57 Giving room back
04:24 One call for each song
04:56 Adding a song
05:29 Searching, and space
06:11 Time and Space Complexity
06:41 Recursive or Loop?
07:01 Common Mistakes
07:26 Thanks for Watching
```

## Tags

```
dynamic array, recursion, resize, call stack, stack overflow, amortized, data structures, c data structures, c programming, c17, algorithms, computer science, programming tutorial, beginner, big o
```

196 characters, under YouTube's 500 limit.

## Thumbnail

![Thumbnail](thumbnail.png)

Upload `docs/thumbnail.png` (1280×720) under **Details → Thumbnail → Upload file**. It is made for the small size YouTube shows in search: the name, one line of promise and one piece of code.

## Upload checklist

- [ ] Upload `video/dynamic-array-v2-explained.mp4` (1080p, H.264, 30 fps, AAC 48 kHz)
- [ ] Set the video language to **English**, then add subtitles: *Upload file → With timing* → `video/dynamic-array-v2-explained.srt`
- [ ] Upload `docs/thumbnail.png` as the thumbnail
- [ ] Paste the title, description and tags from above
- [ ] Add to the **Data Structures in C** playlist
- [ ] Wait for 1080p processing before sharing the link

## Runtime

08:12.

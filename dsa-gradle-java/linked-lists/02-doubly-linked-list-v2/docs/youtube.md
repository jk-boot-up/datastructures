# YouTube — Doubly Linked List (Recursive)

Everything needed to publish `video/doubly-linked-list-v2-explained.mp4`. Copy the fields straight out of this file.

Chapter timings come from the video's `.srt`; they are regenerated whenever the video is rebuilt.

## Title

```
Doubly Linked List in Java, Recursively - Both Directions and Reverse
```

69 characters (YouTube shows about 60 before cutting a title off in search).

## Description

The first two lines are what a viewer sees above the fold, so they carry the hook rather than the boilerplate.

```
Doubly Linked List in Java, written recursively, explained with a photo viewer. We trace a recursive display backward from the tail, following prev pointers five calls deep, and see display forward use the same recursion on next. We insert and delete at both ends with no recursion at all, then find nodes recursively and link or unlink them in O(1): insertAtPosition finds the node before it two calls deep and sets four pointers, deleteByKey finds cake three calls deep and changes two. We reverse the list by swapping each node's prev and next and recursing on the old next. We finish at the limit: counting a million photos recursively throws a real StackOverflowError.

CHAPTERS
00:00 Introduction
00:44 The Everyday Idea
01:11 The Words
01:30 Only forwards
01:54 A pointer each way
02:19 The bad photo goes
02:36 Taking the last one
02:52 Photos added anywhere
03:14 Newest first
03:33 The last photo
03:54 How deep the calls go
04:22 Fast at both ends
04:37 Slow to search
05:14 Time and Space Complexity
05:43 Recursive or Loop?
05:59 Common Mistakes
06:20 Thanks for Watching

SOURCE CODE, WRITTEN NOTES AND AN INTERACTIVE ANIMATION
https://github.com/jk-boot-up/datastructures/tree/main/dsa-gradle-java/linked-lists/02-doubly-linked-list-v2

WHAT YOU NEED FIRST
Java basics: variables, loops, classes and methods. No data-structures knowledge is assumed; START-HERE.md in the repository explains memory, references and counting steps.
```

## Chapters

YouTube shows these as chapters because there are at least three and the first is at `00:00`.

```
00:00 Introduction
00:44 The Everyday Idea
01:11 The Words
01:30 Only forwards
01:54 A pointer each way
02:19 The bad photo goes
02:36 Taking the last one
02:52 Photos added anywhere
03:14 Newest first
03:33 The last photo
03:54 How deep the calls go
04:22 Fast at both ends
04:37 Slow to search
05:14 Time and Space Complexity
05:43 Recursive or Loop?
05:59 Common Mistakes
06:20 Thanks for Watching
```

## Tags

```
doubly linked list, recursion, recursive linked list, reverse doubly linked list, call stack, stack overflow, data structures, java data structures, java, algorithms, computer science, programming tutorial, beginner, big o
```

222 characters, under YouTube's 500 limit.

## Thumbnail

![Thumbnail](thumbnail.png)

Upload `docs/thumbnail.png` (1280×720) under **Details → Thumbnail → Upload file**. It is made for the small size YouTube shows in search: the name, one line of promise and one piece of code.

## Upload checklist

- [ ] Upload `video/doubly-linked-list-v2-explained.mp4` (1080p, H.264, 30 fps, AAC 48 kHz)
- [ ] Set the video language to **English**, then add subtitles: *Upload file → With timing* → `video/doubly-linked-list-v2-explained.srt`
- [ ] Upload `docs/thumbnail.png` as the thumbnail
- [ ] Paste the title, description and tags from above
- [ ] Add to the **Data Structures in Java** playlist
- [ ] Wait for 1080p processing before sharing the link

## Runtime

07:03.

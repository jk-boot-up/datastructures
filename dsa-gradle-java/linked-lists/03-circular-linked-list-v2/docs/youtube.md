# YouTube — Circular Linked List (Recursive)

Everything needed to publish `video/circular-linked-list-v2-explained.mp4`. Copy the fields straight out of this file.

Chapter timings come from the video's `.srt`; they are regenerated whenever the video is rebuilt.

## Title

```
Circular Linked List in Java, Recursively - Base Case, Laps and Josephus
```

72 characters (YouTube shows about 60 before cutting a title off in search).

## Description

The first two lines are what a viewer sees above the fold, so they carry the hook rather than the boilerplate.

```
Circular Linked List in Java, written recursively, explained with players taking turns round a board game. We trace count(Ann) = 1 + count(Ben) round the table and see why the base case must be reaching last, the end of one lap: a recursion waiting for null would never stop. We display one lap recursively, insert at both ends with no recursion, and find nodes recursively before linking them in O(1): search, insertAtPosition, deleteByKey and deleteAtEnd, each with its depth. Then we solve the counting-out game without the list, by the recursive Josephus formula J(n) = (J(n - 1) + k) mod n, and finish at the limit: counting a million players recursively throws a real StackOverflowError.

CHAPTERS
00:00 Introduction
00:43 The Everyday Idea
01:11 The Words
01:31 After the last player
01:53 Joining the two ends
02:18 Taking turns
02:36 Eve joins
02:59 Fay joins, and Ann leaves
03:19 Every third one is out
03:56 Where does it stop?
04:28 What is quick
04:50 What is slow
05:22 Time and Space Complexity
05:44 Recursive or Loop?
06:00 Common Mistakes
06:20 Thanks for Watching

SOURCE CODE, WRITTEN NOTES AND AN INTERACTIVE ANIMATION
https://github.com/jk-boot-up/datastructures/tree/main/dsa-gradle-java/linked-lists/03-circular-linked-list-v2

WHAT YOU NEED FIRST
Java basics: variables, loops, classes and methods. No data-structures knowledge is assumed; START-HERE.md in the repository explains memory, references and counting steps.
```

## Chapters

YouTube shows these as chapters because there are at least three and the first is at `00:00`.

```
00:00 Introduction
00:43 The Everyday Idea
01:11 The Words
01:31 After the last player
01:53 Joining the two ends
02:18 Taking turns
02:36 Eve joins
02:59 Fay joins, and Ann leaves
03:19 Every third one is out
03:56 Where does it stop?
04:28 What is quick
04:50 What is slow
05:22 Time and Space Complexity
05:44 Recursive or Loop?
06:00 Common Mistakes
06:20 Thanks for Watching
```

## Tags

```
circular linked list, recursion, josephus problem, base case, call stack, stack overflow, data structures, java data structures, java, algorithms, computer science, programming tutorial, beginner, big o
```

202 characters, under YouTube's 500 limit.

## Thumbnail

![Thumbnail](thumbnail.png)

Upload `docs/thumbnail.png` (1280×720) under **Details → Thumbnail → Upload file**. It is made for the small size YouTube shows in search: the name, one line of promise and one piece of code.

## Upload checklist

- [ ] Upload `video/circular-linked-list-v2-explained.mp4` (1080p, H.264, 30 fps, AAC 48 kHz)
- [ ] Set the video language to **English**, then add subtitles: *Upload file → With timing* → `video/circular-linked-list-v2-explained.srt`
- [ ] Upload `docs/thumbnail.png` as the thumbnail
- [ ] Paste the title, description and tags from above
- [ ] Add to the **Data Structures in Java** playlist
- [ ] Wait for 1080p processing before sharing the link

## Runtime

06:59.

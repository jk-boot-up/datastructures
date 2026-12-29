# YouTube — Circular Linked List

Everything needed to publish `video/circular-linked-list-v1-explained.mp4`. Copy the fields straight out of this file.

Chapter timings come from the video's `.srt`; they are regenerated whenever the video is rebuilt.

## Title

```
Circular Linked List in Java - Insertion, Deletion and the Counting-Out Game
```

76 characters (YouTube shows about 60 before cutting a title off in search).

## Description

The first two lines are what a viewer sees above the fold, so they carry the hook rather than the boilerplate.

```
Circular Linked List in Java, explained with players taking turns round a board game. We start with the players in a straight line, where the turn falls off the end after the last player and a special case sends it back to the first. Then we join the ends by hand, as a C textbook does: the last node points back at the first, and the list keeps a single pointer, last, so the first node is last.next and both ends are one step away. We count the real cost of every textbook operation: turns with no special case, insertAtBeginning and insertAtEnd in O(1), insertAtPosition, deleteAtBeginning in one pointer change, deleteAtEnd walking round to the node before last, and deleteByKey. Then a loop waiting for null walks a thousand steps and never finds one, and a do-while traversal stops where it started. We finish with the counting-out game, every third player out until one is left.

CHAPTERS
00:00 Introduction
00:47 The Everyday Idea
01:16 The Words
01:37 After the last player
01:59 Joining the two ends
02:25 Taking turns
02:42 Eve joins
03:05 Fay joins, and Ann leaves
03:25 Every third one is out
03:52 What is quick
04:15 What is slow
04:41 Time and Space Complexity
05:08 Compared With Related Structures
05:32 Common Mistakes
05:53 Thanks for Watching

SOURCE CODE, WRITTEN NOTES AND AN INTERACTIVE ANIMATION
https://github.com/jk-boot-up/datastructures/tree/main/dsa-gradle-java/linked-lists/03-circular-linked-list-v1

WHAT YOU NEED FIRST
Java basics: variables, loops, classes and methods. No data-structures knowledge is assumed; START-HERE.md in the repository explains memory, references and counting steps.
```

## Chapters

YouTube shows these as chapters because there are at least three and the first is at `00:00`.

```
00:00 Introduction
00:47 The Everyday Idea
01:16 The Words
01:37 After the last player
01:59 Joining the two ends
02:25 Taking turns
02:42 Eve joins
03:05 Fay joins, and Ann leaves
03:25 Every third one is out
03:52 What is quick
04:15 What is slow
04:41 Time and Space Complexity
05:08 Compared With Related Structures
05:32 Common Mistakes
05:53 Thanks for Watching
```

## Tags

```
circular linked list, linked list java, round robin, josephus problem, circular list buffer, data structures, java data structures, java, algorithms, computer science, programming tutorial, beginner, big o
```

205 characters, under YouTube's 500 limit.

## Thumbnail

![Thumbnail](thumbnail.png)

Upload `docs/thumbnail.png` (1280×720) under **Details → Thumbnail → Upload file**. It is made for the small size YouTube shows in search: the name, one line of promise and one piece of code.

## Upload checklist

- [ ] Upload `video/circular-linked-list-v1-explained.mp4` (1080p, H.264, 30 fps, AAC 48 kHz)
- [ ] Set the video language to **English**, then add subtitles: *Upload file → With timing* → `video/circular-linked-list-v1-explained.srt`
- [ ] Upload `docs/thumbnail.png` as the thumbnail
- [ ] Paste the title, description and tags from above
- [ ] Add to the **Data Structures in Java** playlist
- [ ] Wait for 1080p processing before sharing the link

## Runtime

06:37.

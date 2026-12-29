# YouTube — Dynamic Array (Generic)

Everything needed to publish `video/dynamic-array-v3-explained.mp4`. Copy the fields straight out of this file.

Chapter timings come from the video's `.srt`; they are regenerated whenever the video is rebuilt.

## Title

```
Generic Dynamic Array in Java - Build Your Own ArrayList<E>
```

59 characters (YouTube shows about 60 before cutting a title off in search).

## Description

The first two lines are what a viewer sees above the fold, so they carry the hook rather than the boilerplate.

```
Generic Dynamic Array in Java, explained with a music playlist of Song records, beside the same class holding titles and play counts. We see why the array inside is created as (T[]) new Object[4], then append until it is full and watch a resize copy 4 references, not 4 songs: the Song at index 0 is still the very same object. We grow to 9 songs with 2 resizes, insert an intro at the front with 9 shifts, delete from the middle with 4, and find a separately made Song with equals, because a record's equals compares its fields. We clear freed places so the garbage collector can reclaim deleted songs, shrink to fit, and finish with the bill: 1,020 references copied for 1,000 appends, and the capacity halving when a quarter full. This is how java.util.ArrayList is built.

CHAPTERS
00:00 Introduction
00:43 The Everyday Idea
01:12 The Words
01:39 How long should it be?
02:04 Size and capacity
02:29 Twice the room
02:53 Why twice as long?
03:21 Moving a song to the front
03:46 Giving room back
04:12 Songs, numbers, anything
04:35 Adding a song
05:08 Searching, and space
05:44 Time and Space Complexity
06:09 Compared With Related Structures
06:34 Common Mistakes
06:56 Thanks for Watching

SOURCE CODE, WRITTEN NOTES AND AN INTERACTIVE ANIMATION
https://github.com/jk-boot-up/datastructures/tree/main/dsa-gradle-java/arrays/02-dynamic-array-v3

WHAT YOU NEED FIRST
Java basics: variables, loops, classes and methods. No data-structures knowledge is assumed; START-HERE.md in the repository explains memory, references and counting steps.
```

## Chapters

YouTube shows these as chapters because there are at least three and the first is at `00:00`.

```
00:00 Introduction
00:43 The Everyday Idea
01:12 The Words
01:39 How long should it be?
02:04 Size and capacity
02:29 Twice the room
02:53 Why twice as long?
03:21 Moving a song to the front
03:46 Giving room back
04:12 Songs, numbers, anything
04:35 Adding a song
05:08 Searching, and space
05:44 Time and Space Complexity
06:09 Compared With Related Structures
06:34 Common Mistakes
06:56 Thanks for Watching
```

## Tags

```
java generics, dynamic array, arraylist, resizable array, equals, amortized, data structures, java data structures, java, algorithms, computer science, programming tutorial, beginner, big o
```

189 characters, under YouTube's 500 limit.

## Thumbnail

![Thumbnail](thumbnail.png)

Upload `docs/thumbnail.png` (1280×720) under **Details → Thumbnail → Upload file**. It is made for the small size YouTube shows in search: the name, one line of promise and one piece of code.

## Upload checklist

- [ ] Upload `video/dynamic-array-v3-explained.mp4` (1080p, H.264, 30 fps, AAC 48 kHz)
- [ ] Set the video language to **English**, then add subtitles: *Upload file → With timing* → `video/dynamic-array-v3-explained.srt`
- [ ] Upload `docs/thumbnail.png` as the thumbnail
- [ ] Paste the title, description and tags from above
- [ ] Add to the **Data Structures in Java** playlist
- [ ] Wait for 1080p processing before sharing the link

## Runtime

07:36.

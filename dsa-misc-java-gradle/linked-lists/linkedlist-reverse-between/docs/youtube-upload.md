# YouTube Upload — Reverse Part of a Linked List

Everything needed to publish this project's video: the title, the description
to paste, the chapter list, the tags, and which files to attach.

Copy the description block verbatim — the chapter timestamps in it are read
back from the video's own subtitle file, so they match the finished encode
exactly. If the video is ever rebuilt with different wording, re-derive them
rather than adjusting by eye.

**File:** `video/linkedlist-reverse-between-explained.mp4` (19 minutes 29 seconds)
**Thumbnail:** `video/poster.png`
**Captions:** `video/linkedlist-reverse-between-explained.srt` (English, with timing)

## Title

> Reverse Part of a Linked List, In Place — and the Sentinel Trick, in Java

Alternatives, if a shorter one is wanted:

- Reverse a Sub-List In Place: Every Pointer, Explained — Java
- Reverse Linked List II, Properly Explained (Java, O(1) Space)

## Description

```text
Reverse only part of a linked list, in place — the slice from one index to
another, leaving every node outside it exactly where it was.

We start with the ordinary three-pointer reversal of a whole list, show what a
single flipped arrow really does in memory, and then add the three pieces of
bookkeeping that turn it into a slice reversal.

Along the way we meet the sentinel node: the trick that takes the awkward "what
if the slice starts at the head" case and makes it stop existing, rather than
handling it with yet another if. Both versions are in the repository, with and
without the sentinel, so you can see exactly what it buys.

Written in Java, O(1) extra space, no prior data-structures knowledge needed.
The last third of the video is a tour of the project's animation running.

Chapters
0:00 Reverse Part of a Linked List
0:34 What We're Trying to Do
1:34 The Answer That Works, But Misses the Point
2:31 First, Reversing a Whole List
3:40 What One Flip Actually Does
4:20 So What's Different for a Slice?
5:21 The Awkward Case
6:31 The Sentinel in Place
7:18 The Whole Method
8:30 Tracing reverseBetween(1, 3)
9:28 Stitching It Back In
10:06 The Same Thing, Without a Sentinel
11:05 What It Costs
12:14 Running It
13:03 The Animation, Running
13:38 Driving It
14:11 Watching the Walk
14:43 The First Flip, Live
15:15 The Code, in Step
15:46 Every Pointer, Every Step
16:18 The Stitches, Live
16:52 The Special Case, Out Loud
17:31 Go and Break It
18:03 Two Sentences to Keep
18:53 Thanks for Watching

Source code, tests and the animation:
https://github.com/jk-boot-up/datastructures/tree/main/dsa-misc-java-gradle/linked-lists/linkedlist-reverse-between

The animation is a single HTML file — open docs/animation.html in any browser,
no install and no server, and step through the reversal yourself.

#java #datastructures #linkedlist #algorithms #codinginterview
```

## Tags

```text
reverse linked list, reverse sublist, reverse linked list ii, reverse between, sentinel node, dummy node, in place reversal, three pointer, linked list java, data structures, data structures java, java tutorial, big o notation, coding interview, dsa
```

## Upload checklist

1. **Video language:** English. Set this first (Details → *Show more* → Video
   language), or the subtitle upload option may not appear.
2. **Captions:** *Video elements* → **Add subtitles** → **Upload file** →
   **With timing** → choose the `.srt`. The auto-generated captions mis-hear
   method names like `reverseBetween`.
3. **Thumbnail:** upload `poster.png` rather than letting YouTube pick a frame.
   It is the video's opening card, drawn to stay readable at search-result
   size. A custom thumbnail needs a verified channel.
4. **Category:** Education.
5. **Audience:** a programming tutorial, not children's content — set the
   audience accordingly.
6. **Chapters:** they come from the timestamp list in the description. YouTube
   requires the first to be `0:00` and each to run at least ten seconds; both
   hold here.
7. **Wait for HD processing** before sharing the link. YouTube serves a
   low-resolution version first, and code slides are unreadable at 360p.

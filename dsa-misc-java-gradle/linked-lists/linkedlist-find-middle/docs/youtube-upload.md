# YouTube Upload — Find the Middle of a Linked List

Everything needed to publish this project's video: the title, the description
to paste, the chapter list, the tags, and which files to attach.

Copy the description block verbatim — the chapter timestamps in it are read
back from the video's own subtitle file, so they match the finished encode
exactly. If the video is ever rebuilt with different wording, re-derive them
rather than adjusting by eye.

**File:** `video/linkedlist-find-middle-explained.mp4` (10 minutes 41 seconds)
**Thumbnail:** `video/poster.png`
**Captions:** `video/linkedlist-find-middle-explained.srt` (English, with timing)

## Title

> Find the Middle of a Linked List in One Pass — Tortoise and Hare, in Java

Alternatives, if a shorter one is wanted:

- Two Pointers, One Pass: Finding the Middle of a Linked List
- The Tortoise and the Hare, Explained — Java Linked List

## Description

```text
Find the middle of a linked list in a single pass, using two pointers moving at
different speeds — the tortoise and hare technique.

We start from the obvious answer (count the nodes, then walk half way), show
the version that cheats by reading a stored size, and then build the one-pass
race and trace it node by node, including why an even-length list gives you the
second of the two middle nodes.

We also count the real cost of all three, and find that the clever one is not
actually the fastest — it is simply the only one that works when nobody knows
the length. Written in Java, no prior data-structures knowledge needed.

Chapters
0:00 Find the Middle of a Linked List
0:24 What We're Working With
1:03 The Problem
1:45 The Obvious Way — Count, Then Walk
2:28 The Cheat — If You Already Kept the Size
3:17 The Idea — Run a Race
4:06 The Whole Thing, in Six Lines
4:58 Watch It Run — Five Nodes
5:38 And With an Even Number
6:30 The Edges — Where It Would Break
7:20 What Each One Costs
8:09 Where This Trick Turns Up Again
8:56 Running It
9:42 One Sentence to Keep
10:12 Thanks for Watching

Source code, tests and the animation:
https://github.com/jk-boot-up/datastructures/tree/main/dsa-misc-java-gradle/linked-lists/linkedlist-find-middle

The animation is a single HTML file — open docs/animation.html in any browser,
no install and no server, and step through the race yourself.

#java #datastructures #linkedlist #algorithms #codinginterview
```

## Tags

```text
find middle of linked list, middle node, tortoise and hare, floyd algorithm, two pointer technique, slow and fast pointer, linked list java, data structures, data structures java, java tutorial, big o notation, coding interview, leetcode 876, computer science, dsa
```

## Upload checklist

1. **Video language:** English. Set this first (Details → *Show more* → Video
   language), or the subtitle upload option may not appear.
2. **Captions:** *Video elements* → **Add subtitles** → **Upload file** →
   **With timing** → choose the `.srt`. The auto-generated captions mis-hear
   phrases like "tortoise and hare".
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

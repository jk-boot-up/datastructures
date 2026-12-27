# YouTube Upload — Reverse a Linked List

Everything needed to publish this project's video: the title, the description
to paste, the chapter list, the tags, and which files to attach.

Copy the description block verbatim — the chapter timestamps in it are read
back from the video's own subtitle file, so they match the finished encode
exactly. If the video is ever rebuilt with different wording, re-derive them
rather than adjusting by eye.

**File:** `video/linkedlist-reverse-explained.mp4` (20 minutes 47 seconds)
**Thumbnail:** `video/poster.png`
**Captions:** `video/linkedlist-reverse-explained.srt` (English, with timing)

## Title

> Reverse a Linked List In Place — Three Pointers, Explained From Nothing (Java)

Alternatives, if a shorter one is wanted:

- Reverse a Linked List in Java: Why the One-Line Version Destroys It
- Reversing a Linked List, Properly — Generics, Tests and a Live Animation

## Description

```text
Reversing a linked list, from nothing.

We start with a short introduction to the structure itself — separate objects
held together only by arrows, with no indexes anywhere — because that one fact
is what the whole algorithm turns on.

Then the reversal, and nothing but the reversal: why the obvious one-line flip
destroys the rest of your list, the three pointers that fix it, the
four-statement loop traced node by node, the recursive version and why you
should not ship it, the copy that leaves the original intact, and the stale
tail bug that passes every obvious test.

Written in Java with generics, a full test suite, and a live animation you can
drive yourself — the last third of the video is a tour of that animation
running. No prior data-structures knowledge needed.

Chapters
0:00 Reverse a Linked List
0:47 What a Linked Structure Actually Is
1:56 One Fact Explains Everything
2:52 Against the Array You Already Know
3:54 A Node, in Real Code
5:02 And the List Is Three Fields
5:42 What Reversing Actually Means
6:39 One Flip, and the Problem With It
7:36 The Loop, One Step at a Time
8:34 And It Finishes Itself
9:30 The Whole Algorithm
10:38 Don't Forget the Tail
11:41 The Same Thing, Recursively
12:49 When You Need the Original Back
13:45 Why the Class Is Generic
14:36 It Runs
15:14 The Animation, Running
15:57 Driving It
16:37 The Flip, Live
17:15 The Code, in Step
17:48 The Pointers, Written Down
18:19 Go and Break It
19:07 What to Take Away
20:14 Thanks for Watching

Source code, tests and the animation:
https://github.com/jk-boot-up/datastructures/tree/main/dsa-misc-java-gradle/linked-lists/linkedlist-reverse-generic

The animation is a single HTML file — open docs/animation.html in any browser,
no install and no server, and step through the reversal yourself.

#java #datastructures #linkedlist #algorithms #codinginterview
```

## Tags

```text
reverse a linked list, reverse linked list java, in place reversal, three pointer technique, iterative vs recursive, linked list java, java generics, data structures, data structures java, java tutorial, big o notation, coding interview, leetcode 206, computer science, dsa
```

## Upload checklist

1. **Video language:** English. Set this first (Details → *Show more* → Video
   language), or the subtitle upload option may not appear.
2. **Captions:** *Video elements* → **Add subtitles** → **Upload file** →
   **With timing** → choose the `.srt`. The auto-generated captions mis-hear
   method names like `addFirst`.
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

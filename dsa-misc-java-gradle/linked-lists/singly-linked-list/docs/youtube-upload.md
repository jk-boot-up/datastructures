# YouTube Upload — Singly Linked List

Everything needed to publish this project's videos: the title, the description
to paste, the chapter list, the tags, and which files to attach. There are two
videos here and they are separate uploads.

Copy the description blocks verbatim — the chapter timestamps in them are read
back from each video's own subtitle file, so they match the finished encode
exactly. If a video is ever rebuilt with different wording, re-derive them
rather than adjusting by eye.

---

## Video 1 — The Teaching Video

**File:** `videos/singly-linked-list-explained.mp4` (24 minutes 33 seconds)
**Thumbnail:** `videos/poster.png`
**Captions:** `videos/singly-linked-list-explained.srt` (English, with timing)

### Title

> Singly Linked List in Java — What It Costs and Why (Full Beginner Course)

Alternatives, if a shorter one is wanted:

- Singly Linked List, Explained From Nothing — Java
- Linked Lists in Java: Every Operation, and What Each One Really Costs

### Description

```text
A singly linked list from nothing: what the structure actually is, why it has
no indexes, and what that one fact costs you on every single operation.

We build it up in order of price — adding at the front is free, reading by
position means walking, and removing from the back is expensive even when you
know exactly where the last node is. Then the two classic two-pointer
algorithms: reversing the list in place by turning every arrow round, and
finding the middle in one pass with a slow cursor and a fast one.

The whole thing is written in Java, with a full test suite and a live animation
you can drive yourself — the last third of the video is a tour of that
animation running. No prior data-structures knowledge needed.

Chapters
0:00 Singly Linked List
0:34 What a Linked List Actually Is
1:33 One Fact Explains Everything
2:23 Against the Array You Already Know
3:24 The Node, in Code
4:01 The List, in Code
4:50 Adding at the Front
5:36 addFirst, and the Empty-List Case
6:24 addLast, and What the Tail Cache Buys
7:10 Reading by Position Means Walking
8:11 Removing From the Front Is Free
8:52 Removing From the Back Is Not Cheap
10:00 Editing In Place: previous and current
11:02 Reversing In Place
12:17 reverse(), in Four Statements
13:13 Two Cursors at Different Speeds
14:15 Same Trick, Two More Answers
15:32 What Everything Costs
16:39 Why the Class Is Generic
17:26 Running It
18:10 Measured, Not Asserted
19:01 The Animation, Running
19:44 Driving It
20:26 Adding at the Front, Live
20:54 Watching the Walk
21:21 Why the Back Is Expensive
21:52 The Flip, Step by Step
22:24 The Tortoise and the Hare, Live
22:54 Go and Break It
23:26 Three Sentences to Keep
24:05 Thanks for Watching

Source code, tests and the animation:
https://github.com/jk-boot-up/datastructures/tree/main/dsa-misc-java-gradle/linked-lists/singly-linked-list

The animation is a single HTML file — open docs/animation.html in any browser,
no install and no server, and step through every operation yourself.

#java #datastructures #linkedlist #algorithms #programming
```

### Tags

```text
linked list, singly linked list, linked list java, data structures, data structures java, java tutorial, big o notation, time complexity, linked list vs arraylist, reverse a linked list, find middle of linked list, two pointer technique, tortoise and hare, computer science, coding interview, dsa
```

---

## Video 2 — The Animation Walkthrough

**File:** `docs/singly-linked-list-animation.mp4` (32 minutes 43 seconds)
**Thumbnail:** `docs/singly-linked-list-animation.png`
**Captions:** `docs/singly-linked-list-animation.srt` (English, with timing)

This one is the animation itself, driven step by step. It works as a standalone
video and as a follow-up to the first, so the description points back at it.

### Title

> Every Linked List Operation, One Step at a Time — A Java Animation Walkthrough

Alternatives:

- Watch a Linked List Work: All 14 Operations, Step by Step
- Linked List Animation Explained — Every Pointer, Every Statement

### Description

```text
A singly linked list, running.

This project ships a single-file animation you can open in any browser, and
this video drives it: every operation in the sidebar — adding, reading,
removing, and the classic algorithms — one statement at a time, with the boxes
and arrows redrawing and the real Java source highlighted alongside.

Watch a node get spliced into the middle. Watch the walk you have to do to
delete from the end, even though you already know exactly where the last node
is. Watch two cursors open a fixed gap and find the second element from the end
in a single pass, and watch the fast one lap the slow one when the list loops
back on itself. Then open the page yourself and press Step.

If you want the structure explained from first principles rather than watched
in motion, start with the teaching video for this project instead.

Chapters
0:00 The Animation, Explained
0:55 What You Are Looking At
1:59 Driving It
3:07 addFirst — prepend
4:14 addLast — append
5:25 insertAt — splice into the middle
7:06 get — reading by position
8:58 indexOf — searching
11:07 removeFirst — drop the head
12:20 removeLast — the honest weak spot
14:27 removeAt — delete in the middle
15:55 removeIf — edit in place
19:37 clear — drop the references
20:39 reverse — turn every arrow round
23:59 findMiddle — tortoise and hare
25:50 nthFromEnd — two cursors, held apart
28:00 hasCycle — Floyd's algorithm
30:25 The Cost Table
31:02 Against the Array List
31:57 Thanks for Watching

The animation, the Java source and the tests:
https://github.com/jk-boot-up/datastructures/tree/main/dsa-misc-java-gradle/linked-lists/singly-linked-list

#java #datastructures #linkedlist #algorithms #programming
```

### Tags

```text
linked list animation, linked list visualization, singly linked list, linked list java, data structures visualization, algorithm animation, insertat, removeif, reverse linked list, floyd cycle detection, tortoise and hare, nth from end, big o notation, java tutorial, dsa
```

---

## Upload checklist

Applies to both videos.

1. **Video language:** English. Set this first (Details → *Show more* → Video
   language), or the subtitle upload option may not appear.
2. **Captions:** *Video elements* → **Add subtitles** → **Upload file** →
   **With timing** → choose the `.srt`. The auto-generated captions mis-hear
   method names like `addFirst` and phrases like "tortoise and hare".
3. **Thumbnail:** upload the poster PNG rather than letting YouTube pick a
   frame. It is the video's opening card, drawn to stay readable at
   search-result size. A custom thumbnail needs a verified channel.
4. **Category:** Education.
5. **Audience:** these are programming tutorials, not children's content — set
   the audience accordingly.
6. **Chapters:** they come from the timestamp list in the description. YouTube
   requires the first to be `0:00` and each to run at least ten seconds; both
   hold here, so nothing extra needs enabling.
7. **Wait for HD processing** before sharing the link. YouTube serves a
   low-resolution version first, and code panels are unreadable at 360p.

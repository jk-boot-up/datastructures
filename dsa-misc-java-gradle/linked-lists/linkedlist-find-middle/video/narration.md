# Video Narration Script

Narration for the Find the Middle teaching video. Each scene below maps to
one slide. The narration is spoken by macOS `Samantha`, a female US English
voice, at 165 words per minute.

Total scenes: 15. Approximate runtime: about 10 and a half minutes.

The first and last scenes carry the channel branding: scene 1 credits the
author out loud over the poster, and the final scene asks for the thumbs up
and the subscribe.

The script is written to be spoken rather than read, and carries `[[slnc NNN]]`
pause markers in [`scenes.py`](scenes.py) that insert NNN milliseconds of
silence. Those are instructions to the synthesiser, not words: they are
stripped from the text below and from the subtitles.

---

## Scene 1 — Find the Middle of a Linked List

Hello, and welcome. This one is written and presented by Jayasekhar
Konduru. Today we're finding the middle of a linked list. And I know how
that sounds. It sounds like a five second problem. But there's a genuinely
lovely trick hiding in it, one that turns up again and again in interviews
and in real code, and by the end of this you'll not just know it, you'll
know exactly why it works.

## Scene 2 — What We're Working With

First, let's be clear about what a linked list actually is. Each box here
is a node. And a node holds two things. A value, and a reference to the
next node. That's it. The last one points at nothing, which is how we know
we've reached the end. Now here's the part that matters today. There are
no indexes. You can't say, give me element number seven. With an array you
could, because an array sits in one continuous block of memory, so the
machine can just do arithmetic and jump straight there. A linked list is
scattered. The only way to reach the seventh node is to start at the head,
and follow next, seven times.

## Scene 3 — The Problem

So, the problem. Somebody hands you the head of a list, and asks for the
value sitting in the middle. You don't get an index. You aren't told how
long it is. And you can't walk backwards, because next only ever points
forwards. Once you've moved past a node, it's gone, unless you kept hold
of it yourself. And there's one more wrinkle. If the list has an even
number of nodes, there isn't a middle. There are two. So we have to pick a
rule, and stick to it. In this project, and in pretty much every textbook
version of this problem, we return the second of the two. Four nodes, A B
C D? The answer is C. Hold on to that, we'll come back to it.

## Scene 4 — The Obvious Way — Count, Then Walk

Now, the obvious answer. And I want to be really clear, this is a good
answer. It's the one most people write, and there is nothing wrong with
it. You walk the whole list once, counting as you go. Now you know the
length. Then you go back to the head, and walk half that many steps. And
there's your middle. Notice the count divided by two, using integer
division. Five nodes, five over two is two, so we take two steps from the
head and land on the third node. Four nodes, four over two is two, two
steps, and we land on C. The second of the two middles, exactly like we
said. The cost? We touched every node twice. Two passes. About two n
steps.

## Scene 5 — The Cheat — If You Already Kept the Size

And before we get clever, let's be honest about something. If you already
know the length, this is a non problem. Our list class keeps a size field.
Every add bumps it up, every remove knocks it down. So we can skip the
counting pass entirely and just walk half way. Half a pass. Zero point
five n. That is the fastest of the three, and it isn't close. So why
aren't we done? Because you very often don't have that. Somebody hands you
a bare node from some other library. You're reading records off a network
stream and there's no length header. You've got an iterator you can only
go through once. In all of those, you can't count first, because counting
means consuming the thing. So. Can we find the middle in one pass, without
ever knowing the length? Yes. And this is the good bit.

## Scene 6 — The Idea — Run a Race

Here's the idea. Instead of one pointer walking the list, we send two. At
the same time. The first one, we'll call it slow, moves one node per turn.
The second one, fast, moves two nodes per turn. Twice the speed. And now
just think about that for a second. If fast is moving twice as quickly,
then it reaches the end of the list in half the number of turns. And slow
has been walking that entire time, at one node per turn. So when fast runs
out of list, how far has slow got? Exactly half way. The middle. Without
anybody ever counting anything. It's the tortoise and the hare, and yes,
that is genuinely what this technique is called. Although in our version
the hare doesn't stop for a nap, which rather ruins the moral of the
story.

## Scene 7 — The Whole Thing, in Six Lines

And here it is. That's the whole thing. Both pointers start at the head.
Then we loop. Slow takes one step. Fast takes two. Over and over, until
fast can't take two steps any more. And when that happens, we return
whatever slow is standing on. Look at that while condition, because it's
carrying more weight than it looks. Fast not equal to null handles the
even length case, where fast lands exactly on the end. Fast dot next not
equal to null handles the odd case, where fast lands on the last node with
nothing after it. And the order matters. Java checks the left side first,
and if fast is already null it stops right there and never evaluates the
right side. Swap those two around, and you'll get a null pointer exception
on every even length list. Genuinely, that is the single most common way
people get this wrong.

## Scene 8 — Watch It Run — Five Nodes

Let's actually watch it. Five nodes, A through E. Step zero. Both runners
are on A. Fast isn't null, and fast dot next is B, so we go. Step one.
Slow moves to B. Fast moves two, so it's on C. Step two. Slow moves to C.
Fast moves two again, and lands on E, the last node. Now we check the
condition again. Fast is on E, so it isn't null. But fast dot next? That's
nothing. E is the end. So the loop stops, and we return what slow is
holding. Which is C. The middle of A B C D E. Two nodes on the left, two
on the right. That's right.

## Scene 9 — And With an Even Number

Now the even case. Four nodes, A B C D. Step zero, both on A. Step one,
slow's on B, fast is on C. Step two. Slow moves to C. And fast tries to
take two steps from C. One step gets it to D. The second step takes it
past D, to nothing. So fast is now null. It's fallen off the end of the
list. And that's fine, that's exactly what the first half of our condition
is for. Fast is null, the loop stops, and we return C. So with four nodes
we get C, the second of the two middles, not B. And that falls straight
out of the algorithm, we didn't have to add anything for it. If you needed
the first middle instead, you'd start fast one node further along, at head
dot next. But pick a rule, write it in the javadoc, and test it. Nothing
about this is obvious to whoever reads your code next.

## Scene 10 — The Edges — Where It Would Break

Let's poke at the edges, because that's where this kind of code usually
falls over. One single node. Fast is on A, and fast dot next is null, so
the loop body never runs at all. Slow never moves. We return A. Which is
correct, and notice we got that for free. Two nodes. One turn, slow goes
to B, fast goes past the end and becomes null. We return B. The second
node, again. And the empty list. Now here we do have to do something,
because there is no sensible middle of nothing. So the method starts by
checking, and throws a no such element exception with a message that says
the list is empty. And please do that, rather than returning null. Null
just moves the crash somewhere else, somewhere further away, where it's
much harder to work out what actually went wrong.

## Scene 11 — What Each One Costs

So let's count the actual work, because there's a nice surprise here. The
cached size version walks half the list. Zero point five n. The two pass
version walks the whole thing, then half of it again. Two n. And our race?
Slow walks half, and fast walks the whole list. Add those together and you
get about one and a half n. Which means, and this catches people out, the
one pass solution does more work than the cached one. Being clever isn't
automatically being fast. In big O terms all three are identical anyway. O
of n time, and O of one extra space, because two pointers is two pointers
no matter how long the list gets. So the race doesn't win on speed. It
wins on what it needs. It's the only one of the three that works when
nobody knows the length, and can't afford to find out.

## Scene 12 — Where This Trick Turns Up Again

And this is why it's worth your time, because finding the middle is really
just the friendly introduction. Cycle detection. If a list loops back on
itself, fast will eventually lap slow, and the two will land on the same
node. If they meet, there's a cycle. If fast reaches the end, there isn't.
Same two pointers. Checking whether a list reads the same forwards and
backwards. Find the middle, reverse the second half, compare. Merge sort
on a linked list, where you need to split it in two without knowing the
length. Reordering. And the nth node from the end, which is the same shape
again, except the two pointers move at the same speed with a fixed gap
between them. So learn the pattern, not the method. That's the thing that
pays you back.

## Scene 13 — Running It

Let's run the project. It builds lists of every length from one node up to
eight, and asks all three methods for the middle of each. And every single
row agrees. Three completely different amounts of work, one answer. Look
at the two node row. All three say B, the second node. And the four node
row, all three say C. That rule about even lists isn't something we bolted
on, it's just what these methods do. And at the bottom, there's the race
printed out step by step, so you can watch slow and fast pull apart. It
works on your own types too, by the way. The demo runs it over a list of
students and hands back a whole student object, because the list is
generic. It never looks inside the values. It only ever follows next.

## Scene 14 — One Sentence to Keep

So, to wrap up. If you know the length, use it. Walk half way and go home.
That's the fastest thing you can do, and there's no prize for making it
complicated. But when you don't know the length, and you can't afford a
second pass to find out, send two pointers instead of one. And here's the
sentence I'd keep. If you can't measure the list, let a second pointer
measure it for you. A pointer moving at double speed is a length counter
that you never actually have to read.

## Scene 15 — Thanks for Watching

And that's finding the middle of a linked list. If you got something out
of this, do give it a thumbs up, and subscribe. It genuinely helps the
channel, and it's what makes more of these possible. And if there's a data
structure or an algorithm you'd like me to cover next, drop it in the
comments. I read every one. All the source code, the written notes and an
interactive animation are in the repository. Thanks for watching, and I'll
see you in the next one.

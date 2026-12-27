# Video Narration Script

Narration for the Reverse Between teaching video. Each scene below maps to
one slide. The narration is spoken by macOS `Samantha`, a female US English
voice, at a measured 150 words per minute.

Total scenes: 25. Approximate runtime: about 19 and a half minutes.

The first and last scenes carry the channel branding: scene 1 credits the
author out loud over the poster, and the final scene asks for the thumbs up
and the subscribe.

The script is written to be spoken rather than read, and carries `[[slnc NNN]]`
pause markers in [`scenes.py`](scenes.py) that insert NNN milliseconds of
silence. Those are instructions to the synthesiser, not words: they are
stripped from the text below and from the subtitles.

---


## Scene 1 — Reverse Part of a Linked List

Hello, and welcome. This one is written and presented by Jayasekhar Konduru. Today we're reversing part of a linked list. Not the whole thing. Just a slice out of the middle, leaving everything on either side exactly where it was. This is a proper interview favourite, and it has a reputation for being fiddly. It really isn't, once you've seen the one trick that makes all the awkward cases disappear. That trick is called a sentinel, and we'll get to it.


## Scene 2 — What We're Trying to Do

Here's the job, in one picture. We start with A, B, C, D, E. We call reverse between, one and three. And we end up with A, D, C, B, E. So the slice from position one to position three, that's B, C, D, has been flipped around. And A at the front and E at the back haven't moved at all. They don't even know anything happened. One thing to flag straight away. The indexes here are zero based, so the first node is at position zero. That matches get and insert at in this class. Now the classic interview version of this question numbers from one instead. The algorithm is absolutely identical, only the arithmetic on the bounds changes. But do check which one you've been asked for, because it's an easy way to lose marks for a correct answer.


## Scene 3 — The Answer That Works, But Misses the Point

Now, there is an answer that works and that you can write in about a minute. Copy all the values into an array. Reverse the middle chunk of that array. Then write the values back into the nodes, in order. And honestly? If you're in a hurry, that's fine. It's correct, and it's easy to read. But it misses the point of the exercise. You've allocated a whole second copy of the data, so that's O of n extra space. And you've moved the values around rather than the links, which is precisely the thing a linked list is supposed to be good at. If the values are big objects, or the list is enormous, that copy is exactly what hurts. So let's do it properly. In place. No new nodes, and a fixed handful of variables no matter how long the list is.


## Scene 4 — First, Reversing a Whole List

Before we do a slice, let's make sure the ordinary version is solid, because the slice version is this loop with some extra bookkeeping around it. Nothing more. Two pointers. Previous starts at null, and current starts at the head. Then, for every node, we do four things, and the order of those four things is the whole algorithm. One. Save current dot next into next hop. We have to, because we're about to destroy it. Two. Point current dot next backwards, at previous. That's the flip. That's the only line that actually changes the list. Three. Move previous forward to current. Four. Move current forward to next hop, the one we saved. Miss out step one and you've lost the rest of the list forever. There's no way back, because the arrow you just overwrote was the only reference to it. That is the classic bug here, and it is worth burning those four lines into your memory in that order.


## Scene 5 — What One Flip Actually Does

And here's what one turn of that loop looks like on the actual chain. Before, previous is on B and current is on C, and C's arrow still points forwards at D. After, C's arrow has been turned round. It now points back at B. And both pointers have shuffled one place to the right. Look at the boxes themselves, though. Not one of them moved. Nothing was allocated, nothing was copied. We changed a single reference. That's what in place really means, and it's why this costs O of one space no matter how big the list is.


## Scene 6 — So What's Different for a Slice?

So what changes when we only want a slice? The loop, genuinely, does not change at all. Three things around it do. First, we walk to the node just before the slice, and we hold on to it, because it's going to need a new arrow at the end. Second, we remember the node that starts the slice. And this one is the bit people forget. Once you reverse a run of nodes, whatever was first becomes last. So that node is the one that will have to point at whatever comes after the slice. If you don't grab it before you start flipping, you'll never find it again. And third, instead of looping until we fall off the end, we loop a fixed number of times. To, minus from, plus one. Exactly the length of the slice. Then we stitch both ends back on. And that is the entire difference.


## Scene 7 — The Awkward Case

But step one has a hole in it. Walk to the node before the slice, I said. Fine. Unless the slice starts at index zero. Because then there isn't one. There's nothing before the head. And worse, the head itself has to change, because after the flip a different node is at the front. Now the usual response is to write an if statement. If from is zero, do it this way, otherwise do it that way. And that works, but you've just doubled the number of paths through your code, and one of them is the one you'll forget to test. So here's the trick instead. Put a temporary, throwaway node in front of the list. It holds no value and nobody outside ever sees it. But now the node before the slice always exists, even when the slice starts at zero. The special case doesn't get handled. It stops existing. That node is called a sentinel, or a dummy head, and once you've noticed the pattern you'll start using it everywhere.


## Scene 8 — The Sentinel in Place

Here it is drawn out. The sentinel is that first box, and it just points at the real head. Say we're reversing the slice from zero to one, so A and B. Before slice starts at the sentinel, and because from is zero we take no steps at all, so it stays there. Which is correct. The sentinel really is the node before the slice. And at the very end, we read the real head straight back out of sentinel dot next. That line works whether the head changed or not, so we don't even have to ask the question. Then the sentinel goes out of scope and the garbage collector takes it away. It never existed as far as the rest of the program is concerned.


## Scene 9 — The Whole Method

And here's the whole method. It looks like a lot, but you've already seen every part of it. We check the bounds. We return early if the slice is a single node, because one node is already reversed. We make the sentinel. Then step one, walk before slice forward from times. Step two, grab slice tail, the node that's first now and will be last later. Step three, the loop you already know, run exactly to minus from plus one times. And step four is the stitching. Before slice now points at previous, which is the new first node of the slice. And slice tail, which is now the last node, points at current, which is whatever came after the slice. Those two lines are the ones worth reading twice. Then we read the head back out of the sentinel. And if current came out null, the slice ran all the way to the end of the list, so the tail has moved and we update it. Size doesn't change, because reversing moves no nodes in or out.


## Scene 10 — Tracing reverseBetween(1, 3)

Let's actually run it. A B C D E, reversing one to three. Before slice is A. Slice tail is B, because B starts the slice. Flip one. B's arrow turns round and points at null. Previous is now B, current is now C. Flip two. C points back at B. Previous is C, current is D. Flip three. D points back at C. Previous is D, and current has moved on to E. And that's the loop finished, three flips for a three node slice. Look at where the two pointers ended up, because this is the whole payoff. Previous is sitting on D, which is exactly the node that should now be first. And current is sitting on E, which is exactly the node that follows the slice. The loop handed us both of the things we need to reconnect.


## Scene 11 — Stitching It Back In

Two lines and we're finished. Before slice, which is A, now points at previous, which is D. And slice tail, which is B, now points at current, which is E. A, D, C, B, E. The slice is reversed, both neighbours are reattached, and not a single node was created or destroyed along the way. And notice B. B started the slice and finished it. That's why we saved it right at the beginning, before any arrows moved. By the time the loop was done, there was no other way to find it.


## Scene 12 — The Same Thing, Without a Sentinel

Now, the project ships the same algorithm written without a sentinel, purely so you can see what the sentinel was buying you. Everything is identical except for two spots. At the top, before slice might not exist, so there's an if, and the loop bound quietly becomes from minus one instead of from. And at the bottom, reattaching depends on whether before slice exists, so there's another if. Two branches. And in my experience those two branches are where practically every bug in this problem lives. The off by one in that loop bound in particular. So both versions are correct, and both are in the repository with tests. But when you're writing this for real, or on a whiteboard with somebody watching, use the sentinel. Fewer paths, fewer bugs.


## Scene 13 — What It Costs

The cost. Time is O of to. We walk as far as the start of the slice, then we walk across the slice. In the worst case that's one pass over the whole list, so O of n. Space is O of one, and this is the part worth defending in an interview. We use previous, current, next hop, before slice, slice tail, and one sentinel node. Six things. And it's six things whether the list holds ten nodes or ten million. That is what we bought by not copying. Two more methods in the project worth knowing about. Reverse, with no arguments, just calls this one with zero and size minus one. Reversing everything is only the biggest possible slice. And reversed between copy returns a new list and leaves the original alone. That one does cost O of n space, deliberately, and it's there for when the original order still matters. Sometimes that's the right trade. Just make it on purpose.


## Scene 14 — Running It

Let's run it. The demo reverses every single possible slice of A B C D E, so you can see the shape of it. Zero to two flips the front. Zero to four reverses everything. Two to three swaps a neighbouring pair. And three to three does nothing at all, because a one node slice is already reversed. And then at the bottom, it prints the trace we just walked through by hand. Before slice, slice tail, the three flips, the two stitches, and the result. It runs on your own types too. The demo does the same thing to a list of integers and to a list of student objects, and it never looks inside a value. It only ever moves arrows.


## Scene 15 — The Animation, Running

Everything we've just done on paper, you can run for yourself, in a browser. In the repository there's a file called animation dot h t m l, in the docs folder. Double-click it. There's nothing to install, no server, and no build step. Down the left is every operation the list can do. In the middle is the list itself, drawn as boxes and arrows. And underneath is the real source code, with the line that's currently running highlighted as it goes.


## Scene 16 — Driving It

Reverse between is the operation selected at the top. The list contents are yours to change — that box takes any comma separated values you like — and the argument box holds the two indexes, one and three. Play runs the whole thing at whatever speed the slider says. Step walks you one statement forward, step back takes you one statement back, and the pill on the right tells you where you are. Thirty three steps, for this run.


## Scene 17 — Watching the Walk

A few steps in, and here's the walk we talked about. The purple flag is sitting on A, the node immediately in front of the slice, and the blue band across the middle is the slice we're allowed to touch. Everything outside that band has to come out of this untouched. And look at the dashed box at the very front, the one with nothing in it. That's the sentinel. It's why the purple flag has somewhere to stand, even when the slice starts at the head.


## Scene 18 — The First Flip, Live

Press step a few more times and you get the first flip. B's arrow has turned round. It used to point at C, and now it curls back on itself and points at null — that's the orange arrow. Orange means an arrow that's already been flipped. The note underneath says what just happened, in plain English, and it does that at every single one of the thirty three steps. So if you lose the thread, the animation will tell you where you are.


## Scene 19 — The Code, in Step

Now scroll down, while it's still on that step. This is the real method, straight out of the source file, and the highlighted row is the exact statement that produced the picture we were just looking at. The flip in the diagram, and the flip in the code. Step forward and the highlight moves with it. That's the part that makes this worth your time: you're not reading the code and imagining the effect, you're watching both at once.


## Scene 20 — Every Pointer, Every Step

On the left, under Pointers, is the state of every variable at this instant. Before slice, slice tail, previous, current and next hop — and underneath them the list's own head, tail and size, so you can check they're still right. It's a debugger view, without the debugger. If you ever lose track of which pointer is standing where, and everybody does the first few times, this little table is the answer.


## Scene 21 — The Stitches, Live

And here are the two stitches. A's arrow swings across to D, the slice's new first node. Then B's arrow reaches forward to E, the first node after the slice. You can see both of them crossing over the middle of the drawing, because the nodes they now point at are no longer their neighbours on screen. When both of those are done the list is whole again — and A and E, the two nodes outside the band, are exactly where they started. Nothing outside the slice ever moved.


## Scene 22 — The Special Case, Out Loud

This next one is the reason I'd point you at the animation at all. Pick the second operation, the same algorithm written without a sentinel, and set the slice to start at index zero. The animation says it out loud: special case. The slice starts at the head, so there's no node in front of it, before slice stays null — and the code has to keep remembering that, all the way to the end. Step through both versions and the sentinel stops being a trick you memorised. It's just the version with fewer branches.


## Scene 23 — Go and Break It

Thirty three steps later, there it is. A, D, C, B, E. So go and play with it. Put your own values in the box. Try a slice of a single node, and watch it do nothing. Try a slice that runs to the very end, and watch the tail get fixed. The left and right arrow keys step, and the space bar plays. Break it on purpose. That's the fastest way I know to stop being afraid of pointer code.


## Scene 24 — Two Sentences to Keep

So, two things to take away. The first is about this problem. Save the node that starts the slice, before you touch anything. After the flip it's the node that ends the slice, and it's the one that has to point at whatever follows. Grab it early, or you'll lose it. The second is much bigger than this problem. When your awkward case is, there's nothing before this one, the fix is very often to put something before it. A sentinel turns two code paths into one. You'll see the same idea in merging two lists, in removing the nth node from the end, in partitioning a list, and all over real library code. Once you've spotted it, you'll spot it everywhere.


## Scene 25 — Thanks for Watching

And that's reversing part of a linked list, in place, with a sentinel. If you got something out of this, do give it a thumbs up, and subscribe. It genuinely helps the channel, and it's what makes more of these possible. And if there's a problem you'd like me to cover next, drop it in the comments. I read every one. All the source code, the tests, the written notes and an interactive animation are in the repository. Thanks for watching, and I'll see you in the next one.

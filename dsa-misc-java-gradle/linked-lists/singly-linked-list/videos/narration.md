# Video Narration Script

Narration for the Singly Linked List teaching video. Each scene below maps to
one slide. The narration is spoken by macOS `Samantha`, a female US English
voice, at a measured 150 words per minute.

Total scenes: 31. Approximate runtime: about 24 and a half minutes.

The first and last scenes carry the channel branding: scene 1 credits the
author out loud over the poster, and the final scene asks for the thumbs up
and the subscribe.

The script is written to be spoken rather than read, and carries `[[slnc NNN]]`
pause markers in [`scenes.py`](scenes.py) that insert NNN milliseconds of
silence. Those are instructions to the synthesiser, not words: they are
stripped from the text below and from the subtitles.

No technology version numbers appear anywhere in the script — the video names
Java, JUnit and Gradle, and never a version of any of them. A version dates the
video the moment the project is upgraded, while none of what is taught changes.

---


## Scene 1 — Singly Linked List

Hello, and welcome. This one is written and presented by Jayasekhar Konduru. Today we're building a singly linked list from nothing, and we're going to understand it properly. What the structure actually is. What every operation on it costs, and why. Where it beats the array list you probably reach for by default, and where it loses badly. No prior knowledge assumed. If you've never met a linked list before, start here, you'll be fine.


## Scene 2 — What a Linked List Actually Is

So let's start with the thing itself. A singly linked list is a chain of little objects. We call each one a node. And a node holds exactly two things. One element, the value you actually care about, and one arrow pointing at the node that comes after it. That's it. That's the whole structure. The list itself is almost nothing. It just remembers where the first node is. We call that the head. And the last node's arrow points at nothing at all, which in Java means null, and that's how you know you've reached the end. Now here's the part that matters. These four nodes are four separate objects, sitting wherever the memory allocator happened to put them. They are not side by side. They are not numbered. There is no index anywhere in this picture. The only thing that connects them is those arrows.


## Scene 3 — One Fact Explains Everything

And that one fact explains absolutely everything else in this video, so it's worth saying slowly. The only way to reach the fifth element is to start at the head and follow four arrows. There is no shortcut. You cannot jump. So every cost in this data structure falls out of that one sentence. If you're already standing on the right node, the work is constant time, order one, because it's just a couple of assignments. If you have to go and find the node first, you pay for the walk, and that's linear, order n. Every single complexity number we look at today is one of those two cases. Honestly, if you remember nothing else, remember this slide.


## Scene 4 — Against the Array You Already Know

Let's put it next to the thing you already use. An array list keeps all its elements side by side, in one block of memory. That's why it can jump straight to any position. Position seven is just the start plus seven slots along. It doesn't walk anywhere. But that same layout is what makes inserting at the front expensive. There's no room at the front, so every single element has to shuffle one place to the right to make a gap. The linked list is the exact mirror image. Adding at the front is three statements and nothing moves, because nothing has to be next to anything. But reaching position seven means following seven arrows, every time. So neither structure is faster than the other. They fail in opposite directions. And picking one is really just a question of which of those two things your program spends its time doing.


## Scene 5 — The Node, in Code

Here's the node, in code, and it really is this small. A value, and a reference to the next node. The value can be any type at all, and we'll come back to how that works later. Notice what isn't here. There's no index, no position, no back-pointer to the node before. A node genuinely does not know where it sits in the list, and it cannot look backwards. Hold on to that second one. Half the awkward moments later in this video come from a node not being able to see the node behind it.


## Scene 6 — The List, in Code

And here's the list. Three fields, and they do all the work. Head is the first node, or null when the list is empty. Tail is the last node. Now, tail is a cache. A strict textbook singly linked list doesn't have one, and everything would still work without it. What it buys us is appending to the end in constant time instead of walking the whole chain to find the end first. Size is the same idea. We keep a running count, so asking how long the list is doesn't mean counting the nodes. I'm flagging both of these as caches deliberately, because wherever they change the complexity story, we'll say so out loud rather than quietly taking the credit for it.


## Scene 7 — Adding at the Front

Right, let's put something in. Adding at the front. This is the operation the linked list wins outright, so watch what actually happens. We make a new node holding X. We point its arrow at whatever the head currently is, which is A. And then we say the new node is the head. That's the whole thing. Three statements, and not one existing node moved, or was copied, or even noticed. A, B and C are sitting exactly where they were. Compare that with an array list, which would have to shift every element one slot to the right first. On a list of a million elements, that's a million moves against our three statements.


## Scene 8 — addFirst, and the Empty-List Case

And there it is in the source. Make the node. Point it at the old head. Become the new head. The order of those two middle statements matters, by the way. If you reassign head first, you've just thrown away the only reference to the rest of the list, and it's gone. That pattern of saving what you're about to overwrite comes back with a vengeance when we reverse the list. There's one small bit of housekeeping. If the list was empty, then this new node isn't just the first node, it's also the last one, so tail has to point at it too. The empty list and the one-element list are where linked list bugs live. Every method in this class thinks about them explicitly.


## Scene 9 — addLast, and What the Tail Cache Buys

Appending to the end is the same shape, and this is where that tail cache earns its keep. Because we already know where the last node is, we just point its arrow at the new node and call the new node the tail. Constant time. Take the tail field away, though, and this method has to start at the head and follow arrows all the way to the end before it can do anything. That's a linear walk, on every single append. So it's one extra reference on the list object, and it turns an order n operation into an order one operation. That's a very good trade, and it's the sort of thing worth noticing when you read somebody else's data structure.


## Scene 10 — Reading by Position Means Walking

Now reading. And here's where the linked list pays for everything it just won. Ask for the element at position three, and there is only one way to get it. Start at the head, and follow three arrows. So get is order i. Reading near the front is cheap, reading near the back is expensive, and in the worst case you walk the entire list. Which leads to the single most common linked list mistake, and I want you to be able to spot it in code review. A for loop, counting i from zero to size, calling get of i each time. It looks completely innocent. But every call restarts the walk from the head, so you've written a quadratic loop over a structure that could have been walked once. Use the for-each loop instead. It holds one cursor and follows each arrow exactly once. Same output, and linear rather than quadratic.


## Scene 11 — Removing From the Front Is Free

Taking things out. The front first, because it's the easy one. Remove first is just move the head one node along. Now nothing in your program can reach the old first node, so the garbage collector will quietly take care of it. Constant time. And notice what you've got now. Adding at the front and removing at the front, both order one. That pair is a perfectly good stack. Add at the back and remove at the front, and you've got a perfectly good queue. That's not a coincidence. It's exactly why linked lists sit underneath so many other data structures.


## Scene 12 — Removing From the Back Is Not Cheap

The back, though, is the operation a singly linked list is genuinely bad at. And it's worth understanding exactly why, because the reason is quite pretty. We want to drop D. And we know precisely where D is, tail is pointing right at it. But that isn't the node we need. To drop D, somebody has to become the new last node, and that somebody is C. We need C so we can null out its arrow and point tail at it instead. And we cannot get to C from D. No node carries a backward arrow. Remember, that's the whole shape of the structure. So we walk from the head until we find the node whose arrow points at the tail. Linear time, even though we knew where the target was all along. This, by the way, is the main thing a doubly linked list buys you. Give every node a backward arrow as well, and this becomes constant time. That's the trade: one extra reference per node, for cheap removal at the back.


## Scene 13 — Editing In Place: previous and current

Here's the idiom you'll write over and over on linked lists, so let's look at it properly. This is remove if. Drop every element that matches some test, in a single pass. Because a node can't see backwards, we carry the previous node along with us by hand. Two cursors, one step apart. When we want to drop the node we're standing on, we reach back to previous and point its arrow past us. Two details worth stealing. Previous being null is how we know we're at the very first node, and that's the case where we update head instead. And previous only moves forward when we keep a node. If we dropped it, previous stays put, because it's still the last node we actually kept. The naive alternative is calling remove in a loop, and that restarts the search every time. Quadratic, for a job that is obviously one pass.


## Scene 14 — Reversing In Place

Reversing. This is the classic, and it's three cursors walking the chain once. Previous starts as null. Current starts at the head. And then, for each node, we do four things in a very particular order. Save the next node, because we're about to destroy the only route to it. Turn this node's arrow around to point at previous instead. Move previous up to where we are. Move current on to the node we saved. Watch the first flip. A's arrow used to point at B, and now it points at null, because previous was null. A has become the new last node, and it doesn't know it yet. Then B's arrow turns round to point at A. Then C's to point at B. And when current falls off the end, previous is standing on the last node we visited, which is the new head. And here's the thing I want you to notice. Not one node was created. Not one value was copied. Reversing an array means moving n values around in memory. Reversing a linked list means rewriting n arrows, in constant extra space.


## Scene 15 — reverse(), in Four Statements

And that whole thing is these four statements in a loop. Save next. Flip the arrow. Step previous. Step current. Try swapping the first two and see what happens. If you flip the arrow before you've saved next, the rest of the list is unreachable and you've just leaked most of your data. That's why saving comes first, every time. The two lines at the bottom are the bookkeeping. The node we finished on is the new head, and whatever used to be the head is now the very last node, so it becomes the tail. Linear time, constant space. There's also a version in this class that returns a reversed copy and leaves the original alone. That one costs a new node per element, and that extra memory is exactly the price of not mutating the thing you were given.


## Scene 16 — Two Cursors at Different Speeds

Now my favourite trick on this structure, and it turns up everywhere once you know it. Find the middle node. Two cursors, both starting at the head. The slow one takes a single step each time round the loop. The fast one takes two. When the fast cursor runs out of room, it has covered exactly twice the ground the slow one has. So the slow cursor is standing on the middle. One pass, and no arithmetic. People call this the tortoise and the hare, or just slow and fast pointers. And notice this method deliberately ignores the size field, even though we've got one. That's the point. Plenty of sequences can't be measured for free. A network stream. A file read a line at a time. The two-cursor race doesn't need to know the length at all, and that's what makes it worth learning rather than just computing size divided by two.


## Scene 17 — Same Trick, Two More Answers

The same idea answers two more questions, and they're both worth having. First, the nth element from the end. Same two cursors, but instead of different speeds we give them a gap. Send one cursor n steps ahead. Then move both together, one step at a time. When the leader falls off the end, the follower is standing exactly n from the end. One pass, no counting. Second, and this one's lovely. Does the chain loop back on itself? Because if some node's arrow points at an earlier node, walking the list never terminates, and printing it hangs your program. Slow one step, fast two. If there's a loop, the fast cursor keeps going round it and lapping the slow one, so sooner or later they land on the same node. If there's no loop, fast just falls off the end. That's Floyd's algorithm. And the obvious alternative, remembering every node you've visited in a hash set, is the same linear time but needs memory proportional to the list. This needs two references. That's the whole trick.


## Scene 18 — What Everything Costs

So here's the whole table, and by now none of it should be a surprise. Look down the order one column. Size, first, last, add first, add last, remove first, clear. Every one of those is either a cached field, or work at a node we're already standing on. Now the rest. Get, insert at, remove at, index of, remove last, reverse, find middle. Every single one of those has to find something first, and the walk is the cost. Two of these are only order one because of the caches, and the table says so out loud. Last, and add last, both lean entirely on that tail field. Take it away and they're linear. And clear is a nice one to finish on. Emptying the list is just dropping the head. Nothing else references the first node any more, so the entire chain becomes collectable in one go. There's no array to blank out slot by slot.


## Scene 19 — Why the Class Is Generic

One last thing about the class itself, because you'll see it in the signature everywhere. The angle bracket T after the class name is a type placeholder. You choose the real type when you create the list. A list of strings, a list of numbers, a list of your own type, whatever you like. What that buys you is the compiler. It won't let a book onto a list of names, and when you read an element back out, it already is a string. No cast. Nothing that can fail at run time. Without generics, the class would have to store plain objects, and every read would need a cast that might explode. Same code, much worse day.


## Scene 20 — Running It

None of this is theory. It's a real project, and you can run it. The demo task walks through every operation and prints what it did, so you can read the output next to the source file. There it is. Remove first, order one. Remove last, order n, just like we said. Find middle comes back with C. Reverse flips the whole thing in place. And the cycle check catches a deliberately corrupted chain. There's a full test suite too, eighty-one tests covering the empty list, the one-element list, null elements and all the exceptions, and you can run that with the test task.


## Scene 21 — Measured, Not Asserted

And the demo doesn't just assert that the two structures fail in opposite directions. It measures it, on your machine, in the same run. Inserting sixty thousand items at the front. The linked list does it in a few milliseconds. The array list takes the best part of a second, because every single insert shifts everything already in there one slot to the right. Then the mirror image. Reading twenty thousand items by index. The array list is basically instant. The linked list takes half a second, because every read walks from the head again. Same two structures. Same machine. Two orders of magnitude, in both directions. That's the whole argument, in numbers you can reproduce.


## Scene 22 — The Animation, Running

Now, the project ships an animation, and it's the best part. Let me actually run it for you. It's a single page in the docs folder. Open it in any browser, no server, no install, nothing to build. Down the left is every operation the list supports, with what each one costs. In the middle is the list itself, drawn as nodes and arrows, and it moves as the operation runs. And underneath, the real source code, with the statement that's currently executing highlighted. So you get the picture and the code, side by side, in step.


## Scene 23 — Driving It

The controls are the whole point, so let's look at them. Play runs the operation at whatever speed the slider is set to. Step moves exactly one statement forward, and step back moves one statement backwards, which is the one a debugger won't do for you. Reset puts everything back. And the counter on the right tells you where you are, and how many steps this operation takes in total. The list contents are just a text box. Type your own values, give it whatever argument the operation takes, and it rebuilds and animates yours instead of mine.


## Scene 24 — Adding at the Front, Live

Here's adding at the front, mid-operation. The new node holding X exists, and its arrow has just been pointed at the old first node. The head marker hasn't moved yet, that's the very next statement. And look at the rest of the list while this happens. Nothing. Not one of the existing nodes is touched, redrawn or shifted. That's what constant time actually looks like.


## Scene 25 — Watching the Walk

And here's get, halfway through. Watch the cursor crawl. It's at the head, then one arrow along, then another, and it has to touch every node in between to get where it's going. Run it on a longer list and the point makes itself. This is the walk that makes get order i, and it's the walk that turns that innocent-looking counted for loop into a quadratic one.


## Scene 26 — Why the Back Is Expensive

Remove last is the one I really want you to watch step by step. The tail marker is already sitting on the node we want to delete. We know exactly where the target is. And the cursor still has to start at the head and walk, because it's looking for the node whose arrow points at the tail, and there's no way to get there backwards. Seeing that walk happen when the destination is already marked on screen is what makes the cost stick.


## Scene 27 — The Flip, Step by Step

Reverse, mid-flip. You can see the arrows that have already been turned round behind the cursor, and the ones still pointing forward ahead of it. The list is genuinely broken in half at this instant, and that's fine, because the loop is holding both ends. Step it one statement at a time and watch the three cursors move. Previous trailing, current on the node being flipped, and next holding the rest of the chain so it doesn't get lost.


## Scene 28 — The Tortoise and the Hare, Live

And find middle, which is the one that's genuinely fun to watch. Two markers, both starting at the head, moving at different speeds. Slow takes one step, fast takes two, and the gap between them opens at exactly the right rate. Let it run to the end. The moment the fast one runs out of room, the slow one is standing on the middle node. No counting, no arithmetic, one pass.


## Scene 29 — Go and Break It

The code panel underneath is the real source file, and the highlighted statement is the one being executed right now. So the thing to do next is go and break it. Put a single element in the list and run remove last. Empty it completely and run find middle. Reverse a list of two. The edge cases are where linked list bugs live, and stepping through them with the picture and the code side by side is worth more than any amount of me talking.


## Scene 30 — Three Sentences to Keep

If you keep three sentences from all of this, keep these. A node holds a value and an arrow, and the list holds the first node. That's the entire structure. Work at a node you're already standing on is constant time. Having to find the node first is linear. Every cost in the table comes from that. And the trade, in plain terms. The linked list gives up random access, and gets cheap insertion and removal in return. Once you can say that sentence, you can pick the right structure without looking anything up.


## Scene 31 — Thanks for Watching

That's the singly linked list. If it was useful, a like genuinely helps, and subscribe if you want the rest of this series, because the interesting operations get a video each. The full source, the tests, the written notes and that animation are all in the repository. Go and step through it. Thanks for watching, and I'll see you in the next one.

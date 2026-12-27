"""Slide content and narration for the Reverse Between video.

Each scene is one slide plus the words spoken over it. They live together
so they cannot drift apart.

The narration is written to be *spoken*, not read: contractions, short
sentences, and the odd aside. `[[slnc NNN]]` inserts NNN milliseconds of
silence where a person would draw breath — it is an instruction to the
`say` command, not a word, and `make_subtitles.py` strips it out.
"""

SCENES = [
    dict(
        key="01-poster",
        kind="poster",
        title="Reverse Part of a Linked List",
        body=[],
        narration=(
            "Hello, and welcome. This one is written and presented by "
            "Jayasekhar Konduru. [[slnc 300]] "
            "Today we're reversing part of a linked list. Not the whole "
            "thing. Just a slice out of the middle, leaving everything on "
            "either side exactly where it was. "
            "[[slnc 300]] "
            "This is a proper interview favourite, and it has a reputation "
            "for being fiddly. It really isn't, once you've seen the one "
            "trick that makes all the awkward cases disappear. That trick is "
            "called a sentinel, and we'll get to it."
        ),
    ),
    dict(
        key="02-goal",
        kind="list",
        title="What We're Trying to Do",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D", "E"], label="before",
                     highlight=(1, 2, 3)),
                dict(values=["A", "D", "C", "B", "E"], label="after",
                     highlight=(1, 2, 3)),
            ],
            note="reverseBetween(1, 3)  —  A and E never moved.",
        ),
        narration=(
            "Here's the job, in one picture. "
            "[[slnc 300]] "
            "We start with A, B, C, D, E. We call reverse between, one and "
            "three. And we end up with A, D, C, B, E. "
            "[[slnc 400]] "
            "So the slice from position one to position three, that's B, C, "
            "D, has been flipped around. And A at the front and E at the "
            "back haven't moved at all. They don't even know anything "
            "happened. "
            "[[slnc 400]] "
            "One thing to flag straight away. The indexes here are zero "
            "based, so the first node is at position zero. That matches get "
            "and insert at in this class. Now the classic interview version "
            "of this question numbers from one instead. The algorithm is "
            "absolutely identical, only the arithmetic on the bounds changes. "
            "But do check which one you've been asked for, because it's an "
            "easy way to lose marks for a correct answer."
        ),
    ),
    dict(
        key="03-cheat",
        kind="bullets",
        title="The Answer That Works, But Misses the Point",
        body=[
            "Copy the values into an array, reverse the middle part,",
            "then write them all back into the nodes.",
            "",
            "✓  It works. It's easy. It's readable.",
            "✗  It allocates a whole second copy — O(n) extra space",
            "✗  It moves the data, not the links",
            "",
            "And the moment the values are large, or the list is huge,",
            "that copy is the thing that hurts.",
        ],
        narration=(
            "Now, there is an answer that works and that you can write in "
            "about a minute. Copy all the values into an array. Reverse the "
            "middle chunk of that array. Then write the values back into the "
            "nodes, in order. "
            "[[slnc 300]] "
            "And honestly? If you're in a hurry, that's fine. It's correct, "
            "and it's easy to read. "
            "[[slnc 400]] "
            "But it misses the point of the exercise. You've allocated a "
            "whole second copy of the data, so that's O of n extra space. "
            "And you've moved the values around rather than the links, which "
            "is precisely the thing a linked list is supposed to be good at. "
            "[[slnc 300]] "
            "If the values are big objects, or the list is enormous, that "
            "copy is exactly what hurts. So let's do it properly. In place. "
            "No new nodes, and a fixed handful of variables no matter how "
            "long the list is."
        ),
    ),
    dict(
        key="04-whole",
        kind="code",
        title="First, Reversing a Whole List",
        body="""Node<T> previous = null;
Node<T> current = head;

while (current != null) {
    Node<T> nextHop = current.next; // save the rest before we overwrite
    current.next = previous;        // flip this node's arrow backwards
    previous = current;             // grow the reversed part
    current = nextHop;              // walk forward
}
head = previous;""",
        narration=(
            "Before we do a slice, let's make sure the ordinary version is "
            "solid, because the slice version is this loop with some extra "
            "bookkeeping around it. Nothing more. "
            "[[slnc 400]] "
            "Two pointers. Previous starts at null, and current starts at "
            "the head. Then, for every node, we do four things, and the "
            "order of those four things is the whole algorithm. "
            "[[slnc 300]] "
            "One. Save current dot next into next hop. We have to, because "
            "we're about to destroy it. "
            "[[slnc 200]] "
            "Two. Point current dot next backwards, at previous. That's the "
            "flip. That's the only line that actually changes the list. "
            "[[slnc 200]] "
            "Three. Move previous forward to current. "
            "[[slnc 200]] "
            "Four. Move current forward to next hop, the one we saved. "
            "[[slnc 400]] "
            "Miss out step one and you've lost the rest of the list forever. "
            "There's no way back, because the arrow you just overwrote was "
            "the only reference to it. That is the classic bug here, and it "
            "is worth burning those four lines into your memory in that "
            "order."
        ),
    ),
    dict(
        key="05-flip",
        kind="list",
        title="What One Flip Actually Does",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D"], label="before",
                     above=[(1, "previous")], below=[(2, "current")],
                     back=(1,), nulled=(0,)),
                dict(values=["A", "B", "C", "D"], label="after",
                     above=[(2, "previous")], below=[(3, "current")],
                     back=(1, 2), nulled=(0,)),
            ],
            note="One arrow turned round. Nothing else in memory moved.",
        ),
        narration=(
            "And here's what one turn of that loop looks like on the actual "
            "chain. "
            "[[slnc 300]] "
            "Before, previous is on B and current is on C, and C's arrow "
            "still points forwards at D. "
            "[[slnc 300]] "
            "After, C's arrow has been turned round. It now points back at "
            "B. And both pointers have shuffled one place to the right. "
            "[[slnc 400]] "
            "Look at the boxes themselves, though. Not one of them moved. "
            "Nothing was allocated, nothing was copied. We changed a single "
            "reference. That's what in place really means, and it's why "
            "this costs O of one space no matter how big the list is."
        ),
    ),
    dict(
        key="06-extra",
        kind="bullets",
        title="So What's Different for a Slice?",
        body=[
            "The loop is identical. Three things change around it:",
            "",
            "1.  Walk to the node just BEFORE the slice, and hold on to it",
            "2.  Remember the node that STARTS the slice —",
            "     after the flip it becomes the slice's LAST node",
            "3.  Run the loop a fixed number of times: (to - from + 1)",
            "",
            "Then stitch both ends back on. That's the entire difference.",
        ],
        narration=(
            "So what changes when we only want a slice? "
            "[[slnc 300]] "
            "The loop, genuinely, does not change at all. Three things around "
            "it do. "
            "[[slnc 300]] "
            "First, we walk to the node just before the slice, and we hold on "
            "to it, because it's going to need a new arrow at the end. "
            "[[slnc 300]] "
            "Second, we remember the node that starts the slice. And this one "
            "is the bit people forget. Once you reverse a run of nodes, "
            "whatever was first becomes last. So that node is the one that "
            "will have to point at whatever comes after the slice. If you "
            "don't grab it before you start flipping, you'll never find it "
            "again. "
            "[[slnc 300]] "
            "And third, instead of looping until we fall off the end, we loop "
            "a fixed number of times. To, minus from, plus one. Exactly the "
            "length of the slice. "
            "[[slnc 300]] "
            "Then we stitch both ends back on. And that is the entire "
            "difference."
        ),
    ),
    dict(
        key="07-awkward",
        kind="quote",
        title="The Awkward Case",
        body=[
            "\"Walk to the node before the slice.\"",
            "",
            "But what if the slice starts at index 0?",
            "There is no node before it. The head itself has to change.",
            "",
            "The trick: put a temporary node in FRONT of the list.",
            "Now \"the node before the slice\" always exists,",
            "and the special case simply stops existing.",
            "",
            "— it's called a sentinel, or a dummy head",
        ],
        narration=(
            "But step one has a hole in it. "
            "[[slnc 300]] "
            "Walk to the node before the slice, I said. Fine. Unless the "
            "slice starts at index zero. Because then there isn't one. "
            "There's nothing before the head. And worse, the head itself has "
            "to change, because after the flip a different node is at the "
            "front. "
            "[[slnc 400]] "
            "Now the usual response is to write an if statement. If from is "
            "zero, do it this way, otherwise do it that way. And that works, "
            "but you've just doubled the number of paths through your code, "
            "and one of them is the one you'll forget to test. "
            "[[slnc 400]] "
            "So here's the trick instead. Put a temporary, throwaway node in "
            "front of the list. It holds no value and nobody outside ever "
            "sees it. But now the node before the slice always exists, even "
            "when the slice starts at zero. "
            "[[slnc 300]] "
            "The special case doesn't get handled. It stops existing. That "
            "node is called a sentinel, or a dummy head, and once you've "
            "noticed the pattern you'll start using it everywhere."
        ),
    ),
    dict(
        key="08-sentinel",
        kind="list",
        title="The Sentinel in Place",
        body=dict(
            rows=[dict(values=["•", "A", "B", "C", "D"], label="",
                       above=[(0, "sentinel")], below=[(0, "beforeSlice")],
                       highlight=(1, 2))],
            note="reverseBetween(0, 1): beforeSlice is the sentinel, not null.",
        ),
        narration=(
            "Here it is drawn out. The sentinel is that first box, and it "
            "just points at the real head. "
            "[[slnc 300]] "
            "Say we're reversing the slice from zero to one, so A and B. "
            "Before slice starts at the sentinel, and because from is zero we "
            "take no steps at all, so it stays there. Which is correct. The "
            "sentinel really is the node before the slice. "
            "[[slnc 400]] "
            "And at the very end, we read the real head straight back out of "
            "sentinel dot next. That line works whether the head changed or "
            "not, so we don't even have to ask the question. Then the "
            "sentinel goes out of scope and the garbage collector takes it "
            "away. It never existed as far as the rest of the program is "
            "concerned."
        ),
    ),
    dict(
        key="09-code",
        kind="code",
        title="The Whole Method",
        body="""public void reverseBetween(int from, int to) {
    checkSliceBounds(from, to);
    if (from == to) return;          // a one-node slice is already reversed

    Node<T> sentinel = new Node<>(null, head);

    Node<T> beforeSlice = sentinel;            // 1. walk to just before it
    for (int i = 0; i < from; i++) beforeSlice = beforeSlice.next;

    Node<T> sliceTail = beforeSlice.next;      // 2. first now, last later

    Node<T> previous = null;                   // 3. the ordinary loop, run a
    Node<T> current = sliceTail;               //    fixed number of times
    for (int i = 0; i <= to - from; i++) {
        Node<T> nextHop = current.next;
        current.next = previous;
        previous = current;
        current = nextHop;
    }

    beforeSlice.next = previous;               // 4. stitch both ends back on
    sliceTail.next = current;

    head = sentinel.next;                      // correct even when from == 0
    if (current == null) tail = sliceTail;
}""",
        narration=(
            "And here's the whole method. It looks like a lot, but you've "
            "already seen every part of it. "
            "[[slnc 300]] "
            "We check the bounds. We return early if the slice is a single "
            "node, because one node is already reversed. We make the "
            "sentinel. "
            "[[slnc 300]] "
            "Then step one, walk before slice forward from times. Step two, "
            "grab slice tail, the node that's first now and will be last "
            "later. Step three, the loop you already know, run exactly to "
            "minus from plus one times. "
            "[[slnc 400]] "
            "And step four is the stitching. Before slice now points at "
            "previous, which is the new first node of the slice. And slice "
            "tail, which is now the last node, points at current, which is "
            "whatever came after the slice. Those two lines are the ones "
            "worth reading twice. "
            "[[slnc 300]] "
            "Then we read the head back out of the sentinel. And if current "
            "came out null, the slice ran all the way to the end of the "
            "list, so the tail has moved and we update it. Size doesn't "
            "change, because reversing moves no nodes in or out."
        ),
    ),
    dict(
        key="10-trace",
        kind="list",
        title="Tracing reverseBetween(1, 3)",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D", "E"], label="flip 1",
                     above=[(1, "previous")], below=[(2, "current")],
                     back=(1,), nulled=(1,)),
                dict(values=["A", "B", "C", "D", "E"], label="flip 2",
                     above=[(2, "previous")], below=[(3, "current")],
                     back=(1, 2), nulled=(1,)),
                dict(values=["A", "B", "C", "D", "E"], label="flip 3",
                     above=[(3, "previous")], below=[(4, "current")],
                     back=(1, 2, 3), nulled=(1,)),
            ],
            note="previous is the new first node. current is what follows the slice.",
        ),
        narration=(
            "Let's actually run it. A B C D E, reversing one to three. "
            "[[slnc 300]] "
            "Before slice is A. Slice tail is B, because B starts the slice. "
            "[[slnc 300]] "
            "Flip one. B's arrow turns round and points at null. Previous is "
            "now B, current is now C. "
            "[[slnc 300]] "
            "Flip two. C points back at B. Previous is C, current is D. "
            "[[slnc 300]] "
            "Flip three. D points back at C. Previous is D, and current has "
            "moved on to E. "
            "[[slnc 400]] "
            "And that's the loop finished, three flips for a three node "
            "slice. Look at where the two pointers ended up, because this is "
            "the whole payoff. Previous is sitting on D, which is exactly the "
            "node that should now be first. And current is sitting on E, "
            "which is exactly the node that follows the slice. "
            "[[slnc 300]] "
            "The loop handed us both of the things we need to reconnect."
        ),
    ),
    dict(
        key="11-stitch",
        kind="list",
        title="Stitching It Back In",
        body=dict(
            rows=[dict(values=["A", "D", "C", "B", "E"], label="",
                       above=[(0, "beforeSlice")], below=[(3, "sliceTail")],
                       highlight=(1, 2, 3))],
            note="beforeSlice → previous, and sliceTail → current. Done.",
        ),
        narration=(
            "Two lines and we're finished. "
            "[[slnc 300]] "
            "Before slice, which is A, now points at previous, which is D. "
            "And slice tail, which is B, now points at current, which is E. "
            "[[slnc 400]] "
            "A, D, C, B, E. The slice is reversed, both neighbours are "
            "reattached, and not a single node was created or destroyed "
            "along the way. "
            "[[slnc 300]] "
            "And notice B. B started the slice and finished it. That's why we "
            "saved it right at the beginning, before any arrows moved. By the "
            "time the loop was done, there was no other way to find it."
        ),
    ),
    dict(
        key="12-without",
        kind="code",
        title="The Same Thing, Without a Sentinel",
        body="""// SPECIAL CASE 1: there is no node before the slice when from == 0
Node<T> beforeSlice = null;
if (from > 0) {
    beforeSlice = head;
    for (int i = 0; i < from - 1; i++) beforeSlice = beforeSlice.next;
}
Node<T> sliceTail = (beforeSlice == null) ? head : beforeSlice.next;

...  the exact same loop as before  ...

// SPECIAL CASE 2: re-attaching depends on whether beforeSlice exists
if (beforeSlice == null) {
    head = previous;
} else {
    beforeSlice.next = previous;
}""",
        narration=(
            "Now, the project ships the same algorithm written without a "
            "sentinel, purely so you can see what the sentinel was buying "
            "you. "
            "[[slnc 400]] "
            "Everything is identical except for two spots. At the top, before "
            "slice might not exist, so there's an if, and the loop bound "
            "quietly becomes from minus one instead of from. And at the "
            "bottom, reattaching depends on whether before slice exists, so "
            "there's another if. "
            "[[slnc 400]] "
            "Two branches. And in my experience those two branches are where "
            "practically every bug in this problem lives. The off by one in "
            "that loop bound in particular. "
            "[[slnc 300]] "
            "So both versions are correct, and both are in the repository "
            "with tests. But when you're writing this for real, or on a "
            "whiteboard with somebody watching, use the sentinel. Fewer "
            "paths, fewer bugs."
        ),
    ),
    dict(
        key="13-costs",
        kind="bullets",
        title="What It Costs",
        body=[
            "Time   O(to)   — one walk to the slice, then one pass over it.",
            "                 Worst case that's a single pass: O(n).",
            "",
            "Space  O(1)    — previous, current, nextHop, beforeSlice,",
            "                 sliceTail, and one sentinel. That's it,",
            "                 whether the list holds ten nodes or ten million.",
            "",
            "✓  reverse() is just this method called with (0, size - 1)",
            "✗  reversedBetweenCopy() is the O(n)-space alternative,",
            "     for when the original order still matters",
        ],
        narration=(
            "The cost. Time is O of to. We walk as far as the start of the "
            "slice, then we walk across the slice. In the worst case that's "
            "one pass over the whole list, so O of n. "
            "[[slnc 400]] "
            "Space is O of one, and this is the part worth defending in an "
            "interview. We use previous, current, next hop, before slice, "
            "slice tail, and one sentinel node. Six things. And it's six "
            "things whether the list holds ten nodes or ten million. That is "
            "what we bought by not copying. "
            "[[slnc 400]] "
            "Two more methods in the project worth knowing about. Reverse, "
            "with no arguments, just calls this one with zero and size minus "
            "one. Reversing everything is only the biggest possible slice. "
            "[[slnc 300]] "
            "And reversed between copy returns a new list and leaves the "
            "original alone. That one does cost O of n space, deliberately, "
            "and it's there for when the original order still matters. "
            "Sometimes that's the right trade. Just make it on purpose."
        ),
    ),
    dict(
        key="14-run",
        kind="console",
        title="Running It",
        body="""$ ./gradlew run

before                : [A -> B -> C -> D -> E]
reverseBetween(1, 3)  : [A -> D -> C -> B -> E]

reverseBetween(0, 2) -> [C -> B -> A -> D -> E]
reverseBetween(0, 4) -> [E -> D -> C -> B -> A]
reverseBetween(2, 3) -> [A -> B -> D -> C -> E]
reverseBetween(3, 3) -> [A -> B -> C -> D -> E]

beforeSlice = A   (must point at the new first node)
sliceTail   = B   (starts the slice, so it will END the slice)
flip 1   previous=B    current=C    reversed slice=B -> null
flip 2   previous=C    current=D    reversed slice=C -> B -> null
flip 3   previous=D    current=E    reversed slice=D -> C -> B -> null
stitch  beforeSlice(A) -> D
stitch  sliceTail(B) -> E
result  A -> D -> C -> B -> E -> null""",
        narration=(
            "Let's run it. "
            "[[slnc 300]] "
            "The demo reverses every single possible slice of A B C D E, so "
            "you can see the shape of it. Zero to two flips the front. Zero "
            "to four reverses everything. Two to three swaps a neighbouring "
            "pair. And three to three does nothing at all, because a one node "
            "slice is already reversed. "
            "[[slnc 400]] "
            "And then at the bottom, it prints the trace we just walked "
            "through by hand. Before slice, slice tail, the three flips, the "
            "two stitches, and the result. "
            "[[slnc 300]] "
            "It runs on your own types too. The demo does the same thing to a "
            "list of integers and to a list of student objects, and it never "
            "looks inside a value. It only ever moves arrows."
        ),
    ),
    # ------------------------------------------------------------------
    # The live walkthrough of docs/animation.html.
    #
    # These scenes are screenshots of the animation actually running, taken
    # by capture_animation.mjs: `shot` says which operation, which step and
    # which part of the page to frame. Nothing here is redrawn by
    # make_slides.py, so what the viewer sees is what the tool really does.
    # ------------------------------------------------------------------
    dict(
        key="15-anim-open",
        kind="shot",
        title="The Animation, Running",
        shot=dict(op="reverseBetween", arg="1,3", step=1, region="tour"),
        narration=(
            "Everything we've just done on paper, you can run for yourself, "
            "in a browser. "
            "[[slnc 300]] "
            "In the repository there's a file called animation dot h t m l, "
            "in the docs folder. Double-click it. There's nothing to install, "
            "no server, and no build step. "
            "[[slnc 400]] "
            "Down the left is every operation the list can do. In the middle "
            "is the list itself, drawn as boxes and arrows. And underneath "
            "is the real source code, with the line that's currently running "
            "highlighted as it goes."
        ),
    ),
    dict(
        key="16-anim-controls",
        kind="shot",
        title="Driving It",
        shot=dict(op="reverseBetween", arg="1,3", step=1, region="controls"),
        narration=(
            "Reverse between is the operation selected at the top. "
            "[[slnc 300]] "
            "The list contents are yours to change — that box takes any "
            "comma separated values you like — and the argument box holds the "
            "two indexes, one and three. "
            "[[slnc 400]] "
            "Play runs the whole thing at whatever speed the slider says. "
            "Step walks you one statement forward, step back takes you one "
            "statement back, and the pill on the right tells you where you "
            "are. Thirty three steps, for this run."
        ),
    ),
    dict(
        key="17-anim-walk",
        kind="shot",
        title="Watching the Walk",
        shot=dict(op="reverseBetween", arg="1,3", step=8, region="stage"),
        narration=(
            "A few steps in, and here's the walk we talked about. "
            "[[slnc 300]] "
            "The purple flag is sitting on A, the node immediately in front "
            "of the slice, and the blue band across the middle is the slice "
            "we're allowed to touch. Everything outside that band has to come "
            "out of this untouched. "
            "[[slnc 400]] "
            "And look at the dashed box at the very front, the one with "
            "nothing in it. That's the sentinel. It's why the purple flag has "
            "somewhere to stand, even when the slice starts at the head."
        ),
    ),
    dict(
        key="18-anim-flip",
        kind="shot",
        title="The First Flip, Live",
        shot=dict(op="reverseBetween", arg="1,3", step=14, region="stage"),
        narration=(
            "Press step a few more times and you get the first flip. "
            "[[slnc 300]] "
            "B's arrow has turned round. It used to point at C, and now it "
            "curls back on itself and points at null — that's the orange "
            "arrow. Orange means an arrow that's already been flipped. "
            "[[slnc 400]] "
            "The note underneath says what just happened, in plain English, "
            "and it does that at every single one of the thirty three steps. "
            "So if you lose the thread, the animation will tell you where you "
            "are."
        ),
    ),
    dict(
        key="19-anim-code",
        kind="shot",
        title="The Code, in Step",
        shot=dict(op="reverseBetween", arg="1,3", step=14, region="code"),
        narration=(
            "Now scroll down, while it's still on that step. "
            "[[slnc 300]] "
            "This is the real method, straight out of the source file, and "
            "the highlighted row is the exact statement that produced the "
            "picture we were just looking at. The flip in the diagram, and "
            "the flip in the code. "
            "[[slnc 400]] "
            "Step forward and the highlight moves with it. That's the part "
            "that makes this worth your time: you're not reading the code and "
            "imagining the effect, you're watching both at once."
        ),
    ),
    dict(
        key="20-anim-vars",
        kind="shot",
        title="Every Pointer, Every Step",
        shot=dict(op="reverseBetween", arg="1,3", step=14, region="vars"),
        narration=(
            "On the left, under Pointers, is the state of every variable at "
            "this instant. "
            "[[slnc 300]] "
            "Before slice, slice tail, previous, current and next hop — and "
            "underneath them the list's own head, tail and size, so you can "
            "check they're still right. "
            "[[slnc 400]] "
            "It's a debugger view, without the debugger. If you ever lose "
            "track of which pointer is standing where, and everybody does the "
            "first few times, this little table is the answer."
        ),
    ),
    dict(
        key="21-anim-stitch",
        kind="shot",
        title="The Stitches, Live",
        shot=dict(op="reverseBetween", arg="1,3", step=29, region="stage"),
        narration=(
            "And here are the two stitches. "
            "[[slnc 300]] "
            "A's arrow swings across to D, the slice's new first node. Then "
            "B's arrow reaches forward to E, the first node after the slice. "
            "You can see both of them crossing over the middle of the "
            "drawing, because the nodes they now point at are no longer "
            "their neighbours on screen. "
            "[[slnc 400]] "
            "When both of those are done the list is whole again — and A and "
            "E, the two nodes outside the band, are exactly where they "
            "started. Nothing outside the slice ever moved."
        ),
    ),
    dict(
        key="22-anim-nosentinel",
        kind="shot",
        title="The Special Case, Out Loud",
        shot=dict(op="reverseBetweenWithoutSentinel", arg="0,2", step=4,
                  region="stage"),
        narration=(
            "This next one is the reason I'd point you at the animation at "
            "all. "
            "[[slnc 300]] "
            "Pick the second operation, the same algorithm written without a "
            "sentinel, and set the slice to start at index zero. "
            "[[slnc 400]] "
            "The animation says it out loud: special case. The slice starts "
            "at the head, so there's no node in front of it, before slice "
            "stays null — and the code has to keep remembering that, all the "
            "way to the end. Step through both versions and the sentinel "
            "stops being a trick you memorised. It's just the version with "
            "fewer branches."
        ),
    ),
    dict(
        key="23-anim-try",
        kind="shot",
        title="Go and Break It",
        shot=dict(op="reverseBetween", arg="1,3", step=33, region="stage"),
        narration=(
            "Thirty three steps later, there it is. A, D, C, B, E. "
            "[[slnc 400]] "
            "So go and play with it. Put your own values in the box. Try a "
            "slice of a single node, and watch it do nothing. Try a slice "
            "that runs to the very end, and watch the tail get fixed. The "
            "left and right arrow keys step, and the space bar plays. "
            "[[slnc 300]] "
            "Break it on purpose. That's the fastest way I know to stop being "
            "afraid of pointer code."
        ),
    ),
    dict(
        key="24-wrap",
        kind="quote",
        title="Two Sentences to Keep",
        body=[
            "Save the node that starts the slice —",
            "after the flip, it's the one that ends it.",
            "",
            "The trick: when a special case is \"there's nothing before this\",",
            "put something before it.",
            "",
            "— a sentinel turns two code paths into one",
        ],
        narration=(
            "So, two things to take away. "
            "[[slnc 300]] "
            "The first is about this problem. Save the node that starts the "
            "slice, before you touch anything. After the flip it's the node "
            "that ends the slice, and it's the one that has to point at "
            "whatever follows. Grab it early, or you'll lose it. "
            "[[slnc 400]] "
            "The second is much bigger than this problem. When your awkward "
            "case is, there's nothing before this one, the fix is very often "
            "to put something before it. A sentinel turns two code paths into "
            "one. "
            "[[slnc 300]] "
            "You'll see the same idea in merging two lists, in removing the "
            "nth node from the end, in partitioning a list, and all over real "
            "library code. Once you've spotted it, you'll spot it everywhere."
        ),
    ),
    dict(
        key="25-outro",
        kind="outro",
        title="Thanks for Watching",
        body=[
            "Source code, tests, notes and an interactive animation",
            "are all in the repository.",
            "",
            "Got a problem you'd like next? Leave a comment.",
        ],
        narration=(
            "And that's reversing part of a linked list, in place, with a "
            "sentinel. If you got something out of this, do give it a thumbs "
            "up, and subscribe. It genuinely helps the channel, and it's what "
            "makes more of these possible. "
            "[[slnc 300]] "
            "And if there's a problem you'd like me to cover next, drop it in "
            "the comments. I read every one. All the source code, the tests, "
            "the written notes and an interactive animation are in the "
            "repository. "
            "[[slnc 300]] "
            "Thanks for watching, and I'll see you in the next one."
        ),
    ),
]

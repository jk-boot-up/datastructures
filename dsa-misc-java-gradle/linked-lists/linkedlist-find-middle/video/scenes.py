"""Slide content and narration for the Find the Middle video.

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
        title="Find the Middle of a Linked List",
        body=[],
        narration=(
            "Hello, and welcome. This one is written and presented by "
            "Jayasekhar Konduru. [[slnc 300]] "
            "Today we're finding the middle of a linked list. And I know how "
            "that sounds. It sounds like a five second problem. But there's a "
            "genuinely lovely trick hiding in it, one that turns up again and "
            "again in interviews and in real code, and by the end of this "
            "you'll not just know it, you'll know exactly why it works."
        ),
    ),
    dict(
        key="02-what",
        kind="list",
        title="What We're Working With",
        body=dict(
            rows=[dict(values=["A", "B", "C", "D", "E"], label="head")],
            note="No indexes. No length. Just: here's a node, and here's the next one.",
        ),
        narration=(
            "First, let's be clear about what a linked list actually is. "
            "[[slnc 200]] "
            "Each box here is a node. And a node holds two things. A value, "
            "and a reference to the next node. That's it. The last one points "
            "at nothing, which is how we know we've reached the end. "
            "[[slnc 400]] "
            "Now here's the part that matters today. There are no indexes. "
            "You can't say, give me element number seven. With an array you "
            "could, because an array sits in one continuous block of memory, "
            "so the machine can just do arithmetic and jump straight there. "
            "A linked list is scattered. The only way to reach the seventh "
            "node is to start at the head, and follow next, seven times."
        ),
    ),
    dict(
        key="03-problem",
        kind="bullets",
        title="The Problem",
        body=[
            "Give me the value in the middle node.",
            "",
            "✗ You don't get an index",
            "✗ You don't get told the length",
            "✗ You can't walk backwards — next only points forwards",
            "",
            "And if the list has an even number of nodes,",
            "there are two middles. Which one?",
        ],
        narration=(
            "So, the problem. Somebody hands you the head of a list, and asks "
            "for the value sitting in the middle. "
            "[[slnc 300]] "
            "You don't get an index. You aren't told how long it is. And you "
            "can't walk backwards, because next only ever points forwards. "
            "Once you've moved past a node, it's gone, unless you kept hold "
            "of it yourself. "
            "[[slnc 400]] "
            "And there's one more wrinkle. If the list has an even number of "
            "nodes, there isn't a middle. There are two. So we have to pick "
            "a rule, and stick to it. In this project, and in pretty much "
            "every textbook version of this problem, we return the second of "
            "the two. Four nodes, A B C D? The answer is C. Hold on to that, "
            "we'll come back to it."
        ),
    ),
    dict(
        key="04-obvious",
        kind="code",
        title="The Obvious Way — Count, Then Walk",
        body="""public T findMiddleTwoPass() {
    requireNonEmpty();

    int count = 0;
    for (Node<T> cursor = head; cursor != null; cursor = cursor.next) {
        count++;                    // pass 1: count the nodes
    }

    Node<T> cursor = head;
    for (int i = 0; i < count / 2; i++) {
        cursor = cursor.next;       // pass 2: walk to the middle
    }
    return cursor.value;
}""",
        narration=(
            "Now, the obvious answer. And I want to be really clear, this is "
            "a good answer. It's the one most people write, and there is "
            "nothing wrong with it. "
            "[[slnc 300]] "
            "You walk the whole list once, counting as you go. Now you know "
            "the length. Then you go back to the head, and walk half that "
            "many steps. And there's your middle. "
            "[[slnc 400]] "
            "Notice the count divided by two, using integer division. Five "
            "nodes, five over two is two, so we take two steps from the head "
            "and land on the third node. Four nodes, four over two is two, "
            "two steps, and we land on C. The second of the two middles, "
            "exactly like we said. "
            "[[slnc 300]] "
            "The cost? We touched every node twice. Two passes. About two n "
            "steps."
        ),
    ),
    dict(
        key="05-cheat",
        kind="code",
        title="The Cheat — If You Already Kept the Size",
        body="""public T findMiddleFromSize() {
    requireNonEmpty();

    Node<T> cursor = head;
    for (int i = 0; i < size / 2; i++) {
        cursor = cursor.next;
    }
    return cursor.value;
}

// `size` is a field. addFirst, addLast, removeAt and friends
// keep it up to date, so it costs nothing to read.""",
        narration=(
            "And before we get clever, let's be honest about something. If "
            "you already know the length, this is a non problem. "
            "[[slnc 300]] "
            "Our list class keeps a size field. Every add bumps it up, every "
            "remove knocks it down. So we can skip the counting pass entirely "
            "and just walk half way. Half a pass. Zero point five n. That is "
            "the fastest of the three, and it isn't close. "
            "[[slnc 400]] "
            "So why aren't we done? Because you very often don't have that. "
            "Somebody hands you a bare node from some other library. You're "
            "reading records off a network stream and there's no length "
            "header. You've got an iterator you can only go through once. "
            "In all of those, you can't count first, because counting means "
            "consuming the thing. "
            "[[slnc 300]] "
            "So. Can we find the middle in one pass, without ever knowing "
            "the length? "
            "[[slnc 200]] "
            "Yes. And this is the good bit."
        ),
    ),
    dict(
        key="06-race",
        kind="quote",
        title="The Idea — Run a Race",
        body=[
            "Send two runners down the list at the same time.",
            "",
            "slow moves one node per turn",
            "fast moves two nodes per turn",
            "",
            "The trick: fast covers the list in half the turns.",
            "So when fast reaches the end,",
            "slow is standing exactly half way.",
            "",
            "— the tortoise and the hare, minus the nap",
        ],
        narration=(
            "Here's the idea. Instead of one pointer walking the list, we "
            "send two. At the same time. "
            "[[slnc 300]] "
            "The first one, we'll call it slow, moves one node per turn. The "
            "second one, fast, moves two nodes per turn. Twice the speed. "
            "[[slnc 400]] "
            "And now just think about that for a second. If fast is moving "
            "twice as quickly, then it reaches the end of the list in half "
            "the number of turns. And slow has been walking that entire time, "
            "at one node per turn. So when fast runs out of list, how far has "
            "slow got? "
            "[[slnc 300]] "
            "Exactly half way. The middle. Without anybody ever counting "
            "anything. "
            "[[slnc 400]] "
            "It's the tortoise and the hare, and yes, that is genuinely what "
            "this technique is called. Although in our version the hare "
            "doesn't stop for a nap, which rather ruins the moral of the "
            "story."
        ),
    ),
    dict(
        key="07-code",
        kind="code",
        title="The Whole Thing, in Six Lines",
        body="""public T findMiddle() {
    requireNonEmpty();

    Node<T> slow = head;
    Node<T> fast = head;

    while (fast != null && fast.next != null) {
        slow = slow.next;           // tortoise: one step
        fast = fast.next.next;      // hare: two steps
    }
    return slow.value;
}""",
        narration=(
            "And here it is. That's the whole thing. "
            "[[slnc 300]] "
            "Both pointers start at the head. Then we loop. Slow takes one "
            "step. Fast takes two. Over and over, until fast can't take two "
            "steps any more. And when that happens, we return whatever slow "
            "is standing on. "
            "[[slnc 400]] "
            "Look at that while condition, because it's carrying more weight "
            "than it looks. Fast not equal to null handles the even length "
            "case, where fast lands exactly on the end. Fast dot next not "
            "equal to null handles the odd case, where fast lands on the last "
            "node with nothing after it. "
            "[[slnc 300]] "
            "And the order matters. Java checks the left side first, and if "
            "fast is already null it stops right there and never evaluates "
            "the right side. Swap those two around, and you'll get a null "
            "pointer exception on every even length list. Genuinely, that is "
            "the single most common way people get this wrong."
        ),
    ),
    dict(
        key="08-trace",
        kind="list",
        title="Watch It Run — Five Nodes",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D", "E"], slow=0, fast=0,
                     label="step 0", colour=(148, 163, 184)),
                dict(values=["A", "B", "C", "D", "E"], slow=1, fast=2,
                     label="step 1", colour=(148, 163, 184)),
                dict(values=["A", "B", "C", "D", "E"], slow=2, fast=4,
                     label="step 2", colour=(148, 163, 184)),
            ],
            note="fast can't take two more steps → stop. slow is on C.",
        ),
        narration=(
            "Let's actually watch it. Five nodes, A through E. "
            "[[slnc 300]] "
            "Step zero. Both runners are on A. Fast isn't null, and fast dot "
            "next is B, so we go. "
            "[[slnc 300]] "
            "Step one. Slow moves to B. Fast moves two, so it's on C. "
            "[[slnc 300]] "
            "Step two. Slow moves to C. Fast moves two again, and lands on E, "
            "the last node. "
            "[[slnc 400]] "
            "Now we check the condition again. Fast is on E, so it isn't "
            "null. But fast dot next? That's nothing. E is the end. So the "
            "loop stops, and we return what slow is holding. Which is C. "
            "[[slnc 300]] "
            "The middle of A B C D E. Two nodes on the left, two on the "
            "right. That's right."
        ),
    ),
    dict(
        key="09-even",
        kind="list",
        title="And With an Even Number",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D"], slow=0, fast=0,
                     label="step 0", colour=(148, 163, 184)),
                dict(values=["A", "B", "C", "D"], slow=1, fast=2,
                     label="step 1", colour=(148, 163, 184)),
                dict(values=["A", "B", "C", "D"], slow=2,
                     label="step 2", colour=(148, 163, 184)),
            ],
            note="fast is null → stop. slow is on C — the SECOND middle.",
        ),
        narration=(
            "Now the even case. Four nodes, A B C D. "
            "[[slnc 300]] "
            "Step zero, both on A. Step one, slow's on B, fast is on C. "
            "[[slnc 300]] "
            "Step two. Slow moves to C. And fast tries to take two steps from "
            "C. One step gets it to D. The second step takes it past D, to "
            "nothing. So fast is now null. It's fallen off the end of the "
            "list. "
            "[[slnc 400]] "
            "And that's fine, that's exactly what the first half of our "
            "condition is for. Fast is null, the loop stops, and we return C. "
            "[[slnc 300]] "
            "So with four nodes we get C, the second of the two middles, not "
            "B. And that falls straight out of the algorithm, we didn't have "
            "to add anything for it. If you needed the first middle instead, "
            "you'd start fast one node further along, at head dot next. But "
            "pick a rule, write it in the javadoc, and test it. Nothing about "
            "this is obvious to whoever reads your code next."
        ),
    ),
    dict(
        key="10-edges",
        kind="bullets",
        title="The Edges — Where It Would Break",
        body=[
            "✓  One node        [A]         → A",
            "     the loop never runs; slow never moves",
            "",
            "✓  Two nodes       [A -> B]    → B",
            "     one turn, then fast is null",
            "",
            "✓  Empty list      []          → NoSuchElementException",
            "     asked for explicitly, before either pointer is set",
        ],
        narration=(
            "Let's poke at the edges, because that's where this kind of code "
            "usually falls over. "
            "[[slnc 300]] "
            "One single node. Fast is on A, and fast dot next is null, so the "
            "loop body never runs at all. Slow never moves. We return A. "
            "Which is correct, and notice we got that for free. "
            "[[slnc 400]] "
            "Two nodes. One turn, slow goes to B, fast goes past the end and "
            "becomes null. We return B. The second node, again. "
            "[[slnc 400]] "
            "And the empty list. Now here we do have to do something, because "
            "there is no sensible middle of nothing. So the method starts by "
            "checking, and throws a no such element exception with a message "
            "that says the list is empty. "
            "[[slnc 300]] "
            "And please do that, rather than returning null. Null just moves "
            "the crash somewhere else, somewhere further away, where it's "
            "much harder to work out what actually went wrong."
        ),
    ),
    dict(
        key="11-costs",
        kind="bullets",
        title="What Each One Costs",
        body=[
            "   method                    steps        passes",
            "   findMiddleFromSize()      ~0.5n        needs a stored size",
            "   findMiddle()              ~1.5n        one",
            "   findMiddleTwoPass()       ~2n          two",
            "",
            "All three: O(n) time, O(1) extra space.",
            "",
            "The race wins where it's the only one that fits:",
            "when nobody knows the length yet.",
        ],
        narration=(
            "So let's count the actual work, because there's a nice surprise "
            "here. "
            "[[slnc 300]] "
            "The cached size version walks half the list. Zero point five n. "
            "The two pass version walks the whole thing, then half of it "
            "again. Two n. And our race? Slow walks half, and fast walks the "
            "whole list. Add those together and you get about one and a half "
            "n. "
            "[[slnc 400]] "
            "Which means, and this catches people out, the one pass solution "
            "does more work than the cached one. Being clever isn't "
            "automatically being fast. "
            "[[slnc 300]] "
            "In big O terms all three are identical anyway. O of n time, and "
            "O of one extra space, because two pointers is two pointers no "
            "matter how long the list gets. "
            "[[slnc 400]] "
            "So the race doesn't win on speed. It wins on what it needs. It's "
            "the only one of the three that works when nobody knows the "
            "length, and can't afford to find out."
        ),
    ),
    dict(
        key="12-where",
        kind="bullets",
        title="Where This Trick Turns Up Again",
        body=[
            "Once you've seen two pointers at different speeds, you'll see it in:",
            "",
            "•  Cycle detection — if there's a loop, fast laps slow and they meet",
            "•  Is this list a palindrome? — split at the middle, reverse, compare",
            "•  Reordering a list — first half interleaved with the second",
            "•  Merge sort on a list — split in half without counting",
            "•  Nth node from the end — same idea, fixed gap instead of speed",
        ],
        narration=(
            "And this is why it's worth your time, because finding the middle "
            "is really just the friendly introduction. "
            "[[slnc 300]] "
            "Cycle detection. If a list loops back on itself, fast will "
            "eventually lap slow, and the two will land on the same node. "
            "If they meet, there's a cycle. If fast reaches the end, there "
            "isn't. Same two pointers. "
            "[[slnc 300]] "
            "Checking whether a list reads the same forwards and backwards. "
            "Find the middle, reverse the second half, compare. "
            "[[slnc 300]] "
            "Merge sort on a linked list, where you need to split it in two "
            "without knowing the length. Reordering. And the nth node from "
            "the end, which is the same shape again, except the two pointers "
            "move at the same speed with a fixed gap between them. "
            "[[slnc 400]] "
            "So learn the pattern, not the method. That's the thing that "
            "pays you back."
        ),
    ),
    dict(
        key="13-run",
        kind="console",
        title="Running It",
        body="""$ ./gradlew run

odd  [A -> B -> C -> D -> E]   findMiddle() -> C
even [A -> B -> C -> D]        findMiddle() -> C   (the SECOND middle)

list                       findMiddle  TwoPass  FromSize
[A]                        A           A        A
[A -> B]                   B           B        B
[A -> B -> C]              B           B        B
[A -> B -> C -> D]         C           C        C
[A -> B -> C -> D -> E]    C           C        C
[A -> B -> C -> D -> E -> F]  D        D        D

step 0   slow=A    fast=A
step 1   slow=B    fast=C
step 2   slow=C    fast=E
fast ran out of room for two more steps -- slow is the answer: C""",
        narration=(
            "Let's run the project. "
            "[[slnc 300]] "
            "It builds lists of every length from one node up to eight, and "
            "asks all three methods for the middle of each. And every single "
            "row agrees. Three completely different amounts of work, one "
            "answer. "
            "[[slnc 400]] "
            "Look at the two node row. All three say B, the second node. And "
            "the four node row, all three say C. That rule about even lists "
            "isn't something we bolted on, it's just what these methods do. "
            "[[slnc 400]] "
            "And at the bottom, there's the race printed out step by step, "
            "so you can watch slow and fast pull apart. It works on your own "
            "types too, by the way. The demo runs it over a list of students "
            "and hands back a whole student object, because the list is "
            "generic. It never looks inside the values. It only ever follows "
            "next."
        ),
    ),
    dict(
        key="14-wrap",
        kind="quote",
        title="One Sentence to Keep",
        body=[
            "If you can't measure the list,",
            "let a second pointer measure it for you.",
            "",
            "In plain language: one pointer at double speed",
            "is a length counter you never have to read.",
        ],
        narration=(
            "So, to wrap up. If you know the length, use it. Walk half way "
            "and go home. That's the fastest thing you can do, and there's no "
            "prize for making it complicated. "
            "[[slnc 400]] "
            "But when you don't know the length, and you can't afford a "
            "second pass to find out, send two pointers instead of one. "
            "[[slnc 300]] "
            "And here's the sentence I'd keep. If you can't measure the list, "
            "let a second pointer measure it for you. A pointer moving at "
            "double speed is a length counter that you never actually have to "
            "read."
        ),
    ),
    dict(
        key="15-outro",
        kind="outro",
        title="Thanks for Watching",
        body=[
            "Source code, notes and an interactive animation",
            "are all in the repository.",
            "",
            "Got a data structure you'd like next? Leave a comment.",
        ],
        narration=(
            "And that's finding the middle of a linked list. If you got "
            "something out of this, do give it a thumbs up, and subscribe. "
            "It genuinely helps the channel, and it's what makes more of "
            "these possible. "
            "[[slnc 300]] "
            "And if there's a data structure or an algorithm you'd like me to "
            "cover next, drop it in the comments. I read every one. All the "
            "source code, the written notes and an interactive animation are "
            "in the repository. "
            "[[slnc 300]] "
            "Thanks for watching, and I'll see you in the next one."
        ),
    ),
]

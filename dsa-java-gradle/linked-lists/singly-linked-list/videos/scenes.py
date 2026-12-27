"""Slide content and narration for the Singly Linked List video.

Each scene is one slide plus the words spoken over it. They live together
so they cannot drift apart.

The narration is written to be *spoken*, not read: contractions, short
sentences, and the odd aside. `[[slnc NNN]]` inserts NNN milliseconds of
silence where a person would draw breath — it is an instruction to the
`say` command, not a word, and `make_subtitles.py` strips it out.

Two rules this script is held to. No line numbers, spoken or written: a
number means nothing to a viewer and drifts the moment the file is edited.
And no technology *versions*: the video says Java, Gradle, JUnit, Lombok,
never a release number, because the release will change and none of the
teaching will.
"""

SCENES = [
    dict(
        key="01-poster",
        kind="poster",
        title="Singly Linked List",
        body=[],
        narration=(
            "Hello, and welcome. This one is written and presented by "
            "Jayasekhar Konduru. [[slnc 300]] "
            "Today we're building a singly linked list from nothing, and "
            "we're going to understand it properly. "
            "[[slnc 300]] "
            "What the structure actually is. What every operation on it "
            "costs, and why. Where it beats the array list you probably "
            "reach for by default, and where it loses badly. "
            "[[slnc 300]] "
            "No prior knowledge assumed. If you've never met a linked list "
            "before, start here, you'll be fine."
        ),
    ),
    dict(
        key="02-what",
        kind="list",
        title="What a Linked List Actually Is",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D"], label="head →"),
            ],
            note="Four separate objects. The only thing holding them together is the arrows.",
        ),
        narration=(
            "So let's start with the thing itself. "
            "[[slnc 300]] "
            "A singly linked list is a chain of little objects. We call each "
            "one a node. And a node holds exactly two things. One element, "
            "the value you actually care about, and one arrow pointing at "
            "the node that comes after it. "
            "[[slnc 400]] "
            "That's it. That's the whole structure. "
            "[[slnc 300]] "
            "The list itself is almost nothing. It just remembers where the "
            "first node is. We call that the head. And the last node's arrow "
            "points at nothing at all, which in Java means null, and that's "
            "how you know you've reached the end. "
            "[[slnc 400]] "
            "Now here's the part that matters. These four nodes are four "
            "separate objects, sitting wherever the memory allocator "
            "happened to put them. They are not side by side. They are not "
            "numbered. There is no index anywhere in this picture. The only "
            "thing that connects them is those arrows."
        ),
    ),
    dict(
        key="03-consequence",
        kind="quote",
        title="One Fact Explains Everything",
        body=[
            "The only way to reach the fifth element is to start at the",
            "head and follow four arrows.",
            "",
            "The trick is that every cost in this class follows from that:",
            "",
            "Anything that happens at a node you are already standing on is O(1).",
            "Anything that has to find a node first is O(n).",
            "",
            "— and that is the entire complexity story",
        ],
        narration=(
            "And that one fact explains absolutely everything else in this "
            "video, so it's worth saying slowly. "
            "[[slnc 400]] "
            "The only way to reach the fifth element is to start at the head "
            "and follow four arrows. There is no shortcut. You cannot jump. "
            "[[slnc 400]] "
            "So every cost in this data structure falls out of that one "
            "sentence. If you're already standing on the right node, the "
            "work is constant time, order one, because it's just a couple of "
            "assignments. If you have to go and find the node first, you pay "
            "for the walk, and that's linear, order n. "
            "[[slnc 400]] "
            "Every single complexity number we look at today is one of those "
            "two cases. Honestly, if you remember nothing else, remember "
            "this slide."
        ),
    ),
    dict(
        key="04-vs-array",
        kind="bullets",
        title="Against the Array You Already Know",
        body=[
            "An array list keeps everything side by side in one block of memory.",
            "",
            "✓ array list: jump straight to any position, no walking",
            "✗ array list: inserting at the front shifts every element right",
            "",
            "✓ linked list: add or remove at the front with no shifting at all",
            "✗ linked list: reaching position i means following i arrows",
            "",
            "Neither one is faster. They fail in opposite directions.",
        ],
        narration=(
            "Let's put it next to the thing you already use. "
            "[[slnc 300]] "
            "An array list keeps all its elements side by side, in one block "
            "of memory. That's why it can jump straight to any position. "
            "Position seven is just the start plus seven slots along. It "
            "doesn't walk anywhere. "
            "[[slnc 400]] "
            "But that same layout is what makes inserting at the front "
            "expensive. There's no room at the front, so every single "
            "element has to shuffle one place to the right to make a gap. "
            "[[slnc 400]] "
            "The linked list is the exact mirror image. Adding at the front "
            "is three statements and nothing moves, because nothing has to "
            "be next to anything. But reaching position seven means "
            "following seven arrows, every time. "
            "[[slnc 400]] "
            "So neither structure is faster than the other. They fail in "
            "opposite directions. And picking one is really just a question "
            "of which of those two things your program spends its time "
            "doing."
        ),
    ),
    dict(
        key="05-node",
        kind="code",
        title="The Node, in Code",
        body=(
            "class Node<T> {\n"
            "\n"
            "    T value;        // the element this node holds\n"
            "    Node<T> next;   // the node after it, or null at the end\n"
            "\n"
            "    Node(T value) {\n"
            "        this.value = value;\n"
            "    }\n"
            "}"
        ),
        narration=(
            "Here's the node, in code, and it really is this small. "
            "[[slnc 300]] "
            "A value, and a reference to the next node. The value can be any "
            "type at all, and we'll come back to how that works later. "
            "[[slnc 400]] "
            "Notice what isn't here. There's no index, no position, no "
            "back-pointer to the node before. A node genuinely does not know "
            "where it sits in the list, and it cannot look backwards. "
            "[[slnc 400]] "
            "Hold on to that second one. Half the awkward moments later in "
            "this video come from a node not being able to see the node "
            "behind it."
        ),
    ),
    dict(
        key="06-fields",
        kind="code",
        title="The List, in Code",
        body=(
            "public class SinglyLinkedList<T> implements Iterable<T> {\n"
            "\n"
            "    private Node<T> head;   // first node, null when empty\n"
            "    private Node<T> tail;   // last node — a cache, so addLast is O(1)\n"
            "    private int size;       // cached count, so size() is O(1)\n"
            "\n"
            "    ...\n"
            "}"
        ),
        narration=(
            "And here's the list. Three fields, and they do all the work. "
            "[[slnc 300]] "
            "Head is the first node, or null when the list is empty. "
            "[[slnc 300]] "
            "Tail is the last node. Now, tail is a cache. A strict textbook "
            "singly linked list doesn't have one, and everything would still "
            "work without it. What it buys us is appending to the end in "
            "constant time instead of walking the whole chain to find the "
            "end first. "
            "[[slnc 400]] "
            "Size is the same idea. We keep a running count, so asking how "
            "long the list is doesn't mean counting the nodes. "
            "[[slnc 400]] "
            "I'm flagging both of these as caches deliberately, because "
            "wherever they change the complexity story, we'll say so out "
            "loud rather than quietly taking the credit for it."
        ),
    ),
    dict(
        key="07-addfirst",
        kind="list",
        title="Adding at the Front",
        body=dict(
            rows=[
                dict(values=["A", "B", "C"], label="before",
                     above=[(0, "head")]),
                dict(values=["X", "A", "B", "C"], label="after",
                     above=[(0, "head")], highlight=(0,)),
            ],
            note="Nothing moved. One new node, one arrow, one reassignment.",
        ),
        narration=(
            "Right, let's put something in. Adding at the front. "
            "[[slnc 300]] "
            "This is the operation the linked list wins outright, so watch "
            "what actually happens. "
            "[[slnc 300]] "
            "We make a new node holding X. We point its arrow at whatever "
            "the head currently is, which is A. And then we say the new node "
            "is the head. "
            "[[slnc 400]] "
            "That's the whole thing. Three statements, and not one existing "
            "node moved, or was copied, or even noticed. A, B and C are "
            "sitting exactly where they were. "
            "[[slnc 400]] "
            "Compare that with an array list, which would have to shift "
            "every element one slot to the right first. On a list of a "
            "million elements, that's a million moves against our three "
            "statements."
        ),
    ),
    dict(
        key="08-addfirst-code",
        kind="code",
        title="addFirst, and the Empty-List Case",
        body=(
            "public void addFirst(T value) {\n"
            "    Node<T> fresh = new Node<>(value);\n"
            "    fresh.next = head;      // new node points at the old first node\n"
            "    head = fresh;           // ... and becomes the new first node\n"
            "    if (tail == null) {     // list was empty: the one node is also the tail\n"
            "        tail = fresh;\n"
            "    }\n"
            "    size++;\n"
            "}"
        ),
        narration=(
            "And there it is in the source. "
            "[[slnc 300]] "
            "Make the node. Point it at the old head. Become the new head. "
            "[[slnc 400]] "
            "The order of those two middle statements matters, by the way. "
            "If you reassign head first, you've just thrown away the only "
            "reference to the rest of the list, and it's gone. That pattern "
            "of saving what you're about to overwrite comes back with a "
            "vengeance when we reverse the list. "
            "[[slnc 400]] "
            "There's one small bit of housekeeping. If the list was empty, "
            "then this new node isn't just the first node, it's also the "
            "last one, so tail has to point at it too. "
            "[[slnc 300]] "
            "The empty list and the one-element list are where linked list "
            "bugs live. Every method in this class thinks about them "
            "explicitly."
        ),
    ),
    dict(
        key="09-addlast",
        kind="code",
        title="addLast, and What the Tail Cache Buys",
        body=(
            "public void addLast(T value) {\n"
            "    Node<T> fresh = new Node<>(value);\n"
            "    if (tail == null) {     // empty list: the new node is both head and tail\n"
            "        head = fresh;\n"
            "    } else {\n"
            "        tail.next = fresh;  // old last node now points at the new node\n"
            "    }\n"
            "    tail = fresh;\n"
            "    size++;\n"
            "}\n"
            "\n"
            "// O(1) — but only because we cache tail.\n"
            "// Without it: walk from head to the end first, which is O(n)."
        ),
        narration=(
            "Appending to the end is the same shape, and this is where that "
            "tail cache earns its keep. "
            "[[slnc 300]] "
            "Because we already know where the last node is, we just point "
            "its arrow at the new node and call the new node the tail. "
            "Constant time. "
            "[[slnc 400]] "
            "Take the tail field away, though, and this method has to start "
            "at the head and follow arrows all the way to the end before it "
            "can do anything. That's a linear walk, on every single append. "
            "[[slnc 400]] "
            "So it's one extra reference on the list object, and it turns an "
            "order n operation into an order one operation. That's a very "
            "good trade, and it's the sort of thing worth noticing when you "
            "read somebody else's data structure."
        ),
    ),
    dict(
        key="10-get",
        kind="list",
        title="Reading by Position Means Walking",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D", "E"], label="get(3)",
                     above=[(0, "start"), (3, "arrive")], highlight=(3,)),
            ],
            note="Three arrows followed. get(i) is O(i) — there is no jumping.",
        ),
        narration=(
            "Now reading. And here's where the linked list pays for "
            "everything it just won. "
            "[[slnc 300]] "
            "Ask for the element at position three, and there is only one "
            "way to get it. Start at the head, and follow three arrows. "
            "[[slnc 400]] "
            "So get is order i. Reading near the front is cheap, reading "
            "near the back is expensive, and in the worst case you walk the "
            "entire list. "
            "[[slnc 400]] "
            "Which leads to the single most common linked list mistake, and "
            "I want you to be able to spot it in code review. A for loop, "
            "counting i from zero to size, calling get of i each time. It "
            "looks completely innocent. But every call restarts the walk "
            "from the head, so you've written a quadratic loop over a "
            "structure that could have been walked once. "
            "[[slnc 400]] "
            "Use the for-each loop instead. It holds one cursor and follows "
            "each arrow exactly once. Same output, and linear rather than "
            "quadratic."
        ),
    ),
    dict(
        key="11-removefirst",
        kind="list",
        title="Removing From the Front Is Free",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D"], label="before",
                     above=[(0, "head")]),
                dict(values=["B", "C", "D"], label="after",
                     above=[(0, "head")]),
            ],
            note="Move head one along. The old first node is now unreachable, so it is garbage.",
        ),
        narration=(
            "Taking things out. The front first, because it's the easy one. "
            "[[slnc 300]] "
            "Remove first is just move the head one node along. Now nothing "
            "in your program can reach the old first node, so the garbage "
            "collector will quietly take care of it. Constant time. "
            "[[slnc 400]] "
            "And notice what you've got now. Adding at the front and "
            "removing at the front, both order one. That pair is a perfectly "
            "good stack. Add at the back and remove at the front, and you've "
            "got a perfectly good queue. "
            "[[slnc 400]] "
            "That's not a coincidence. It's exactly why linked lists sit "
            "underneath so many other data structures."
        ),
    ),
    dict(
        key="12-removelast",
        kind="list",
        title="Removing From the Back Is Not Cheap",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D"], label="we want to drop D",
                     above=[(2, "need this one")], below=[(3, "tail")],
                     highlight=(3,)),
            ],
            note="tail points at D. Nothing points back to C. So we walk from the head to find it.",
        ),
        narration=(
            "The back, though, is the operation a singly linked list is "
            "genuinely bad at. And it's worth understanding exactly why, "
            "because the reason is quite pretty. "
            "[[slnc 400]] "
            "We want to drop D. And we know precisely where D is, tail is "
            "pointing right at it. "
            "[[slnc 300]] "
            "But that isn't the node we need. To drop D, somebody has to "
            "become the new last node, and that somebody is C. We need C so "
            "we can null out its arrow and point tail at it instead. "
            "[[slnc 400]] "
            "And we cannot get to C from D. No node carries a backward "
            "arrow. Remember, that's the whole shape of the structure. "
            "[[slnc 400]] "
            "So we walk from the head until we find the node whose arrow "
            "points at the tail. Linear time, even though we knew where the "
            "target was all along. "
            "[[slnc 400]] "
            "This, by the way, is the main thing a doubly linked list buys "
            "you. Give every node a backward arrow as well, and this becomes "
            "constant time. That's the trade: one extra reference per node, "
            "for cheap removal at the back."
        ),
    ),
    dict(
        key="13-removeif",
        kind="code",
        title="Editing In Place: previous and current",
        body=(
            "Node<T> previous = null;\n"
            "Node<T> current = head;\n"
            "while (current != null) {\n"
            "    Node<T> next = current.next;\n"
            "    if (predicate.test(current.value)) {\n"
            "        if (previous == null) {\n"
            "            head = next;        // dropping the very first node\n"
            "        } else {\n"
            "            previous.next = next;\n"
            "        }\n"
            "        ...\n"
            "    } else {\n"
            "        previous = current;     // only advance when we kept the node\n"
            "    }\n"
            "    current = next;\n"
            "}"
        ),
        narration=(
            "Here's the idiom you'll write over and over on linked lists, so "
            "let's look at it properly. "
            "[[slnc 300]] "
            "This is remove if. Drop every element that matches some test, "
            "in a single pass. "
            "[[slnc 400]] "
            "Because a node can't see backwards, we carry the previous node "
            "along with us by hand. Two cursors, one step apart. When we "
            "want to drop the node we're standing on, we reach back to "
            "previous and point its arrow past us. "
            "[[slnc 400]] "
            "Two details worth stealing. Previous being null is how we know "
            "we're at the very first node, and that's the case where we "
            "update head instead. And previous only moves forward when we "
            "keep a node. If we dropped it, previous stays put, because it's "
            "still the last node we actually kept. "
            "[[slnc 400]] "
            "The naive alternative is calling remove in a loop, and that "
            "restarts the search every time. Quadratic, for a job that is "
            "obviously one pass."
        ),
    ),
    dict(
        key="14-reverse",
        kind="list",
        title="Reversing In Place",
        body=dict(
            rows=[
                dict(values=["A", "B", "C"], label="start",
                     above=[(0, "current")]),
                dict(values=["A", "B", "C"], label="flip A",
                     above=[(1, "current")], below=[(0, "previous")],
                     back=(1,), nulled=(0,)),
                dict(values=["A", "B", "C"], label="flip B",
                     above=[(2, "current")], below=[(1, "previous")],
                     back=(1, 2), nulled=(0,)),
                dict(values=["C", "B", "A"], label="done",
                     above=[(0, "head")]),
            ],
            note="n arrows rewritten. No node created, no value copied.",
        ),
        narration=(
            "Reversing. This is the classic, and it's three cursors walking "
            "the chain once. "
            "[[slnc 400]] "
            "Previous starts as null. Current starts at the head. And then, "
            "for each node, we do four things in a very particular order. "
            "[[slnc 400]] "
            "Save the next node, because we're about to destroy the only "
            "route to it. Turn this node's arrow around to point at previous "
            "instead. Move previous up to where we are. Move current on to "
            "the node we saved. "
            "[[slnc 400]] "
            "Watch the first flip. A's arrow used to point at B, and now it "
            "points at null, because previous was null. A has become the new "
            "last node, and it doesn't know it yet. "
            "[[slnc 400]] "
            "Then B's arrow turns round to point at A. Then C's to point at "
            "B. And when current falls off the end, previous is standing on "
            "the last node we visited, which is the new head. "
            "[[slnc 400]] "
            "And here's the thing I want you to notice. Not one node was "
            "created. Not one value was copied. Reversing an array means "
            "moving n values around in memory. Reversing a linked list means "
            "rewriting n arrows, in constant extra space."
        ),
    ),
    dict(
        key="15-reverse-code",
        kind="code",
        title="reverse(), in Four Statements",
        body=(
            "public void reverse() {\n"
            "    Node<T> previous = null;\n"
            "    Node<T> current = head;\n"
            "    while (current != null) {\n"
            "        Node<T> next = current.next;  // save the rest of the chain first\n"
            "        current.next = previous;      // flip this node's arrow backwards\n"
            "        previous = current;           // step both cursors forward\n"
            "        current = next;\n"
            "    }\n"
            "    Node<T> oldHead = head;\n"
            "    head = previous;                  // the last node visited is the new head\n"
            "    tail = oldHead;                   // ... and the old head is the new tail\n"
            "}"
        ),
        narration=(
            "And that whole thing is these four statements in a loop. "
            "[[slnc 400]] "
            "Save next. Flip the arrow. Step previous. Step current. "
            "[[slnc 400]] "
            "Try swapping the first two and see what happens. If you flip "
            "the arrow before you've saved next, the rest of the list is "
            "unreachable and you've just leaked most of your data. That's "
            "why saving comes first, every time. "
            "[[slnc 400]] "
            "The two lines at the bottom are the bookkeeping. The node we "
            "finished on is the new head, and whatever used to be the head "
            "is now the very last node, so it becomes the tail. "
            "[[slnc 400]] "
            "Linear time, constant space. There's also a version in this "
            "class that returns a reversed copy and leaves the original "
            "alone. That one costs a new node per element, and that extra "
            "memory is exactly the price of not mutating the thing you were "
            "given."
        ),
    ),
    dict(
        key="16-middle",
        kind="list",
        title="Two Cursors at Different Speeds",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D", "E"], label="start",
                     above=[(0, "slow")], below=[(0, "fast")]),
                dict(values=["A", "B", "C", "D", "E"], label="step",
                     above=[(1, "slow")], below=[(2, "fast")]),
                dict(values=["A", "B", "C", "D", "E"], label="step",
                     above=[(2, "slow")], below=[(4, "fast")], highlight=(2,)),
            ],
            note="fast covers twice the ground, so slow lands on the middle. One pass, no length needed.",
        ),
        narration=(
            "Now my favourite trick on this structure, and it turns up "
            "everywhere once you know it. "
            "[[slnc 400]] "
            "Find the middle node. Two cursors, both starting at the head. "
            "The slow one takes a single step each time round the loop. The "
            "fast one takes two. "
            "[[slnc 400]] "
            "When the fast cursor runs out of room, it has covered exactly "
            "twice the ground the slow one has. So the slow cursor is "
            "standing on the middle. One pass, and no arithmetic. "
            "[[slnc 400]] "
            "People call this the tortoise and the hare, or just slow and "
            "fast pointers. "
            "[[slnc 400]] "
            "And notice this method deliberately ignores the size field, "
            "even though we've got one. That's the point. Plenty of "
            "sequences can't be measured for free. A network stream. A file "
            "read a line at a time. The two-cursor race doesn't need to know "
            "the length at all, and that's what makes it worth learning "
            "rather than just computing size divided by two."
        ),
    ),
    dict(
        key="17-two-more",
        kind="bullets",
        title="Same Trick, Two More Answers",
        body=[
            "nth from the end — space the cursors instead of the speeds:",
            "    send one cursor n steps ahead, then move both together;",
            "    when the leader falls off the end, the follower is n from it.",
            "",
            "hasCycle — does the chain loop back on itself?",
            "    slow one step, fast two. If there is a loop, fast keeps",
            "    lapping slow inside it and they must eventually collide.",
            "",
            "Both: one pass, O(n) time, O(1) memory, no length arithmetic.",
        ],
        narration=(
            "The same idea answers two more questions, and they're both "
            "worth having. "
            "[[slnc 400]] "
            "First, the nth element from the end. Same two cursors, but "
            "instead of different speeds we give them a gap. Send one cursor "
            "n steps ahead. Then move both together, one step at a time. "
            "When the leader falls off the end, the follower is standing "
            "exactly n from the end. One pass, no counting. "
            "[[slnc 400]] "
            "Second, and this one's lovely. Does the chain loop back on "
            "itself? Because if some node's arrow points at an earlier node, "
            "walking the list never terminates, and printing it hangs your "
            "program. "
            "[[slnc 400]] "
            "Slow one step, fast two. If there's a loop, the fast cursor "
            "keeps going round it and lapping the slow one, so sooner or "
            "later they land on the same node. If there's no loop, fast just "
            "falls off the end. "
            "[[slnc 400]] "
            "That's Floyd's algorithm. And the obvious alternative, "
            "remembering every node you've visited in a hash set, is the "
            "same linear time but needs memory proportional to the list. "
            "This needs two references. That's the whole trick."
        ),
    ),
    dict(
        key="18-costs",
        kind="bullets",
        title="What Everything Costs",
        body=[
            "size / isEmpty        O(1)      cached counter",
            "first                 O(1)      head is right there",
            "last                  O(1)      only because tail is cached",
            "get(i) / set(i)       O(i)      must walk i arrows",
            "indexOf / contains    O(n)      linear scan",
            "addFirst              O(1)      no walking, no shifting",
            "addLast               O(1)      only because tail is cached",
            "insertAt(i)           O(i)      walk to i-1, then relink",
            "removeFirst           O(1)      move head one along",
            "removeLast            O(n)      no back-pointer: must re-walk",
            "removeAt(i)           O(i)      walk to i-1, then relink",
            "clear                 O(1)      drop head, let the collector do the rest",
            "reverse               O(n)      in place, three-pointer walk",
            "findMiddle            O(n)      slow and fast cursors, one pass",
        ],
        narration=(
            "So here's the whole table, and by now none of it should be a "
            "surprise. "
            "[[slnc 400]] "
            "Look down the order one column. Size, first, last, add first, "
            "add last, remove first, clear. Every one of those is either a "
            "cached field, or work at a node we're already standing on. "
            "[[slnc 400]] "
            "Now the rest. Get, insert at, remove at, index of, remove last, "
            "reverse, find middle. Every single one of those has to find "
            "something first, and the walk is the cost. "
            "[[slnc 400]] "
            "Two of these are only order one because of the caches, and the "
            "table says so out loud. Last, and add last, both lean entirely "
            "on that tail field. Take it away and they're linear. "
            "[[slnc 400]] "
            "And clear is a nice one to finish on. Emptying the list is just "
            "dropping the head. Nothing else references the first node any "
            "more, so the entire chain becomes collectable in one go. "
            "There's no array to blank out slot by slot."
        ),
    ),
    dict(
        key="19-generic",
        kind="code",
        title="Why the Class Is Generic",
        body=(
            "SinglyLinkedList<String>  names   = new SinglyLinkedList<>();\n"
            "SinglyLinkedList<Integer> numbers = new SinglyLinkedList<>();\n"
            "SinglyLinkedList<Book>    shelf   = new SinglyLinkedList<>();\n"
            "\n"
            "// The compiler will not let a Book into names.\n"
            "// names.get(0) already IS a String — no cast, and nothing to fail\n"
            "// at run time.\n"
            "\n"
            "// Without generics the class would store Object, and every single\n"
            "// read would need a cast that could blow up."
        ),
        narration=(
            "One last thing about the class itself, because you'll see it in "
            "the signature everywhere. "
            "[[slnc 300]] "
            "The angle bracket T after the class name is a type placeholder. "
            "You choose the real type when you create the list. A list of "
            "strings, a list of numbers, a list of your own type, whatever "
            "you like. "
            "[[slnc 400]] "
            "What that buys you is the compiler. It won't let a book onto a "
            "list of names, and when you read an element back out, it "
            "already is a string. No cast. Nothing that can fail at run "
            "time. "
            "[[slnc 400]] "
            "Without generics, the class would have to store plain objects, "
            "and every read would need a cast that might explode. Same code, "
            "much worse day."
        ),
    ),
    dict(
        key="20-run",
        kind="console",
        title="Running It",
        body=(
            "$ ./gradlew demo\n"
            "\n"
            "start                 : [A -> B -> C -> D -> E -> F]\n"
            "removeFirst()         : returned A  -> [B -> C -> D -> E -> F]   O(1)\n"
            "removeLast()          : returned F  -> [B -> C -> D -> E]   O(n)\n"
            "removeAt(1)           : returned C  -> [B -> D -> E]   O(index)\n"
            "remove(\"D\")           : returned true  -> [B -> E]   O(n)\n"
            "\n"
            "list                  : [A -> B -> C -> D -> E]\n"
            "findMiddle()          : C   slow/fast pointers, one pass\n"
            "nthFromEnd(2)         : D   two pointers held two apart\n"
            "reverse() in place    : [E -> D -> C -> B -> A]\n"
            "hasCycle() on a loop  : true   (Floyd's tortoise and hare)"
        ),
        narration=(
            "None of this is theory. It's a real project, and you can run "
            "it. "
            "[[slnc 300]] "
            "The demo task walks through every operation and prints what it "
            "did, so you can read the output next to the source file. "
            "[[slnc 400]] "
            "There it is. Remove first, order one. Remove last, order n, "
            "just like we said. Find middle comes back with C. Reverse "
            "flips the whole thing in place. And the cycle check catches a "
            "deliberately corrupted chain. "
            "[[slnc 400]] "
            "There's a full test suite too, eighty-one tests covering the "
            "empty list, the one-element list, null elements and all the "
            "exceptions, and you can run that with the test task."
        ),
    ),
    dict(
        key="21-measured",
        kind="console",
        title="Measured, Not Asserted",
        body=(
            "insert 60,000 items at the FRONT\n"
            "  SinglyLinkedList.addFirst :     6 ms   (O(1) per insert)\n"
            "  ArrayList.add(0, x)       :   283 ms   (O(n) per insert: shift everything)\n"
            "\n"
            "read the first 20,000 items BY INDEX\n"
            "  ArrayList.get(i)          :     1 ms   (O(1) per read)\n"
            "  SinglyLinkedList.get(i)   :   524 ms   (O(i) per read: walks from the head)\n"
            "\n"
            "Neither structure is 'faster'. They fail in opposite directions."
        ),
        narration=(
            "And the demo doesn't just assert that the two structures fail "
            "in opposite directions. It measures it, on your machine, in the "
            "same run. "
            "[[slnc 400]] "
            "Inserting sixty thousand items at the front. The linked list "
            "does it in a few milliseconds. The array list takes the best "
            "part of a second, because every single insert shifts everything "
            "already in there one slot to the right. "
            "[[slnc 400]] "
            "Then the mirror image. Reading twenty thousand items by index. "
            "The array list is basically instant. The linked list takes "
            "half a second, because every read walks from the head again. "
            "[[slnc 400]] "
            "Same two structures. Same machine. Two orders of magnitude, in "
            "both directions. That's the whole argument, in numbers you can "
            "reproduce."
        ),
    ),
    dict(
        key="22-anim-open",
        kind="shot",
        title="The Animation, Running",
        shot=dict(op="addFirst", arg="X", step=1, region="tour"),
        narration=(
            "Now, the project ships an animation, and it's the best part. "
            "Let me actually run it for you. "
            "[[slnc 400]] "
            "It's a single page in the docs folder. Open it in any browser, "
            "no server, no install, nothing to build. "
            "[[slnc 400]] "
            "Down the left is every operation the list supports, with what "
            "each one costs. In the middle is the list itself, drawn as "
            "nodes and arrows, and it moves as the operation runs. And "
            "underneath, the real source code, with the statement that's "
            "currently executing highlighted. "
            "[[slnc 400]] "
            "So you get the picture and the code, side by side, in step."
        ),
    ),
    dict(
        key="23-anim-controls",
        kind="shot",
        title="Driving It",
        shot=dict(op="addFirst", arg="X", step=1, region="controls"),
        narration=(
            "The controls are the whole point, so let's look at them. "
            "[[slnc 300]] "
            "Play runs the operation at whatever speed the slider is set to. "
            "Step moves exactly one statement forward, and step back moves "
            "one statement backwards, which is the one a debugger won't do "
            "for you. Reset puts everything back. "
            "[[slnc 400]] "
            "And the counter on the right tells you where you are, and how "
            "many steps this operation takes in total. "
            "[[slnc 400]] "
            "The list contents are just a text box. Type your own values, "
            "give it whatever argument the operation takes, and it rebuilds "
            "and animates yours instead of mine."
        ),
    ),
    dict(
        key="24-anim-addfirst",
        kind="shot",
        title="Adding at the Front, Live",
        shot=dict(op="addFirst", arg="X", step=4, region="stage"),
        narration=(
            "Here's adding at the front, mid-operation. "
            "[[slnc 400]] "
            "The new node holding X exists, and its arrow has just been "
            "pointed at the old first node. The head marker hasn't moved "
            "yet, that's the very next statement. "
            "[[slnc 400]] "
            "And look at the rest of the list while this happens. Nothing. "
            "Not one of the existing nodes is touched, redrawn or shifted. "
            "That's what constant time actually looks like."
        ),
    ),
    dict(
        key="25-anim-get",
        kind="shot",
        title="Watching the Walk",
        shot=dict(op="get", arg="3", step=5, region="stage"),
        narration=(
            "And here's get, halfway through. "
            "[[slnc 400]] "
            "Watch the cursor crawl. It's at the head, then one arrow along, "
            "then another, and it has to touch every node in between to get "
            "where it's going. "
            "[[slnc 400]] "
            "Run it on a longer list and the point makes itself. This is the "
            "walk that makes get order i, and it's the walk that turns that "
            "innocent-looking counted for loop into a quadratic one."
        ),
    ),
    dict(
        key="26-anim-removelast",
        kind="shot",
        title="Why the Back Is Expensive",
        shot=dict(op="removeLast", step=6, region="stage"),
        narration=(
            "Remove last is the one I really want you to watch step by step. "
            "[[slnc 400]] "
            "The tail marker is already sitting on the node we want to "
            "delete. We know exactly where the target is. "
            "[[slnc 400]] "
            "And the cursor still has to start at the head and walk, "
            "because it's looking for the node whose arrow points at the "
            "tail, and there's no way to get there backwards. "
            "[[slnc 400]] "
            "Seeing that walk happen when the destination is already marked "
            "on screen is what makes the cost stick."
        ),
    ),
    dict(
        key="27-anim-reverse",
        kind="shot",
        title="The Flip, Step by Step",
        shot=dict(op="reverse", step=9, region="stage"),
        narration=(
            "Reverse, mid-flip. "
            "[[slnc 400]] "
            "You can see the arrows that have already been turned round "
            "behind the cursor, and the ones still pointing forward ahead of "
            "it. The list is genuinely broken in half at this instant, and "
            "that's fine, because the loop is holding both ends. "
            "[[slnc 400]] "
            "Step it one statement at a time and watch the three cursors "
            "move. Previous trailing, current on the node being flipped, and "
            "next holding the rest of the chain so it doesn't get lost."
        ),
    ),
    dict(
        key="28-anim-middle",
        kind="shot",
        title="The Tortoise and the Hare, Live",
        shot=dict(op="findMiddle", step=7, region="stage"),
        narration=(
            "And find middle, which is the one that's genuinely fun to "
            "watch. "
            "[[slnc 400]] "
            "Two markers, both starting at the head, moving at different "
            "speeds. Slow takes one step, fast takes two, and the gap "
            "between them opens at exactly the right rate. "
            "[[slnc 400]] "
            "Let it run to the end. The moment the fast one runs out of "
            "room, the slow one is standing on the middle node. No counting, "
            "no arithmetic, one pass."
        ),
    ),
    dict(
        key="29-anim-try",
        kind="shot",
        title="Go and Break It",
        shot=dict(op="removeIf", arg="B,D", step=1, region="code"),
        narration=(
            "The code panel underneath is the real source file, and the "
            "highlighted statement is the one being executed right now. "
            "[[slnc 400]] "
            "So the thing to do next is go and break it. Put a single "
            "element in the list and run remove last. Empty it completely "
            "and run find middle. Reverse a list of two. "
            "[[slnc 400]] "
            "The edge cases are where linked list bugs live, and stepping "
            "through them with the picture and the code side by side is "
            "worth more than any amount of me talking."
        ),
    ),
    dict(
        key="30-wrap",
        kind="quote",
        title="Three Sentences to Keep",
        body=[
            "A node holds a value and an arrow. The list holds the first node.",
            "",
            "Work at a node you are standing on is O(1);",
            "finding a node first is O(n).",
            "",
            "In plain terms: the linked list trades random access for cheap",
            "insertion, and everything else follows from that one trade.",
        ],
        narration=(
            "If you keep three sentences from all of this, keep these. "
            "[[slnc 400]] "
            "A node holds a value and an arrow, and the list holds the first "
            "node. That's the entire structure. "
            "[[slnc 400]] "
            "Work at a node you're already standing on is constant time. "
            "Having to find the node first is linear. Every cost in the "
            "table comes from that. "
            "[[slnc 400]] "
            "And the trade, in plain terms. The linked list gives up random "
            "access, and gets cheap insertion and removal in return. Once "
            "you can say that sentence, you can pick the right structure "
            "without looking anything up."
        ),
    ),
    dict(
        key="31-outro",
        kind="outro",
        title="Thanks for Watching",
        body=[
            "The full source, the tests and the animation are in the repository.",
            "Written and presented by Jayasekhar Konduru.",
        ],
        narration=(
            "That's the singly linked list. "
            "[[slnc 300]] "
            "If it was useful, a like genuinely helps, and subscribe if you "
            "want the rest of this series, because the interesting "
            "operations get a video each. "
            "[[slnc 400]] "
            "The full source, the tests, the written notes and that "
            "animation are all in the repository. Go and step through it. "
            "[[slnc 300]] "
            "Thanks for watching, and I'll see you in the next one."
        ),
    ),
]

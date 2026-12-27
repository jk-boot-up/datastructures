"""Slide content and narration for the Reverse a Generic Linked List video.

Each scene is one slide plus the words spoken over it. They live together
so they cannot drift apart.

The narration is written to be *spoken*, not read: contractions, short
sentences, and the odd aside. `[[slnc NNN]]` inserts NNN milliseconds of
silence where a person would draw breath — it is an instruction to the
`say` command, not a word, and `make_subtitles.py` strips it out.

Three rules this script is held to. No line numbers, spoken or written: a
number means nothing to a viewer and drifts the moment the file is edited.
No technology *versions*: the video says Java, Gradle, JUnit, Lombok, never
a release number, because the release will change and none of the teaching
will. And every code listing and every console line here is copied from the
real project — `SinglyLinkedList.java`, `Node.java`, and the actual output
of `./gradlew run` — never paraphrased.
"""

SCENES = [
    dict(
        key="01-poster",
        kind="poster",
        title="Reverse a Linked List",
        body=[],
        narration=(
            "Hello, and welcome. This one is written and presented by "
            "Jayasekhar Konduru. [[slnc 300]] "
            "Today we're going to reverse a linked list, in place, in Java, "
            "and we're going to understand every line of it. "
            "[[slnc 300]] "
            "But we're going to start one step further back than that, with a "
            "short introduction to the structure itself, so that the reversal "
            "makes sense rather than having to be memorised. What a linked "
            "list is made of, and the one fact about it that the whole "
            "algorithm turns on. Then the reversal, which is four lines in a "
            "loop once you can see what it's doing. "
            "[[slnc 300]] "
            "No prior knowledge assumed. If you've never met a linked list "
            "before, start here, you'll be fine."
        ),
    ),
    dict(
        key="02-what",
        kind="list",
        title="What a Linked Structure Actually Is",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D"], label="head →"),
            ],
            note="Four separate objects. The only thing holding them together is the arrows.",
        ),
        narration=(
            "So let's start with the thing itself. "
            "[[slnc 300]] "
            "A linked structure is a chain of little objects. We call each "
            "one a node. And a node holds exactly two things. One value, the "
            "thing you actually care about, and one arrow pointing at the "
            "node that comes after it. "
            "[[slnc 400]] "
            "That's the whole structure. There isn't a hidden part. "
            "[[slnc 300]] "
            "The list object itself is almost nothing. It just remembers "
            "where the first node is. We call that the head. And the last "
            "node's arrow points at nothing at all, which in Java means "
            "null, and that's how you know you've reached the end. "
            "[[slnc 400]] "
            "Now here's the part that matters. These four nodes are four "
            "separate objects, sitting wherever the memory allocator "
            "happened to put them. They are not side by side. They are not "
            "numbered. There is no index anywhere in this picture. The only "
            "thing that connects them is those arrows. "
            "[[slnc 400]] "
            "Which is exactly why reversing one is interesting. If the "
            "arrows are the structure, then turning the arrows round is the "
            "whole job."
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
            "Everything else in this video follows from that:",
            "",
            "Anything done at a node you already hold is O(1).",
            "Anything that has to find a node first is O(n).",
            "",
            "— that is the entire complexity story",
        ],
        narration=(
            "And that one fact explains absolutely everything else, so it's "
            "worth saying slowly. "
            "[[slnc 400]] "
            "The only way to reach the fifth element is to start at the head "
            "and follow four arrows. There is no shortcut. You cannot jump. "
            "[[slnc 400]] "
            "So every cost we're going to look at falls out of that one "
            "sentence. If you're already holding the right node, the work is "
            "constant time, order one, because it's just a couple of "
            "assignments. If you have to go and find the node first, you pay "
            "for the walk, and that's linear, order n. "
            "[[slnc 400]] "
            "Add at the front, order one. Read the middle, order n. Reverse "
            "the whole thing, order n, because you have to visit every node "
            "once. Same rule, every time. "
            "[[slnc 400]] "
            "Honestly, if you remember nothing else from today, remember "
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
            "An array list keeps everything side by side in one block of "
            "memory. That's why it can jump. Position seven is just the "
            "start address plus seven slots, so getting an element is "
            "instant, and it doesn't matter how big the list is. "
            "[[slnc 400]] "
            "But that same layout is what makes inserting at the front "
            "expensive. There's no room in front of the first element, so "
            "everything has to shuffle one place to the right to make room. "
            "[[slnc 400]] "
            "The linked list is the exact mirror image. Adding at the front "
            "is free, because you just make a new node point at the old "
            "first one and move the head. Nothing shifts. Nothing gets "
            "copied. "
            "[[slnc 400]] "
            "And reading the middle is the expensive one, because you have "
            "to walk. "
            "[[slnc 400]] "
            "So neither structure is faster than the other. They're good at "
            "opposite things, and choosing between them is just asking which "
            "operation you do most."
        ),
    ),
    dict(
        key="05-node",
        kind="code",
        title="A Node, in Real Code",
        body=(
            "@AllArgsConstructor\n"
            "@ToString(of = \"value\")\n"
            "final class Node<T> {\n"
            "\n"
            "    T value;        // the payload\n"
            "\n"
            "    Node<T> next;   // arrow to the next node, or null at the end\n"
            "}"
        ),
        narration=(
            "Here's a node. That's the entire class. "
            "[[slnc 400]] "
            "A value, and an arrow. Exactly what the picture showed. "
            "[[slnc 400]] "
            "Two things worth pointing at. The angle bracket T is a generic "
            "type parameter. It's a placeholder that says, whatever type the "
            "caller wants. Write Node of String and the value is a String. "
            "Write Node of Integer and it holds an Integer. The compiler "
            "substitutes the real type, which is why one class can hold "
            "anything without a single cast. "
            "[[slnc 400]] "
            "And notice there's no public keyword on the class. That's "
            "deliberate. Nodes are an internal detail. Somebody using the "
            "list should never have to know they exist. "
            "[[slnc 400]] "
            "The Lombok annotations write the constructor and the toString "
            "for us. And that toString only prints the value, not the next "
            "arrow, which matters more than it sounds like it does. If "
            "toString followed next, printing one node would print the whole "
            "rest of the list, and in a reversed or a circular chain it "
            "would never stop."
        ),
    ),
    dict(
        key="06-fields",
        kind="code",
        title="And the List Is Three Fields",
        body=(
            "public class SinglyLinkedList<T> implements Iterable<T> {\n"
            "\n"
            "    private Node<T> head;   // first node, or null when empty\n"
            "\n"
            "    private Node<T> tail;   // last node, so addLast is O(1)\n"
            "\n"
            "    private int size;       // kept, so size() is O(1)\n"
            "}"
        ),
        narration=(
            "And the list class itself is three fields. That's it. "
            "[[slnc 400]] "
            "Head is the first node, and it's null when the list is empty. "
            "[[slnc 300]] "
            "Tail is the last node, and it is pure optimisation. Without it, "
            "appending would mean walking the whole chain to find the end. "
            "With it, appending is instant. "
            "[[slnc 400]] "
            "And size is a plain integer we keep up to date on every add and "
            "every remove, so that asking how long the list is doesn't turn "
            "into a walk. "
            "[[slnc 400]] "
            "Remember those two, head and tail, because when we reverse the "
            "list they're going to swap places, and that's the bit people "
            "forget."
        ),
    ),
    dict(
        key="07-goal",
        kind="list",
        title="What Reversing Actually Means",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D"], label="before  head →"),
                dict(values=["A", "B", "C", "D"], label="after   ",
                     back=[1, 2, 3], nulled=[0],
                     above=[(3, "head")], below=[(0, "tail")]),
            ],
            note="Same four objects, same memory. Every arrow turned round.",
        ),
        narration=(
            "Here's the job, drawn honestly. "
            "[[slnc 400]] "
            "Top row, the list as it starts. Bottom row, the list reversed. "
            "[[slnc 400]] "
            "And look carefully at what changed, because it's less than you "
            "think. The nodes are in the same order on the page. They are "
            "the same four objects, at the same addresses. Not one of them "
            "moved. "
            "[[slnc 400]] "
            "What changed is the arrows. Every one of them now points at the "
            "node before it instead of the node after it. "
            "[[slnc 400]] "
            "And the two ends swapped. D was the last node, and it's now the "
            "head. A was the head, and it's now the last node, so its arrow "
            "has to become null. "
            "[[slnc 400]] "
            "That's the entire specification. Flip every arrow, swap the two "
            "ends. No new nodes, no array, no copying. That's what in place "
            "means, and that's where the order one space comes from."
        ),
    ),
    dict(
        key="08-flip",
        kind="list",
        title="One Flip, and the Problem With It",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D"], label="about to flip B  ",
                     above=[(1, "current")], below=[(0, "previous")]),
                dict(values=["A", "B", "C", "D"], label="if you just flip  ",
                     back=[1],
                     above=[(1, "current")], below=[(0, "previous")]),
            ],
            note="Flip B's arrow first and C, D and the rest of the list are gone.",
        ),
        narration=(
            "Now, why isn't this a one-liner? "
            "[[slnc 400]] "
            "Say we're standing on B, and A behind us is already flipped. "
            "The obvious move is to point B's arrow back at A. "
            "[[slnc 400]] "
            "Do that, and look what you've just done. B's arrow was the only "
            "thing in the entire program that knew where C was. You've "
            "overwritten it. C, D, and everything after them are now "
            "unreachable. The list is cut in half, and there is no way back, "
            "because the arrows only go one way. "
            "[[slnc 400]] "
            "So the flip has to be the second thing you do, never the first. "
            "You save the address of the next node, then you flip. "
            "[[slnc 400]] "
            "And once you know that, you know how many pointers this "
            "algorithm needs. Three. The one behind you, the one you're on, "
            "and the one in front that you saved before you destroyed the "
            "arrow pointing at it."
        ),
    ),
    dict(
        key="09-trace-a",
        kind="list",
        title="The Loop, One Step at a Time",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D"], label="start  ",
                     above=[(0, "current")], below=[(None, "previous = null")]),
                dict(values=["A", "B", "C", "D"], label="after A  ",
                     nulled=[0], above=[(1, "current")], below=[(0, "previous")]),
                dict(values=["A", "B", "C", "D"], label="after B  ",
                     back=[1], nulled=[0], above=[(2, "current")],
                     below=[(1, "previous")]),
            ],
            note="previous walks one node behind current, dragging the flipped part with it.",
        ),
        narration=(
            "Let's run it, slowly. "
            "[[slnc 400]] "
            "Start. Previous is null, because nothing is behind us yet, and "
            "that null is not a placeholder, it's the correct final value "
            "for A's arrow. Current is the head. "
            "[[slnc 500]] "
            "First step. Save B's address. Flip A's arrow to point at "
            "previous, which is null, so A is now a one-node reversed list "
            "and it's already correctly terminated. Previous moves onto A. "
            "Current moves onto B. "
            "[[slnc 500]] "
            "Second step, and it's the same four moves. Save C. Flip B's "
            "arrow back at A. Previous moves to B, current moves to C. "
            "[[slnc 400]] "
            "See what's happening. There are two lists now. Behind previous, "
            "a growing reversed one. In front of current, a shrinking "
            "original one. Every step moves exactly one node from the front "
            "of the second to the front of the first."
        ),
    ),
    dict(
        key="10-trace-b",
        kind="list",
        title="And It Finishes Itself",
        body=dict(
            rows=[
                dict(values=["A", "B", "C", "D"], label="after C  ",
                     back=[1, 2], nulled=[0], above=[(3, "current")],
                     below=[(2, "previous")]),
                dict(values=["A", "B", "C", "D"], label="after D  ",
                     back=[1, 2, 3], nulled=[0],
                     below=[(3, "previous")]),
                dict(values=["A", "B", "C", "D"], label="current = null → stop  ",
                     back=[1, 2, 3], nulled=[0],
                     above=[(3, "head")], below=[(0, "tail")]),
            ],
            note="previous stops on the last node processed — which is the new head.",
        ),
        narration=(
            "Third step, same four moves, C's arrow turns round. "
            "[[slnc 400]] "
            "Fourth step, and this is the one to watch. Current is on D, the "
            "last node. We save D's next, which is null. We flip D's arrow "
            "back at C. Previous moves to D. And current becomes that saved "
            "null. "
            "[[slnc 500]] "
            "Loop condition. Current is null. Stop. "
            "[[slnc 400]] "
            "And now look where previous ended up. It's sitting on D, the "
            "last node we processed, which is the last node of the original "
            "list, which is the first node of the reversed one. Previous is "
            "the new head, and it got there for free. We never had to go "
            "looking for it. "
            "[[slnc 400]] "
            "The loop doesn't need a special case for the end, and it "
            "doesn't need a length. It stops when it runs out of nodes, and "
            "the answer is in the pointer it was already carrying."
        ),
    ),
    dict(
        key="11-code",
        kind="code",
        title="The Whole Algorithm",
        body=(
            "public void reverse() {\n"
            "    Node<T> previous = null;\n"
            "    Node<T> current = head;\n"
            "\n"
            "    while (current != null) {\n"
            "        Node<T> nextHop = current.next; // 1. remember where to go next\n"
            "        current.next = previous;        // 2. flip this node's arrow backwards\n"
            "        previous = current;             // 3. this node is now the reversed part\n"
            "        current = nextHop;              // 4. move on\n"
            "    }\n"
            "\n"
            "    // The chain is flipped, so the two ends swap roles.\n"
            "    Node<T> oldHead = head;\n"
            "    head = previous;   // `previous` stopped on the last node we processed\n"
            "    tail = oldHead;    // the original first node is now the last one\n"
            "}"
        ),
        narration=(
            "And there it is. The whole thing. "
            "[[slnc 500]] "
            "Two pointers set up, four statements in a loop, and then the "
            "two ends swap. "
            "[[slnc 400]] "
            "Read the four numbered lines as one sentence, because that's "
            "how you'll remember them. Save where I'm going. Flip where I'm "
            "pointing. I'm now the reversed part. Move on. "
            "[[slnc 500]] "
            "Every one of those four is a single assignment, and the loop "
            "runs once per node, which is where order n comes from. And the "
            "only extra memory in the entire method is three references, no "
            "matter how long the list is, which is where order one space "
            "comes from. "
            "[[slnc 400]] "
            "The empty list needs no special handling. Current starts null, "
            "the loop never runs, previous is still null, head becomes null. "
            "Correct. A single-node list, the loop runs once and flips its "
            "arrow from null to null. Also correct. "
            "[[slnc 400]] "
            "That's usually the follow-up question in an interview, and the "
            "answer is that you don't need any special cases, and here's "
            "why."
        ),
    ),
    dict(
        key="12-ends",
        kind="quote",
        title="Don't Forget the Tail",
        body=[
            "Node<T> oldHead = head;",
            "head = previous;",
            "tail = oldHead;",
            "",
            "Read oldHead BEFORE overwriting head.",
            "",
            "Textbook versions return the new head and are done. A real list",
            "object also caches the tail — and a stale tail means addLast",
            "hangs a node off the wrong end and silently loses data.",
        ],
        narration=(
            "Those last three lines deserve their own moment, because "
            "they're the ones the textbook version doesn't have. "
            "[[slnc 400]] "
            "Most examples you'll find reverse a bare chain of nodes and "
            "return the new first node. Job done. But a real list class "
            "keeps a tail as well, and if you flip all the arrows and leave "
            "the tail pointing where it was, the tail is now pointing at the "
            "node that has become the head. "
            "[[slnc 400]] "
            "And that failure is nasty, because reverse still looks "
            "perfect. Print the list and it's in the right order. Iterate it "
            "and it's fine. Then somebody calls addLast, it hangs the new "
            "node off the stale tail, which is in the middle of the chain "
            "now, and elements just quietly vanish. "
            "[[slnc 400]] "
            "Note the order, too. We copy the old head into a local variable "
            "before we overwrite head, for the same reason we saved next hop "
            "inside the loop. Once you assign over a reference, the old "
            "value is gone."
        ),
    ),
    dict(
        key="13-recursive",
        kind="code",
        title="The Same Thing, Recursively",
        body=(
            "private static <E> Node<E> reverseFrom(Node<E> node) {\n"
            "    if (node == null || node.next == null) {\n"
            "        return node;                    // base case: nothing left to flip\n"
            "    }\n"
            "    Node<E> newHead = reverseFrom(node.next); // reverse the tail part first\n"
            "    node.next.next = node;              // make the successor point back at us\n"
            "    node.next = null;                   // we are the new end of the chain\n"
            "    return newHead;                     // the deepest node stays the new head\n"
            "}"
        ),
        narration=(
            "The project ships a recursive version too, because reversal is "
            "the textbook example of a loop and a recursion doing the same "
            "job. "
            "[[slnc 400]] "
            "It dives all the way to the last node without touching "
            "anything. That node is the new head, and it gets handed back "
            "up through every single call unchanged. "
            "[[slnc 400]] "
            "Then, on the way back out, each call flips one arrow. The line "
            "that says node dot next dot next equals node is the flip. It "
            "means, whoever I point at, make them point at me. And then we "
            "cut our own forward arrow, because we've just become the end of "
            "that part of the chain. "
            "[[slnc 400]] "
            "It's elegant, and it is the version you should not ship. Same "
            "order n time, but the JVM keeps a stack frame per pending call, "
            "so the space is order n as well, and a list of a few hundred "
            "thousand nodes will throw a stack overflow error. Java doesn't "
            "do tail call elimination, so you can't wish that away. "
            "[[slnc 400]] "
            "Know it. Explain it. Then use the loop."
        ),
    ),
    dict(
        key="14-copy",
        kind="code",
        title="When You Need the Original Back",
        body=(
            "public SinglyLinkedList<T> reversedCopy() {\n"
            "    SinglyLinkedList<T> copy = new SinglyLinkedList<>();\n"
            "    for (Node<T> cursor = head; cursor != null; cursor = cursor.next) {\n"
            "        copy.addFirst(cursor.value); // prepending each element reverses order\n"
            "    }\n"
            "    return copy;\n"
            "}"
        ),
        narration=(
            "One more, and it's a nice one, because it costs almost no code. "
            "[[slnc 400]] "
            "Sometimes you can't destroy the original order. So walk the "
            "list forwards, and prepend each element to a brand new list. "
            "[[slnc 400]] "
            "That's it. Prepending reverses, for free, because the first "
            "thing you push ends up deepest. And addFirst is constant time, "
            "so n prepends is order n overall. "
            "[[slnc 400]] "
            "The trade is honest and it's in the name. This allocates n new "
            "nodes, so it's order n space instead of order one. You're "
            "buying the original order with memory. "
            "[[slnc 400]] "
            "Note it copies the references, not the objects. Both lists "
            "point at the same elements. Change an element through one list "
            "and the other sees it, which is exactly what you want and "
            "occasionally exactly what surprises you."
        ),
    ),
    dict(
        key="15-generic",
        kind="bullets",
        title="Why the Class Is Generic",
        body=[
            "SinglyLinkedList<String>   holds text",
            "SinglyLinkedList<Integer>  holds numbers",
            "SinglyLinkedList<Student>  holds your own type",
            "",
            "One class. One reverse(). Zero casts.",
            "",
            "reverse() never looks at a value — it only moves arrows,",
            "so it cannot care what T is.",
        ],
        narration=(
            "Worth a moment on that angle bracket T, because it's in the "
            "name of this project. "
            "[[slnc 400]] "
            "The list is generic, so the same class holds Strings, or "
            "Integers, or a type you wrote this morning. The compiler checks "
            "it, so you never cast, and you can't accidentally put a number "
            "into a list of names. "
            "[[slnc 400]] "
            "And here's the neat part. Look back at the reversal. It never "
            "touches a value. Not once. It only ever reads and writes the "
            "next arrows. "
            "[[slnc 400]] "
            "Which means reverse literally cannot care what T is. There's "
            "nothing to compare, nothing to convert, nothing that could go "
            "wrong for one type and right for another. The algorithm is "
            "about the structure, and the structure is the same shape "
            "whatever you put in it."
        ),
    ),
    dict(
        key="16-run",
        kind="console",
        title="It Runs",
        body=(
            "$ ./gradlew run -q\n"
            "\n"
            "1. Reversing a list of Strings\n"
            "before reverse : [A -> B -> C -> D]\n"
            "after  reverse : [D -> C -> B -> A]\n"
            "first = D, last = A\n"
            "\n"
            "2. The same class, now holding Integers\n"
            "before reverse : [10 -> 20 -> 30 -> 40 -> 50]\n"
            "after  reverse : [50 -> 40 -> 30 -> 20 -> 10]   (recursive version)\n"
            "numbers.get(0) + 5 = 55"
        ),
        narration=(
            "So let's actually run it. This is the real output, not a "
            "mock-up. "
            "[[slnc 400]] "
            "A, B, C, D goes in. D, C, B, A comes out. "
            "[[slnc 400]] "
            "And look at the line under it, because that's the tail check "
            "we were just talking about. First is D, last is A. Both ends "
            "moved, so the tail was updated properly. "
            "[[slnc 400]] "
            "Then the same class holding Integers, reversed with the "
            "recursive version, and it gives the same answer. Which is the "
            "point of both the generics and the two implementations."
        ),
    ),
    dict(
        key="17-anim-open",
        kind="shot",
        title="The Animation, Running",
        shot=dict(op="reverse", step=1, region="tour"),
        narration=(
            "Now, the project ships an animation, and honestly it's the best "
            "part. Let me actually run it for you. "
            "[[slnc 400]] "
            "It's a single page in the docs folder. Open it in any browser. "
            "No server, no install, nothing to build. "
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
        key="18-anim-controls",
        kind="shot",
        title="Driving It",
        shot=dict(op="reverse", step=1, region="controls"),
        narration=(
            "The controls are the whole point, so let's look at them. "
            "[[slnc 300]] "
            "Play runs the operation at whatever speed the slider is set to. "
            "Step moves exactly one statement forward, and step back moves "
            "one statement backwards, which is the one a debugger won't do "
            "for you. Reset puts everything back. "
            "[[slnc 400]] "
            "The counter tells you where you are and how many steps this "
            "operation takes in total. "
            "[[slnc 400]] "
            "And the list contents are just a text box. Type your own "
            "values, give it whatever argument the operation takes, and it "
            "rebuilds and animates yours instead of mine."
        ),
    ),
    dict(
        key="19-anim-flip",
        kind="shot",
        title="The Flip, Live",
        shot=dict(op="reverse", step=6, region="stage"),
        narration=(
            "And here's the reversal itself, mid-flip. "
            "[[slnc 400]] "
            "Previous, current and next hop are all on screen, sitting on "
            "the nodes we traced through on the slides. Behind current, the "
            "arrows already point backwards. In front of it, they still "
            "point forwards. "
            "[[slnc 400]] "
            "That boundary between the two is the whole algorithm, and every "
            "step of the loop moves it one node to the right. "
            "[[slnc 400]] "
            "Step it one at a time and watch next hop appear just before the "
            "arrow it's protecting gets overwritten. That's the save, and "
            "that's why it has to come first."
        ),
    ),
    dict(
        key="20-anim-code",
        kind="shot",
        title="The Code, in Step",
        shot=dict(op="reverse", step=6, region="code"),
        narration=(
            "And this is the panel underneath. "
            "[[slnc 400]] "
            "It's the actual reverse method out of the project, and the "
            "highlighted statement is the one that just ran to produce the "
            "picture above it. "
            "[[slnc 400]] "
            "That pairing is the reason to use this thing. Reading the "
            "algorithm and watching the arrows move are normally two "
            "separate acts of imagination, and you have to hold one in your "
            "head while doing the other. Here they're on the same screen, "
            "advancing together, and you can step backwards when you lose "
            "the thread."
        ),
    ),
    dict(
        key="21-anim-vars",
        kind="shot",
        title="The Pointers, Written Down",
        shot=dict(op="reverse", step=6, region="vars"),
        narration=(
            "Scroll down and there's a table of the live pointers. "
            "[[slnc 400]] "
            "Previous, current, next hop, and what each one is holding right "
            "now. "
            "[[slnc 400]] "
            "This is the part that turns a shaky understanding into a solid "
            "one. Before you press step, say out loud what these three "
            "values will be afterwards. Then press it and check. "
            "[[slnc 400]] "
            "Get that right four times in a row and you don't need to "
            "memorise this algorithm any more. You can just derive it."
        ),
    ),
    dict(
        key="22-anim-try",
        kind="shot",
        title="Go and Break It",
        shot=dict(op="reverseRecursive", step=3, region="tour"),
        narration=(
            "Last thing on the animation, and it's the homework. "
            "[[slnc 400]] "
            "Empty the values box completely and run reverse. Then put "
            "exactly one value in and run it again. Watch how the loop "
            "handles both without a single special case, exactly as we said "
            "it would. "
            "[[slnc 400]] "
            "Then switch to the recursive version and step through that "
            "instead. You'll see it dive to the far end before it flips "
            "anything, which is the difference between the two "
            "implementations made visible. "
            "[[slnc 400]] "
            "And then type in a much longer list and step the whole reversal "
            "through from end to end. Counting the steps as the list grows is "
            "the most convincing demonstration of order n you will get, "
            "because you are the one doing the counting."
        ),
    ),
    dict(
        key="23-wrap",
        kind="bullets",
        title="What to Take Away",
        body=[
            "A node is a value and one arrow. The list is head, tail, size.",
            "",
            "Reversing moves no node. It only turns the arrows round.",
            "",
            "Reversing = save next, flip, advance. Three pointers, O(1) space.",
            "",
            "Then swap head and tail — the bug that hides until addLast.",
            "",
            "Java · Gradle · JUnit · Lombok · a single-file animation in docs/",
        ],
        narration=(
            "So, what to walk away with. "
            "[[slnc 400]] "
            "A node is a value and one arrow. The list is a head, a tail and "
            "a counter. That's genuinely all of it. "
            "[[slnc 400]] "
            "Reversing does not move a single node. The objects stay exactly "
            "where they are, and only the arrows between them change "
            "direction. Hold on to that picture and the code stops being "
            "something to memorise. "
            "[[slnc 400]] "
            "Reversing is three pointers and four statements. Save where "
            "you're going, flip the arrow, become the reversed part, move "
            "on. No new nodes, so constant extra space. "
            "[[slnc 400]] "
            "And then swap the head and the tail, because that's the bug "
            "that passes every obvious test and then eats your data three "
            "calls later. "
            "[[slnc 400]] "
            "The project is Java and Gradle, tested with JUnit, with Lombok "
            "trimming the boilerplate, and the animation is one file in the "
            "docs folder that needs nothing installed. Clone it, run the "
            "tests, break something on purpose, and see which test catches "
            "you."
        ),
    ),
    dict(
        key="24-outro",
        kind="outro",
        title="Thanks for Watching",
        body=[
            "Reverse a Generic Linked List — Java",
            "",
            "Clone it, run ./gradlew test, and open docs/animation.html.",
            "Questions and corrections are welcome in the comments.",
        ],
        narration=(
            "And that's the lot. Thank you for watching all the way "
            "through. "
            "[[slnc 400]] "
            "If it helped, a like genuinely does help this reach the next "
            "person trying to make sense of pointers. Subscribe if you want "
            "the rest of the series, there's a video like this one for each "
            "structure. And share it with whoever's got an interview coming "
            "up. "
            "[[slnc 400]] "
            "If something didn't land, tell me which bit in the comments and "
            "I'll answer. "
            "[[slnc 400]] "
            "I'm Jayasekhar Konduru. Go and reverse something."
        ),
    ),
]

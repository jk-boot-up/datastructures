"""The plan and the spoken script for the animation walkthrough video.

This video is different in kind from the one `scenes.py` drives. That one is a
slide deck about the data structure, with a few stills of the animation in it.
This one *is* the animation: every operation in the sidebar of
`docs/animation.html`, run from its first step to its last, with the page's own
step notes read aloud — the page's narration toggle, in other words, turned on
and recorded.

So the script here is deliberately thin. The words spoken over each step belong
to the animation and are pulled out of it at capture time by
`capture_animation_steps.mjs`; nothing in this file duplicates or paraphrases
them. What this file adds is the frame around them: the title card, the tour of
the tool, one short introduction before each operation saying what to watch for,
the two reference panels at the end, and the sign-off.

Three rules, the same three the rest of the series is held to. No line numbers,
spoken or written. No technology *version* numbers — Java, Gradle, JUnit and
Lombok are named, never a release. And method names are written out the way they
are said: "add first", not "addFirst()", or the synthesiser will run the two
words together.
"""

# The default list every operation runs against, so the viewer is watching the
# same five nodes change hands the whole way through and can concentrate on the
# operation rather than re-reading the diagram.
VALUES = "A,B,C,D,E"

# Four operations walk the list one node at a time and are long in proportion:
# with five nodes, `removeIf` alone is thirty-seven steps of much the same
# picture. They run on four nodes instead. The shape of the algorithm is
# identical and the point lands before the pattern gets boring.
SHORT = "A,B,C,D"


POSTER = dict(
    key="00-poster",
    kind="poster",
    title="The Animation, Explained",
    narration=(
        "Hello, and welcome. This one is written and presented by "
        "Jayasekhar Konduru. [[slnc 300]] "
        "This project ships a page called animation dot HTML, and it is the "
        "best way I know to actually understand a linked list. It draws the "
        "list as boxes and arrows, it runs one operation at a time, and it "
        "moves one statement at a time, with the real source code alongside "
        "and the highlight sitting on whichever line just ran. "
        "[[slnc 300]] "
        "What we're going to do here is drive it. Every operation in that "
        "sidebar, from the first step to the last, with the page's own "
        "commentary read out loud as each step lands. "
        "[[slnc 300]] "
        "So this is not a lecture about linked lists. It is the tool running, "
        "narrated, so that when you open it yourself you already know what "
        "you're looking at and what to press."
    ),
)

OPENING = [
    dict(
        key="01-tour",
        kind="panel",
        panel="tour",
        title="What You Are Looking At",
        narration=(
            "Here is the whole page as it looks the moment you open it. It is "
            "a single file in the docs folder. No server, no install, no "
            "network. Double-click it and it runs. "
            "[[slnc 300]] "
            "Down the left is every operation the list supports, grouped into "
            "adding, reading, removing, and the classic algorithms, and each "
            "button carries its cost underneath the name, so you can see the "
            "shape of the whole class before you press anything. "
            "Under that is the list the demonstration runs on. Type whatever "
            "values you like in there, comma separated, and everything "
            "redraws. Under that again is the argument the current operation "
            "takes, the value to add or the index to look up. "
            "[[slnc 300]] "
            "The middle column is where it happens. Controls along the top, "
            "the list drawn as nodes and arrows in the middle, a sentence "
            "underneath saying what just happened, and the real method out of "
            "the project below that with the current statement lit up."
        ),
    ),
    dict(
        key="02-controls",
        kind="panel",
        panel="controls",
        title="Driving It",
        narration=(
            "These are the controls, and they are worth thirty seconds "
            "because the whole value of the thing is in them. "
            "[[slnc 250]] "
            "Play runs the operation start to finish on a timer. Step moves "
            "forward exactly one statement. Step back moves back one, which "
            "is the button that matters most: when you lose the thread you "
            "can reverse out of it and watch the same move again, which is "
            "not something you can do while reading code. Reset rebuilds the "
            "list from the values box and puts you back at the beginning. "
            "[[slnc 250]] "
            "The speed slider sets how long each step is held during Play. "
            "The counter on the right tells you which step you're on and how "
            "many there are in total, and that number is itself informative: "
            "an operation that costs order n has a step count that grows when "
            "you add values, and one that costs order one does not. "
            "[[slnc 250]] "
            "And there is a narration button. Switch it on and the page reads "
            "each step's note aloud through your browser. That is what you're "
            "about to hear for the rest of this video, in the same voice as "
            "the rest of the series."
        ),
    ),
]

# --- the operations, in the order the sidebar lists them -------------------
#
# `intro` is spoken once, over the operation's opening frame, before the steps
# start. It says what the operation is for and what to watch for; it never
# repeats the step notes, which the page supplies.
OPS = [
    dict(
        key="10-addFirst", op="addFirst", values=VALUES, arg="X",
        title="addFirst — prepend",
        intro=(
            "First group, adding, and first operation, add first. This is the "
            "one a linked list is genuinely brilliant at. We're going to put "
            "an X on the front of the list. "
            "[[slnc 250]] "
            "Watch two things. Watch that no existing node moves, at all — "
            "the whole operation is one new box and two arrows redirected. "
            "And watch the step counter: seven steps here, and it will still "
            "be seven steps if the list has a million nodes in it. That is "
            "what constant time looks like when you can see it."
        ),
    ),
    dict(
        key="11-addLast", op="addLast", values=VALUES, arg="Z",
        title="addLast — append",
        intro=(
            "Add last. Putting a Z on the end. "
            "[[slnc 250]] "
            "This one is only cheap because the list keeps a reference to its "
            "final node, called tail. Without that, getting to the end would "
            "mean walking the entire chain, because no node in a singly "
            "linked list knows anything except the one in front of it. "
            "[[slnc 250]] "
            "So watch the tail marker under the last box. The line that moves "
            "it is the line people forget, and forgetting it is the classic "
            "bug in this class: everything still looks right until the next "
            "append quietly attaches itself to a node that is no longer the "
            "end."
        ),
    ),
    dict(
        key="12-insertAt", op="insertAt", values=VALUES, arg="2,X",
        title="insertAt — splice into the middle",
        intro=(
            "Insert at. We're putting an X at index two, so it lands between "
            "B and C. "
            "[[slnc 250]] "
            "This is the first operation with a walk in it, and the walk is "
            "the entire cost. The splice at the end is two assignments and is "
            "free. Getting to the right place is what you pay for. "
            "[[slnc 250]] "
            "Watch the cursor marker crawl along the chain, and notice where "
            "it stops. It stops on the node *before* the slot, not on the "
            "slot itself, and that is not an accident: once you are standing "
            "on a node in a singly linked list there is no way back, so the "
            "only node you can splice after is the one you are holding."
        ),
    ),
    dict(
        key="20-get", op="get", values=VALUES, arg="3",
        title="get — reading by position",
        intro=(
            "Reading. Get index three. "
            "[[slnc 250]] "
            "If you take one thing from this whole video, take this "
            "operation, because it is the single biggest difference between a "
            "linked list and the array list you normally reach for. "
            "[[slnc 250]] "
            "An array list computes an address and reads it. It does not "
            "matter whether you ask for index three or index three million; "
            "it is the same instant. Here, look at what actually happens: to "
            "reach index three we start at the head and follow three arrows, "
            "one at a time. There is no arithmetic that can skip them, "
            "because the nodes are separate objects scattered wherever the "
            "allocator put them. Count the hops as they go past."
        ),
    ),
    dict(
        key="21-indexOf", op="indexOf", values=VALUES, arg="D",
        title="indexOf — searching",
        intro=(
            "Index of. Where is the D? "
            "[[slnc 250]] "
            "Searching is a walk too, and here that is not the list's fault — "
            "an unsorted array list has to look at every element as well. "
            "[[slnc 250]] "
            "The thing to watch is the counter climbing alongside the cursor. "
            "The list has no index to consult; the position is not stored "
            "anywhere, it is something the loop counts as it goes. And note "
            "what happens if the value isn't there at all: you find that out "
            "only by walking off the end into null, which is why a failed "
            "search is always the full length of the list."
        ),
    ),
    dict(
        key="30-removeFirst", op="removeFirst", values=VALUES, arg=None,
        title="removeFirst — drop the head",
        intro=(
            "Removing, and we start with the cheap one. Remove first. "
            "[[slnc 250]] "
            "Nothing is really deleted here. Move head along to the second "
            "node, unhook the old first node so it is pointing at nothing, "
            "and it is now an object nobody can reach — which in Java means "
            "the garbage collector will take it when it feels like it. "
            "[[slnc 250]] "
            "Watch the step where the removed node's arrow is set to null. "
            "That line is not strictly required for correctness, and it is "
            "there anyway, so that a node on its way out cannot keep the rest "
            "of the list alive in memory behind your back."
        ),
    ),
    dict(
        key="31-removeLast", op="removeLast", values=VALUES, arg=None,
        title="removeLast — the honest weak spot",
        intro=(
            "Remove last, and this is the honest weak spot of the whole "
            "structure. "
            "[[slnc 250]] "
            "Here is the problem. We know exactly where the last node is — "
            "tail points straight at it. It makes no difference. To unhook it "
            "we have to set the *previous* node's arrow to null, and there is "
            "no way to get from a node to the one behind it. The arrows only "
            "go one way. "
            "[[slnc 250]] "
            "So watch this walk with slight irritation, because that is the "
            "correct response. We are walking the entire list to reach a node "
            "we were already holding. This is the operation that makes people "
            "reach for a doubly linked list."
        ),
    ),
    dict(
        key="32-removeAt", op="removeAt", values=VALUES, arg="2",
        title="removeAt — delete in the middle",
        intro=(
            "Remove at index two, so C is coming out. "
            "[[slnc 250]] "
            "Same shape as inserting: walk to the node before the victim, "
            "then one assignment does the deletion. "
            "[[slnc 250]] "
            "And watch that assignment closely, because it is the whole idea "
            "of a linked structure in one line. We do not shuffle anything, "
            "we do not shrink an array, we do not touch the removed node's "
            "contents. We simply point the previous node past it. The node is "
            "still sitting there in memory, unchanged, and it is out of the "
            "list — because being in the list only ever meant being pointed "
            "at."
        ),
    ),
    dict(
        key="33-removeIf", op="removeIf", values=SHORT, arg="B,D",
        title="removeIf — edit in place",
        intro=(
            "Remove if. We're dropping every value that matches a test — here, "
            "B and D — in a single pass. Four nodes this time rather than "
            "five, because this is the longest run in the video and the "
            "pattern repeats. "
            "[[slnc 250]] "
            "This is the pattern you will write over and over in real code, "
            "and it is worth watching carefully. Two cursors, previous and "
            "current, walking together one behind the other. "
            "[[slnc 250]] "
            "The subtlety is at the end of each turn of the loop. When you "
            "delete a node, previous must *not* advance, because the node it "
            "was pointing at is gone. When you keep one, it must. Get that "
            "wrong and you skip an element every time you delete one — the "
            "commonest bug in this entire class."
        ),
    ),
    dict(
        key="34-clear", op="clear", values=VALUES, arg=None,
        title="clear — drop the references",
        intro=(
            "Clear, and it is over almost before it starts. "
            "[[slnc 250]] "
            "Set head to null, set tail to null, set size to zero. Five nodes "
            "and all of their contents are gone from the list in three "
            "assignments, whatever the list contained. "
            "[[slnc 250]] "
            "Nothing was deleted, of course. The nodes are exactly where they "
            "were a moment ago. It is just that the only reference into the "
            "chain has been dropped, so the whole thing is unreachable, and "
            "unreachable is what garbage means in Java. That is the entire "
            "operation."
        ),
    ),
    dict(
        key="40-reverse", op="reverse", values=SHORT, arg=None,
        title="reverse — turn every arrow round",
        intro=(
            "Now the classic algorithms, and the first of them is the "
            "interview question. Reverse the list, in place. Four nodes here, "
            "so the loop is easier to hold in your head. "
            "[[slnc 250]] "
            "Not a copy. Not a new list. The same four node objects, in the "
            "same places, with every arrow pointing the other way when we're "
            "finished. "
            "[[slnc 250]] "
            "Three pointers do it: previous, current, and one that remembers "
            "where we were about to go. That third one is not optional. The "
            "moment you flip an arrow backwards you have destroyed your only "
            "route to the rest of the list, so you have to save it first. "
            "Watch that save-flip-advance rhythm repeat, and watch what "
            "happens to head and tail at the very end, because they swap."
        ),
    ),
    dict(
        key="41-findMiddle", op="findMiddle", values=VALUES, arg=None,
        title="findMiddle — tortoise and hare",
        intro=(
            "Find the middle node, in one pass, without counting the list "
            "first. "
            "[[slnc 250]] "
            "The obvious way is to walk the list to measure it, then walk "
            "half of it again. This does it in a single walk with two "
            "cursors: one moving a node at a time, one moving two at a time. "
            "[[slnc 250]] "
            "Watch the gap between the two markers open up, and then watch "
            "where the slow one is standing at the instant the fast one runs "
            "off the end. It is in the middle, and it has to be, because it "
            "has been going at exactly half the speed the whole way. That is "
            "the whole trick, and it turns up again in the next two "
            "algorithms."
        ),
    ),
    dict(
        key="42-nthFromEnd", op="nthFromEnd", values=VALUES, arg="2",
        title="nthFromEnd — two cursors, held apart",
        intro=(
            "The second element from the end, again in one pass. "
            "[[slnc 250]] "
            "Same family of trick, different geometry. Instead of two "
            "different speeds, two cursors at the same speed, held a fixed "
            "distance apart. Send the first one two nodes ahead, then move "
            "both together until the leader falls off the end. "
            "[[slnc 250]] "
            "Watch the gap between the markers. It is set up at the start and "
            "then never changes, and that fixed gap is doing all the work: "
            "when the front cursor reaches null, the back one is standing "
            "exactly that many nodes from the end. No length, no second pass, "
            "no arithmetic."
        ),
    ),
    dict(
        key="43-hasCycle", op="hasCycle", values=VALUES, arg="1",
        title="hasCycle — Floyd's algorithm",
        intro=(
            "And the last one, which is the prettiest. Does this list loop "
            "back on itself? "
            "[[slnc 250]] "
            "We have deliberately broken the list first: the final node's "
            "arrow has been pointed back at index one instead of at null, so "
            "there is a loop in it. Walk this chain naively and you never "
            "come back. "
            "[[slnc 250]] "
            "The obvious fix is to remember every node you have visited in a "
            "hash set, and it works, and it costs memory proportional to the "
            "length of the list. Floyd's algorithm does it in two variables. "
            "Slow moves one, fast moves two, and if there is a loop the fast "
            "one is forced to lap the slow one and they land on the same "
            "node. Watch the two markers go round, and watch them meet."
        ),
    ),
]

CLOSING = [
    dict(
        key="90-costs",
        kind="panel",
        panel="costs",
        op="reverse",
        title="The Cost Table",
        narration=(
            "Scroll past the code and there is a table of every operation "
            "against what it costs, with the row for whichever operation you "
            "are running highlighted. "
            "[[slnc 300]] "
            "Read it now, after watching them all, and it should read as a "
            "summary of things you have just seen rather than a list to "
            "memorise. Everything at the front is constant time. Everything "
            "that needs a walk is linear. Remove last is linear even though "
            "we know where the last node is, because we cannot get back one "
            "step. There is nothing in that table that was not on the screen "
            "in the last twenty minutes."
        ),
    ),
    dict(
        key="91-compare",
        kind="panel",
        panel="compare",
        op="reverse",
        title="Against the Array List",
        narration=(
            "And at the bottom of the page, the comparison that actually "
            "decides whether you should use one of these. "
            "[[slnc 300]] "
            "Green where the linked list wins, red where it loses. It wins on "
            "inserting and deleting at the front, on splitting and joining, "
            "and on never having to copy itself when it grows. It loses on "
            "reading by position, on memory per element, and on cache "
            "behaviour — and that last one is worse in practice than the "
            "notation suggests, because every hop can be a fresh trip to main "
            "memory. "
            "[[slnc 300]] "
            "Which is why the honest summary is the last line there. In "
            "everyday Java, array list is usually the right default. Learn "
            "this structure because it is the substrate underneath so much "
            "else, and because the pointer work is the skill, not because you "
            "will reach for it often."
        ),
    ),
]

OUTRO = dict(
    key="99-outro",
    kind="outro",
    title="Thanks for Watching",
    body=[
        "Singly Linked List — the animation, explained",
        "",
        "Open docs/animation.html and drive it yourself.",
        "Questions and corrections are welcome in the comments.",
    ],
    narration=(
        "And that is the whole tool. "
        "[[slnc 300]] "
        "The last thing to say is the only thing that really matters: go and "
        "open it. Watching someone else press Step is worth something, but it "
        "is not the same as putting your own values in the box, guessing out "
        "loud what the next step will do, and finding out whether you were "
        "right. That loop is where the understanding actually comes from. "
        "[[slnc 300]] "
        "Thank you for watching all the way through. If it helped, a like "
        "genuinely does help this reach the next person trying to make sense "
        "of pointers. Subscribe if you want the rest of the series, and share "
        "it with whoever has got an interview coming up. I'm Jayasekhar "
        "Konduru. Go and press Step."
    ),
)


def plan():
    """The capture plan handed to capture_animation_steps.mjs."""
    items = []
    for scene in OPENING:
        items.append(dict(key=scene["key"], panel=scene["panel"]))
    for op in OPS:
        items.append(dict(key=op["key"], op=op["op"],
                          values=op["values"], arg=op["arg"]))
    for scene in CLOSING:
        items.append(dict(key=scene["key"], panel=scene["panel"],
                          op=scene.get("op")))
    return items

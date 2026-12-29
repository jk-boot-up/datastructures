"""The leftist heap: two hospitals whose waiting lists become one."""

from animkit import step
from stories.common import calls, costs, generic, side, tree

TITLE = "Leftist Heap"
SUBTITLE = "Two hospitals merge their waiting lists: only two short sides are walked, and the rest is not touched."
NORTH = "(7 4 (9 5 -))"
SOUTH = "(8 3 6)"
BOTH = "(((9 5 6) 4 7) 3 8)"


def story(v):
    steps = [
        step("One of two hospitals closes", "Two waiting lists become one",
             """Two hospitals each have a waiting list. The most urgent patient is called in first, and one is more urgent than nine. Tonight one hospital closes, and all its patients
             move to the other one. So two lists must become one. If the lists are heaps in arrays, the patients go in one by one. For one thousand patients, that is
             one thousand insertions.""",
             side(dict(type="array", index=False, cells=["4", "5", "7", "9"], title="North"),
                  dict(type="array", index=False, cells=["3", "6", "8"], title="South"), vertical=True), "how do they become one list?"),
        step("A heap with pointers", "A heap with pointers",
             """So we build the heap from nodes with pointers instead. North has four patients, and South has three. As in every heap, nobody is more urgent than the one
             above. So the most urgent patient is at the top: a four in North, and a three in South.""",
             side(tree(NORTH, {"4": "ok"}), tree(SOUTH, {"3": "ok"})), "North and South, the most urgent on top"),
        step("One side is always short", "One side is always short",
             """There is one more rule. From any node, an empty place is never nearer on the left than on the right. So the tree leans to the left, and that is why it is called
             leftist. The way that always goes right is short. In North, it is only four and five. Even with a million patients, it has
             nineteen at most.""",
             side(tree(NORTH, {"4": "hi", "5": "hi"}), tree(SOUTH, {"3": "hi", "6": "hi"})), "the right sides are short"),
        step("The two lists are merged", "Only the right sides are walked",
             """Now we merge. We walk down the two right sides together, and the more urgent one always goes above. Three is before four, four is before six, and five is before six.
             That is three comparisons, and everything that hangs on the left just comes along.""",
             side(tree(NORTH, {"4": "hi", "5": "hi", "7": "dim", "9": "dim"}), tree(SOUTH, {"3": "hi", "6": "hi", "8": "dim"})), "3, then 4, then 5, then 6"),
        step("The two lists are merged", "The sides change places",
             """On the way back up, the rule is checked at each node. Where the right side has become the longer one, the two sides change places. That costs nothing but two pointers.
             And here is the one list, with all seven patients, and the three on top.""",
             tree(BOTH, {"3": "ok", "4": "hi", "5": "hi", "6": "hi"}), "the long side goes to the left again"),
        step("Everything is a merge", "A new patient",
             """And now the nice part. Everything else is a merge too. A new patient arrives, with a two. One patient alone is a heap of one. So we merge it, with one comparison, and
             the two is on top.""",
             tree("(" + BOTH + " 2 -)", {"2": "new"}), "a new patient is a heap of one"),
        step("Everything is a merge", "The first one is called in",
             """When the most urgent patient is called in, two parts are left below, a left one and a right one. Both are heaps. So we merge them, and we have one heap again. Called in one after
             another, the patients come out as three, four, five, six, seven, eight, nine.""",
             tree(BOTH, {"3": "ok"}), "the two parts below are merged"),
    ]
    if v.recursive:
        steps.append(step("Good days and bad days", "The merge calls itself",
             """Here the merge is written so that it calls itself. The more urgent of the two tops stays above. Its right side is merged with the other heap, by the same
             method. When one of the two is empty, there is nothing left to do. There is one call for each step along the right sides. With two thousand patients that was fifteen calls at most,
             so the call stack cannot overflow.""",
             calls("join: 4 and 3", "join: 6 and 4", "join: 5 and 6", "join: 6 and nothing"), "one call for each step", show=["15 deep at most"]))
    if v.generic:
        steps.append(step("Any element with an order", "Whole patients in the heap",
             """The heap can hold any type that has an order. Here it holds patients with a name and an urgency. Ann has a six, Ben a four, and Cat, from the other hospital, a two. So Cat
             is called in first. """ + generic(v),
             dict(type="array", index=False, cells=["Cat 2", "Ben 4", "Ann 6"], marks={"0": "ok"}, title="called in"),
             "ordered by the urgency", show=["Cat 2, then Ben 4, then Ann 6"]))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? Two lists of one thousand patients were merged with thirteen comparisons, instead of one thousand insertions. A new patient took five on average, and eight at worst.
             Calling one in took ten on average, and fourteen at worst. So merging, inserting and removing are all O of log n, even at worst, whatever the order of arrival. Seeing who is first
             is O of one. The price is space, two pointers and a number for each patient, which is O of n. To sum up: keep one side short, and do all the work
             there. Thanks for watching.""",
             costs("comparisons to call one in, of 2,000", "best 0", "average 10.1", "worst 14"), "O(log n), even at worst", show=["13 comparisons, instead of 1,000 insertions"]))
    return side(tree(NORTH, {"4": "ok"}), tree(SOUTH, {"3": "ok"})), steps

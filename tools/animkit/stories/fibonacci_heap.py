"""The Fibonacci heap: a satnav that keeps finding better times."""

from animkit import step
from stories.common import costs, family, generic, side

TITLE = "Fibonacci Heap"
SUBTITLE = "A satnav keeps finding better times, so a value must become smaller at almost no cost."
TREE = "7(12 9(15) 11(20 14(18)))"


def story(v):
    def towns(*times, marks=None):
        spots = dict(Home=(0, 1), Ash=(1.7, 0), Bay=(1.7, 2), Cove=(3.7, 0), Dale=(3.7, 2))
        nodes = [[n, x, y, n] for n, (x, y) in spots.items()]
        cells = ["%s %s" % (n, t) for n, t in zip(spots, times)]
        return side(dict(type="graph", unit=100, directed=True, nodes=nodes, marks=marks or {},
                         edges=[["Home", "Ash", 4], ["Home", "Bay", 9], ["Ash", "Bay", 3], ["Ash", "Cove", 8], ["Bay", "Cove", 2],
                                ["Bay", "Dale", 7], ["Cove", "Dale", 3]]),
                    dict(type="array", index=False, cells=cells, title="best time so far, in minutes"), vertical=True)

    steps = [
        step("A satnav looks for the quickest way", "The first times",
             """A satnav looks for the quickest way from Home to Dale. It keeps the best time it knows for each town. From Home, Ash takes four minutes, and Bay takes nine. It always goes on from the nearest
             town, and that is Ash.""",
             towns(0, 4, 9, "?", "?", marks={"Home": "ok", "Home-Ash": "hi", "Home-Bay": "hi"}), "go on from the nearest town"),
        step("A satnav looks for the quickest way", "Better times are found",
             """From Ash, the way to Bay takes only three minutes more. So Bay takes seven, and not nine. Later, Cove and Dale also get better times. In the end, Dale takes twelve minutes. So a satnav
             needs a heap where times often become smaller. That happens much more often than taking one out, so it should cost almost nothing.""",
             towns(0, 4, 7, 9, 12, marks={"Home-Ash": "ok", "Ash-Bay": "ok", "Bay-Cove": "ok", "Cove-Dale": "ok", "Dale": "ok"}), "three times, a time became smaller"),
        step("A new time is a tree of its own", "A new time is a tree of its own",
             """Let us look at such a heap. Nine times come in. Each one just joins the others in a ring, as a tree with a single node. Nothing is put in order. The heap only remembers which one
             is the smallest, the three.""",
             dict(type="ring", points=[[i * 40, t] for i, t in enumerate([3, 12, 7, 15, 9, 20, 11, 18, 14])], marks={"3": "ok"}), "a ring, and the smallest is remembered"),
        step("Tidied up when the first one leaves", "Tidied up when the first one leaves",
             """Now the three leaves, and we need to find the next smallest one. So we tidy up. Trees with the same number of nodes right below the top are joined, and the larger top goes below the
             smaller one. After seven joins, one tree is left, and the seven is on top.""",
             family(TREE, {"7": "ok"}), "seven joins, and one tree"),
        step("A time becomes smaller", "A time becomes smaller",
             """The satnav finds a better way, and the twenty becomes a six. That is less than the eleven above it, which is not allowed. We do not let it climb. We simply take it off, and it
             is a tree of its own. That is one cut. And we make a mark at the eleven: it has lost one.""",
             family("6 | 7(12 9(15) 11(14(18)))", {"6": "new", "11": "hi"}), "one cut, and a mark at the 11"),
        step("Nobody loses two", "Another one is taken off",
             """Then the fourteen becomes a five. It is taken off as well, and the eighteen below it comes along.""",
             family("5(18) | 6 | 7(12 9(15) 11)", {"5": "new", "18": "new", "11": "bad"}), "the 11 has lost a second one"),
        step("Nobody loses two", "Nobody loses two",
             """But now the eleven has lost two, and the rule is that nobody loses two. So the eleven is taken off too, and its mark is gone. Because of this rule, a tree always keeps many nodes for its
             height. The proof of that uses the Fibonacci numbers, and that is where the name comes from.""",
             family("5(18) | 6 | 7(12 9(15)) | 11", {"5": "ok", "11": "new"}), "two cuts, and four trees"),
    ]
    if v.generic:
        steps.append(step("Any element with an order", "Minutes and kilometres",
             """The heap can hold any type that has an order. Here it holds ways, with minutes and kilometres. One way takes forty-five minutes, and the other one fifty. Then the other one becomes just as quick, and it is
             shorter. So now it is the best. """ + generic(v),
             side(dict(type="array", index=False, cells=["45 min, 60 km", "50 min, 40 km"], marks={"0": "ok"}, title="before"),
                  dict(type="array", index=False, cells=["45 min, 38 km", "45 min, 60 km"], marks={"0": "ok"}, title="after"), vertical=True), "first the minutes, then the kilometres"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? One thousand times came in, with nothing to do. The first removal after that had to join nine hundred and ninety-four trees. Then each of the thousand became smaller, with
             less than one cut on average, and four at worst. So inserting, merging and seeing the first are O of one. Making a value smaller is O of one on average. Removing is O of log n on average, and O of n for
             a single one at worst. The space is O of n, but there are four pointers, a number and a mark for each element. So in real programs, a simpler heap is often quicker. To sum up: put off the work,
             but never let the trees become thin. Thanks for watching.""",
             costs("cuts when a value becomes smaller", "best 0", "average 0.6", "worst 4"), "O(1) on average to make a value smaller", show=["joins 994 trees"]))
    return family(TREE, {"7": "ok"}), steps

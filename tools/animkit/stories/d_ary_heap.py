"""The d-ary heap: the same emergency department, with fewer rows to climb."""

from animkit import step
from stories.common import calls, costs, generic, rows, side

TITLE = "d-ary Heap"
SUBTITLE = "The same emergency department with four patients below each one instead of two: fewer rows, and a shorter climb."


def four(cells, marks=None, title=None):
    """Equal numbers are told apart by a hidden mark, so 6 and the later 6 are two patients."""
    return rows(cells, marks, title, ways=4, boxes=True, text=22, box_h=46, box_w=46, dy=96)


NINE = [2, 3, 8, "6~6", 4, 7, 9, 5, "late~6"]


def story(v):
    steps = [
        step("A long way up", "A long way up",
             """In a binary heap, nobody is more urgent than the one above, and below each patient there are two others. A million patients make twenty
             rows. Somebody very urgent comes in at the end, and has to climb them all. Can the way be made shorter?""",
             costs("rows for a million patients", "two below each: 20", "four below each: 11") | dict(marks={"0": "bad", "1": "ok"}), "fewer rows, a shorter way", ["a million", "climb"]),
        step("Four below each, instead of two", "Four below each",
             """Yes. Let each patient have four others below, instead of two. The rule is the same as before: nobody is more urgent than the
             one above. But now the rows are wider, and there are fewer of them. A million patients make only eleven rows. This is a d-ary heap, where d is
             the number of ways down. Here d is four.""",
             four(NINE, {2: "ok"}), "wider rows, and fewer of them"),
        step("Four below each, instead of two", "Still one array",
             """The rows are still kept one after another in one array. Where is the one above? Take the place, subtract one, and divide by four. For place seven, that gives
             one. So above the five is the three.""",
             side(four(NINE, {5: "hi", 3: "ok"}), dict(type="array", cells=[2, 3, 8, 6, 4, 7, 9, 5, 6], marks={"7": "hi", "1": "ok"}), vertical=True), "above place i is place (i - 1) / 4", ["above place"]),
        step("Somebody very urgent", "Climbing is cheaper",
             """A one comes in at the end, and climbs past the eight and past the two. In each row it is compared with only one patient, the one
             above. So with fewer rows, climbing gets cheaper. Two comparisons, and the one is at the top.""",
             four([1, 3, 2, "6~6", 4, 7, 9, 5, "late~6", 8], {1: "new", 2: "hi", 8: "hi"}), "one comparison in each row"),
        step("The first is called in", "Sinking takes more care",
             """The one is called in, and the last patient, the eight, takes the empty place. It has to sink. But first we must find the most
             urgent of the four below, and that needs more comparisons than with two. So the way down is shorter, but each step costs
             more.""",
             four(NINE, {2: "ok", 3: "hi", 8: "hi", "6": "hi", 4: "hi"}), "all four below are compared"),
        step("How many ways are best?", "How many ways are best?",
             """So how many ways down are best? The demo tried it with one thousand patients. With two ways, putting all in takes over two thousand comparisons, and with
             sixteen ways only half as many. But calling all in is cheapest with two or three, and with sixteen it is more than twice as much. If many come in and few are called,
             take more ways. Otherwise, three or four are a good choice.""",
             dict(type="grid", cell_w=150, cell_h=52, text=20, rows=[["2,234", "14,952"], ["1,711", "14,931"], ["1,537", "16,312"], ["1,304", "22,789"], ["1,184", "36,394"]],
                  row_labels=["2 ways", "3 ways", "4 ways", "8 ways", "16 ways"], col_labels=["put in", "call in"], marks={"4,0": "ok", "0,0": "bad", "1,1": "ok", "4,1": "bad"}),
             "comparisons for 1,000 patients"),
    ]
    if v.recursive:
        steps.append(step("Good days and bad days", "One call for each row",
             """In this project, climbing and sinking are functions that call themselves, once for each row. With four ways down, one thousand patients
             make only six rows. So there are never more than six calls.""",
             calls("place 9: above is 8", "place 2: above is 2", "place 0: the top"), "one call for each row", ["call stack"]))
    if v.generic:
        steps.append(step("Any element with an order", "Patients with names",
             """As in every heap, the elements can be anything with an order. Here they are patients with a name, ordered by the urgency. """ + generic(v),
             dict(type="array", index=False, cells=["Ben 2", "Cat 4", "Ann 6"], marks={"0": "ok"}), "Ben is first, then Cat, then Ann"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? With four ways down, a new patient climbs half a row on average, and four at worst. The last one sinks four rows on average, and five at worst. Looking who is first
             is O of one. Putting in is O of log n, divided by log d. Calling in is that number multiplied by d. The space is one array, O of n.
             And the four below a place lie side by side in memory, which a real computer reads very quickly. To sum up: the number of ways is a
             choice, between a short way up and an easy way down. Thanks for watching.""",
             side(costs("moves to put somebody in", "best 0", "average 0.5", "worst 4"), costs("moves to call somebody in", "best 0", "average 4.0", "worst 5"), vertical=True),
             "a short way up, or an easy way down", ["each put in", "each called in", "first: O(1)", "with d ways|d x log", "space", "side by side", "already in"]))
    return four(NINE, {2: "ok"}), steps

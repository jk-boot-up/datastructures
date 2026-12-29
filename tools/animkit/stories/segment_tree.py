"""The segment tree: rain between any two days."""

from animkit import step
from stories.common import calls, costs, side

TITLE = "Segment Tree"
SUBTITLE = "Rain between any two days: sums of pairs, and of pairs of pairs, are kept ready, so a few of them give any answer."


def rain(days, marks=None, op=sum):
    """The days at the bottom, and above each pair its sum. A mark's key is "first-last"."""
    def node(a, b):
        me = "%d-%d~%d" % (a, b, op(days[a:b + 1]))
        m = (a + b) // 2
        return [me] if a == b else [me, node(a, m), node(m + 1, b)]
    return dict(type="tree", boxes=True, tree=node(0, len(days) - 1), marks=marks or {}, text=22, box_h=46, box_w=52, dy=84)


DAYS, FIXED = [3, 0, 5, 2, 8, 1, 0, 4], [3, 0, 7, 2, 8, 1, 0, 4]


def story(v):
    steps = [
        step("Rain between any two days", "How much rain?",
             """A weather station writes down the rain of each day. How much fell from day one to day six? We count from zero, as
             programmers do. Adding six numbers is easy. But for a whole year, and for thousands of such questions, it is a lot of adding. Running totals would answer
             at once. But when one day is corrected, every total after it is wrong.""",
             dict(type="array", cells=DAYS, marks={str(i): "hi" for i in range(1, 7)}), "from day 1 to day 6"),
        step("Sums of pairs, and pairs of those", "Pairs, and pairs of pairs",
             """So we keep some sums ready. The days are in the lowest row. Above each two days stands their sum. Above each two of those sums
             stands their sum again. And at the top is the rain of all eight days, twenty three. This is a segment tree. Each
             number stands for a segment, a stretch of days.""",
             rain(DAYS, {"0-7": "hi"}), "each number is the sum of the two below it"),
        step("A few ready sums make the answer", "Only four sums",
             """Now, how much fell from day one to day six? Take the largest ready pieces that fit. Day one alone, days two and three together, days
             four and five together, and day six alone. Four numbers instead of six. For the second half of the days, one number is enough,
             because that sum is ready.""",
             rain(DAYS, {"1-1": "ok", "2-3": "ok", "4-5": "ok", "6-6": "ok"}), "day 1, days 2 and 3, days 4 and 5, day 6"),
        step("A correction", "A correction",
             """Then somebody finds a mistake. On day two it was seven, not five. Which sums change? Only those above day two: one number in each
             row. The other sums do not contain that day, and stay as they are.""",
             rain(FIXED, {"2-2": "new", "2-3": "hi", "0-3": "hi", "0-7": "hi"}), "one number changes in each row"),
        step("The wettest day", "The wettest day",
             """The same tree can answer another question. Keep the larger of each pair, instead of the sum. Then the wettest day in any
             stretch is found by the same steps. Running totals cannot do this, because a largest value cannot be taken away
             again.""",
             rain(FIXED, {"0-7": "hi", "4-7": "hi", "4-5": "hi", "4-4": "ok"}, op=max), "the larger of each pair"),
    ]
    if v.recursive:
        steps.append(step("Good days and bad days", "Asking the two halves",
             """In this project, a question is answered by a function that calls itself. If the stretch is ready, it returns the
             sum. If not, it asks the left half and the right half, and adds the two answers. The calls go down one row each time, so for a whole
             year only ten are waiting.""",
             calls("days 0 to 7", "days 0 to 3", "days 0 to 1", "day 1: 0"), "one call for each row", ["call stack"]))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? For a year of three hundred and sixty five days, all possible questions were asked. Adding up the
             days takes one hundred and twenty two numbers on average. The tree takes six, and never more than fourteen. So a
             question is O of log n, and so is a correction. The space is O of n. To sum up: keep the sums of growing pieces ready, and
             both questions and changes are quick. Thanks for watching.""",
             side(costs("adding up the days", "best 1", "average 122.3", "worst 365"), costs("with the tree", "best 1", "average 6.4", "worst 14"), vertical=True),
             "O(log n) for a question and for a change", ["questions about a year", "adding up", "with the tree", "sum and largest", "set", "space", "already in"]))
    return rain(DAYS), steps

"""The interval tree: the calendar of a meeting room."""

from animkit import step
from stories.common import costs, generic, side, tree

TITLE = "Interval Tree"
SUBTITLE = "The calendar of a meeting room: is it free, or does a new meeting clash with another?"
ALL = "((8-11 9-10/11 -) 11-12/18 (13-14 14-16/18 15-18))"
MEETINGS = ["8-11", "9-10", "11-12", "13-14", "14-16", "15-18"]


def day(new=None, marks=None):
    """The hours from 8 to 18, with one row for each meeting."""
    marks, rows, colour = marks or {}, [], {}
    for r, m in enumerate(MEETINGS + ([new] if new else [])):
        a, b = map(int, m.split("-"))
        rows.append([m if h == a else "" for h in range(8, 18)])
        for h in range(a, b):
            colour["%d,%d" % (r, h - 8)] = "new" if m == new else marks.get(m, "cold")
    return dict(type="grid", rows=rows, marks=colour, sparse=True, cell_w=70, cell_h=40, text=17, col_labels=list(range(8, 18)))


def meetings(t=ALL, marks=None):
    return tree(t, marks, r=33, dx=92, dy=104)


def story(v):
    steps = [
        step("Is the room free?", "Is the room free?",
             """This is the calendar of a meeting room. A meeting lasts from one hour to another, such as from nine to ten.
             Somebody wants the room from twelve to thirteen. Is it free? In a list, every meeting must be looked at, because a long one may have started
             early and may still go on.""",
             day("12-13"), "which meetings clash with a new one?"),
        step("In order of the start", "Start, and latest end",
             """So we keep the meetings in a search tree, in the order of their start. Earlier ones are on the left, and later ones on the
             right. And each node knows one thing more: the latest end of all meetings in its part of the tree. It is the small number at
             its side. At the top it is eighteen, because the last meeting ends then.""",
             meetings(marks={"11-12": "hi"}), "small number: the latest end in this part"),
        step("Whole parts left out", "Whole parts left out",
             """Is the room free from twelve to thirteen? Look at the left part. Its latest end is eleven, so everything there is over before twelve. The whole
             part can be left out. On the right, the meetings start at thirteen or later. The room is free, after looking at only three of
             six.""",
             meetings(marks={"11-12": "hi", "14-16": "hi", "13-14": "hi", "9-10": "dim", "8-11": "dim"}), "all on the left has ended by 11", ["12-13", "all to the left"]),
        step("Whole parts left out", "A clash",
             """And from sixteen to seventeen? The way leads to the right, and there is a meeting from fifteen to eighteen, so
             they clash. The one from fourteen to sixteen is no clash. It ends just when the new one would begin.""",
             meetings(marks={"11-12": "hi", "14-16": "hi", "15-18": "bad"}), "15-18 is still going on", ["16-17", "no clash"]),
        step("Everybody to be asked", "All clashes",
             """Sometimes one clash is not enough, and we want all of them. Somebody needs the room from ten to fourteen, and wants to ask everybody who is in the
             way. The search now goes into both sides, but still leaves out the parts that cannot matter. It finds three
             meetings.""",
             day("10-14", {"8-11": "bad", "11-12": "bad", "13-14": "bad", "9-10": "dim", "14-16": "dim", "15-18": "dim"}), "three meetings are in the way"),
        step("A meeting called off", "A meeting called off",
             """The last meeting is called off, and its node leaves the tree. The latest ends above it must be corrected, on the way back up to the
             top. Now it is sixteen everywhere. And the room is free from sixteen to seventeen.""",
             meetings("((8-11 9-10/11 -) 11-12/16 (13-14 14-16/16 -))", {"11-12": "hi", "14-16": "hi"}), "the latest ends are corrected on the way up"),
    ]
    if v.generic:
        steps.append(step("Times of our own", "Hours and minutes",
             """Whole hours are not enough for a real calendar. Here a time has hours and minutes, and the tree only needs to know which of
             two times is earlier. """ + generic(v),
             dict(type="array", index=False, cells=["9:30-10:15", "10:00-10:15"], marks={"0": "bad", "1": "new"}), "a clash of only fifteen minutes"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? Among one thousand meetings that were booked in a mixed order, twelve are looked at on average, and twenty three
             at worst. But if they were booked from first to last, the tree is one long line, and it can be all of them. So one clash is
             found in O of log n on average, and O of n at worst. """ +
             ("The recursive form makes one call for each row, so a very long line would be dangerous for it. " if v.recursive else "") +
             """Turning the tree, as an A V L tree does, would repair that. The space is O of n. To sum up: one more number in each node tells us which parts we can
             skip. Thanks for watching.""",
             side(costs("booked in a mixed order", "best 1", "average 11.6", "worst 23"), costs("booked from first to last", "best 1", "average 500.5", "worst 1,000"), vertical=True),
             "O(log n) on average"))
    return meetings(), steps

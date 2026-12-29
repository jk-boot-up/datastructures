"""The Fenwick tree: steps counted by a watch."""

from animkit import step
from stories.common import costs, side

TITLE = "Fenwick Tree"
SUBTITLE = "Steps counted by a watch: each entry covers only the last few days, so totals and changes are both quick."
COVER = {1: 1, 2: 2, 3: 1, 4: 4, 5: 1, 6: 2, 7: 1, 8: 8}
ENTRY, LATER = [4, 11, 3, 20, 5, 13, 2, 44], [4, 11, 5, 22, 5, 13, 2, 46]


def entries(values, marks=None):
    """One row for each size of an entry. A mark for an entry colours all the days it covers."""
    rows, colour = [], {}
    for r, size in enumerate((8, 4, 2, 1)):
        row = [""] * 8
        for i in range(1, 9):
            if COVER[i] == size:
                row[i - 1] = values[i - 1]
                for d in range(i - size, i):
                    colour["%d,%d" % (r, d)] = (marks or {}).get(i, "cold" if marks is None else "dim")
        rows.append(row)
    return dict(type="grid", rows=rows, marks=colour, sparse=True, cell_w=70, cell_h=52, text=22,
                row_labels=["8 days", "4 days", "2 days", "1 day"], col_labels=["day %d" % d for d in range(1, 9)])


def story(v):
    steps = [
        step("How far so far?", "How far so far?",
             """A watch counts steps, in thousands, on each of eight days. How many were made up to day seven? With running totals, the answer is ready at once. But then a
             walk is added late, to day three. Now the total of day three is wrong, and of every day after it. Six
             numbers must be changed.""",
             side(dict(type="array", first_index=1, cells=[4, 7, 3, 6, 5, 8, 2, 9], marks={"2": "new"}, title="steps on each day"),
                  dict(type="array", first_index=1, cells=[4, 11, 14, 20, 25, 33, 35, 44], marks={str(i): "bad" for i in range(2, 8)}, title="running totals"), vertical=True), "one late walk changes six totals"),
        step("Totals of a few days each", "Totals of a few days",
             """So let each entry cover only some days, not all. In the picture, a long bar is an entry that covers many days, and the number stands at the
             end of its bar. Entries one, three, five and seven cover one day. Two and six cover two. Four covers four days, and
             eight covers all eight. This is a Fenwick tree. In memory it is only one simple array of eight numbers.""",
             entries(ENTRY), "each entry covers the days of its bar"),
        step("The total up to a day", "Three bars make a total",
             """How many steps up to day seven? Start at entry seven, which covers only that day. Before it comes entry six,
             for days five and six. Before that comes entry four, for the first four days. Two, thirteen and twenty: that makes thirty five. For the days from three to
             six, take the total of day six, and subtract the total of day two.""",
             entries(ENTRY, {7: "ok", 6: "ok", 4: "ok"}), "2 and 13 and 20 make 35"),
        step("A walk added late", "A walk added late",
             """Now the late walk, two thousand steps on day three. Which entries cover day three? Entry three itself, entry
             four, and entry eight. Three numbers change, and not six. All the others know nothing about that day.""",
             entries(LATER, {3: "new", 4: "new", 8: "new"}), "only three entries cover day 3"),
        step("When was the goal reached?", "When was the goal reached?",
             """On which day were thirty thousand steps reached? Start with the longest bar, and go to shorter ones, and take each that does not go too
             far. After day five it is twenty seven thousand, and after day six it is thirty five. So it was on day
             six.""",
             dict(type="array", first_index=5, cells=[27, 35], marks={"0": "hi", "1": "ok"}, pointers=[[0, "no"], [1, "yes"]]), "thirty thousand, on day 6"),
        step("Good days and bad days", "What it costs",
             """What does it cost? In a year, one late change to the running totals means one hundred and eighty three
             numbers on average. Here it is five, and never more than nine. A total needs about four entries. So both are O of log
             n. The space is O of n, only one number for each day. It cannot find the best day of a week, though, because a largest value cannot be
             taken away again. To sum up: when totals are often asked and numbers often change, this small array does both quickly. Thanks for
             watching.""",
             side(costs("running totals: one change", "best 1", "average 183.0", "worst 365"), costs("this tree: one change", "best 1", "average 4.6", "worst 9"), costs("this tree: one total", "best 1", "average 4.1", "worst 8"), vertical=True),
             "O(log n) for both"),
    ]
    return entries(ENTRY), steps

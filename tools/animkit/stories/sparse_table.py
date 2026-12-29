"""The sparse table: the coldest day in any range of a year's temperatures."""

from animkit import step
from stories.common import costs, side

TITLE = "Sparse Table"
SUBTITLE = "The coldest day in any range of a year, always after two looks."
WEEK = [5, 3, 6, 1, 4, 2, 7, 3]


def story(v):
    rows = [WEEK]
    for k in range(3):
        half = 1 << k
        rows.append([min(rows[-1][i], rows[-1][i + half]) for i in range(len(WEEK) - 2 * half + 1)])

    def days(marks=None, title="degrees on day 0 to 7"):
        return dict(type="array", cells=WEEK, marks={str(i): m for i, m in (marks or {}).items()}, title=title)

    def table(count=4, marks=None):
        return dict(type="grid", rows=[r + [""] * (8 - len(r)) for r in rows[:count]], row_labels=["1 day", "2 days", "4 days", "8 days"][:count], col_labels=[str(i) for i in range(8)],
                    cell_w=56, cell_h=46, marks=marks or {})

    def span(first, last, how):
        return {i: how for i in range(first, last + 1)}

    steps = [
        step("The coldest day from here to there", "The coldest day from here to there",
             """Somebody has written down the temperature of each day. Here are eight days. Which was the coldest from day one to day six? We could read all these days, one after another. But there will be many such questions, about long ranges too.
             So let us prepare something.""",
             days(span(1, 6, "hi")), "which is the lowest from day 1 to day 6?"),
        step("Work out some answers before", "Answers for two days",
             """We work out some answers before anybody asks. The first row is just the days. In the second row is the lower one of each two days in a row. Five and three: that is three. Three and six: three. Six and one: one. And so on.""",
             table(2, {"0,0": "hi", "0,1": "hi", "1,0": "ok"}), "the lower one of 5 and 3"),
        step("Work out some answers before", "Then four, then eight",
             """The next row is for four days in a row. We do not read four days for that. We take two answers from the row before, for two days each. So here it is the lower one of three and one. The last row is for all eight days. """
             + ("""Each call makes one row, and leaves the other rows to the next call.""" if v.recursive else """Each row needs only the row before it."""),
             table(4, {"1,0": "hi", "1,2": "hi", "2,0": "ok"}), "four days are two times two days"),
        step("Two answers are enough", "Two answers are enough",
             """Now the question: day one to day six. That is six days, and there is no row for six. But there is a row for four. We take the four days that begin with day one, and the four days that end with day six. Together they cover the whole range. The
             lower one of the two answers is one degree, on day three. Two looks, and we are done.""",
             side(days({**span(1, 2, "hi"), **span(3, 4, "ok"), **span(5, 6, "hi")}), table(4, {"2,1": "ok", "2,3": "ok"}), vertical=True), "days 1 to 4, and days 3 to 6", show=["so the coldest was day 3, after 2 looks"]),
        step("Two answers are enough", "Some days are in both",
             """But wait, day three and day four are in both ranges! That does no harm. If we look at a day twice, the coldest day is still the coldest. For a sum, it would be wrong, because these days would count twice. So this only works for questions
             like the lowest, or the highest.""",
             days({**span(1, 2, "cold"), **span(3, 4, "ok"), **span(5, 6, "cold")}, "days 3 and 4 are looked at twice"), "looking twice does no harm"),
        step("A whole year", "A whole year",
             """For a whole year, the table has nine rows. The first row has all three hundred and sixty-five days, and the last one has ranges of two hundred and fifty-six days. That is less than three thousand entries. Which was the coldest day of the
             whole year? Again, only two looks.""",
             dict(type="grid", rows=[["365"], ["364"], ["362"], ["358"], ["..."], ["110"]], row_labels=["1 day", "2 days", "4 days", "8 days", "...", "256 days"], col_labels=["answers"], cell_w=110, cell_h=40, marks={"5,0": "ok"}),
             "nine rows for a year", show=["9 rows, and 2,783 entries|9 rows, and 2783 entries"]),
        step("Good days and bad days", "What it costs",
             """What does it cost? Every question takes two looks, at best, on average and at worst. So that is always O of one. To read all days of the range would take ninety-five looks on average, and up to three hundred and forty-six. To make the
             table is O of N times log N, and it takes as much space. """ + ("""There is one call for each row, so the call stack cannot overflow. """ if v.recursive else "")
             + """And there is a price: when one temperature changes, the table has to be made again. To sum up: work out a few answers before, and put any other answer together from two of them. Thanks for watching.""",
             costs("looks for one question", "best 2", "average 2.0", "worst 2"), "always O(1)"),
    ]
    return table(4, {"2,1": "ok", "2,3": "ok"}), steps

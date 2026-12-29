"""The count-min sketch: which hashtags are trending right now?"""

from animkit import step
from stories.common import costs, generic, side

TITLE = "Count-Min Sketch"
SUBTITLE = "A small table of counters that tells which hashtags come most often."
FULL = [[0, 0, 0, 0, 0, 2, 7, 5], [0, 0, 12, 0, 2, 0, 0, 0], [3, 2, 5, 4, 0, 0, 0, 0]]
RAIN, NEWS = ["0,7", "1,2", "2,2"], ["0,5", "1,2", "2,0"]


def story(v):
    def table(rows, marks=None, title=None):
        p = dict(type="grid", rows=rows, row_labels=["row 0", "row 1", "row 2"], col_labels=[str(i) for i in range(8)], cell_w=56, cell_h=46, marks=marks or {})
        return dict(p, title=title) if title else p

    def at(places, how):
        return {p: how for p in places}

    first = [[1 if "%d,%d" % (r, c) in RAIN else 0 for c in range(8)] for r in range(3)]
    merged = [[n + (2 if "%d,%d" % (r, c) in RAIN else 0) for c, n in enumerate(row)] for r, row in enumerate(FULL)]
    steps = [
        step("Which hashtags are trending?", "Which hashtags are trending?",
             """In a social network, many posts come in every second, and each has a hashtag. We want to know which tags come most often right now. We could keep one counter for each tag. But then we need the names of all tags, and most of
             them come only once. Is there a way with less?""",
             dict(type="array", index=False, cells=["#rain", "#cats", "#rain", "#cup", "#tag7", "#rain"], cell_w=92, marks={"0": "hi", "2": "hi", "5": "hi"}), "one post after another"),
        step("A small table of counters", "A small table of counters",
             """We take a table that never grows. Here it has three rows and eight columns. A post comes in with the tag rain. The hash of the tag picks one counter in each row: column seven, column two, and column two again. Each of the three goes up by
             one. The name of the tag is not stored.""",
             table(first, at(RAIN, "new")), "#rain has one counter in each row"),
        step("Tags share a counter", "Tags share a counter",
             """More posts come in: five with rain, four with cats, three with cup, and two with moon. There are more tags than columns, so sometimes tags share a counter. In row one, column two, there is a twelve. Rain, cats and cup are all counted
             there.""",
             table(FULL, {"1,2": "bad"}), "5 + 4 + 3 = 12"),
        step("The smallest one is the best", "The smallest one is the best",
             """How often was rain there? Its three counters say five, twelve and five. Which one is right? The other tags can only make a counter larger, never smaller. So the smallest one is the closest: five. And that is right.""",
             table(FULL, {"0,7": "ok", "1,2": "dim", "2,2": "ok"}), "the smallest of 5, 12 and 5"),
        step("The smallest one is the best", "It can be too large",
             """And the tag news? Its counters say two, twelve and three. So the answer is two. But there was no post with news at all! All three counters are used by others too. So the answer can be too large. But it can never be too small.""",
             table(FULL, dict(at(NEWS, "hi"), **{"0,5": "bad"})), "2 instead of 0"),
        step("Two countries", "Two countries",
             """Another country has counted its own posts, in a table of the same size. It had two posts with rain. To get one table for both countries, we just add up the counters, one by one. Now rain has seven.""",
             side(table(FULL, None, "here"), table(merged, at(RAIN, "new"), "both together"), vertical=True), "add up the counters"),
        step("What is trending now?", "What is trending now?",
             """Now a real minute, with one hundred thousand posts and seventy-seven thousand different tags. The table has only eight thousand counters. Each post gives us the new count of its tag, and when that is one thousand, the tag goes on the list of
             trends. All five popular tags are found. And their counts are only a little too large.""",
             dict(type="grid", rows=[["8036", "8000"], ["6027", "6000"], ["4035", "4000"], ["3034", "3000"], ["2029", "2000"]], row_labels=["#final", "#rain", "#cats", "#cup", "#moon"],
                  col_labels=["counted", "really"], cell_w=110, cell_h=44, marks={"%d,0" % i: "ok" for i in range(5)}), "a little too large, never too small", show=["#final 8036, really 8000"]),
    ]
    if v.generic:
        steps.append(step("Any element with a hash", "Any element with a hash",
                          """The table works for other things too, for example for a tag together with a country. It never looks at the element itself. It only needs its hash. """ + generic(v),
                          dict(type="buckets", names=["#rain, Spain", "#rain, France"], buckets=[[2], [1]]), "it only needs a hash", show=["#rain in Spain 2, in France 1"]))
    steps.append(
        step("Good days and bad days", "What it costs",
             """What does it cost? To count a tag, or to ask for one, we look at one counter in each row. So that is always O of D, for D rows, at best, on average and at worst. Here it is four. To add up two tables is O of W times D, for W columns.
             The space is O of W times D too, and it never grows. The price is that the answers are a bit too large, here by thirty-two on average. For a tag that came once, that is useless. For a tag with thousands, it does not matter.
             To sum up: if only the large numbers are interesting, a small table is enough. Thanks for watching.""",
             costs("counters looked at for each tag", "best 4", "average 4.0", "worst 4"), "O(d) for d rows", show=["best 4, average 4.0, worst 4", "average 32.2"]))
    return table(FULL, at(RAIN, "hi")), steps

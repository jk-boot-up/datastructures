"""The edge list: every road with its length, sorted for planning a cable."""

from animkit import step
from stories.common import costs, generic, side

TITLE = "Edge List"
SUBTITLE = "All roads in one list, sorted by length, to plan the shortest cable for five villages."
SPOT = {"Ash": (0, 0), "Bay": (1.9, 0), "Cove": (0.95, 1.5), "Dale": (3, 1.5), "Elm": (2, 2.8)}
ROADS = [("Ash", "Bay", 5), ("Cove", "Elm", 9), ("Bay", "Cove", 4), ("Cove", "Dale", 8), ("Dale", "Elm", 6), ("Ash", "Cove", 3), ("Bay", "Dale", 7)]
SORTED = sorted(ROADS, key=lambda r: r[2])


def land(marks=None):
    return dict(type="graph", unit=100, nodes=[[n, *SPOT[n]] for n in SPOT], edges=[list(r) for r in ROADS], marks=marks or {})


def listing(roads, marks=None, title=None):
    p = dict(type="grid", rows=[list(map(str, r)) for r in roads], cell_w=78, cell_h=38, col_labels=["from", "to", "km"],
             marks={"%d,%d" % (i, j): m for i, m in (marks or {}).items() for j in range(3)})
    return dict(p, title=title) if title else p


def story(v):
    def planned(taken, left):
        return side(land(dict({"%s-%s" % SORTED[i][:2]: "ok" for i in taken}, **{"%s-%s" % SORTED[i][:2]: "bad" for i in left})),
                    listing(SORTED, {**{i: "ok" for i in taken}, **{i: "bad" for i in left}}))

    steps = [
        step("Every road with its length", "Every road with its length",
             """Here are five villages and seven roads, and each road has a length in kilometres. The simplest way to store them is one list. Each entry says from where, to where, and how long. The order does not matter
             yet, and a new road just goes to the end.""",
             side(land(), listing(ROADS)), "seven roads, seven entries"),
        step("Is there a road", "Is there a road?",
             """Is there a road from Elm to Dale? We have to read the list from the front, and find it at the fifth look. From Ash to Elm? There is none, but to be sure, we have to look at all seven. So for such
             questions, this list is not good.""",
             listing(ROADS, {0: "hi", 1: "hi", 2: "hi", 3: "hi", 4: "ok"}), "five looks to find it, seven to be sure"),
        step("The shortest road first", "The shortest road first",
             """But there is one thing it can do very well. We can sort it. Now the shortest road is first, from Ash to Cove, and the longest one is last.""",
             side(listing(ROADS, title="before"), listing(SORTED, {0: "ok"}, title="sorted")), "sorted by the length"),
        step("The cable gets planned", "The cable gets planned",
             """What is that good for? Each village needs a cable for the internet, and the cable runs along the roads. It should be as short as possible. So we take the shortest road first, from Ash to Cove. Then the next one,
             from Bay to Cove.""",
             planned([0, 1], []), "take the shortest roads first"),
        step("The cable gets planned", "One is left out",
             """The next one is from Ash to Bay. But these two are connected already, through Cove. So this road is not needed, and we leave it out.""",
             planned([0, 1], [2]), "Ash and Bay are connected already"),
        step("The cable gets planned", "Four roads are enough",
             """We take Dale to Elm, and then Bay to Dale. Now all five villages are connected, and the two longest roads are left out. Four roads and twenty kilometres of cable, and there is no shorter way. This method
             is called Kruskal's algorithm.""",
             planned([0, 1, 3, 4], [2, 5, 6]), "four roads, 20 kilometres"),
        step("A road is closed", "A road is closed",
             """Then the road from Ash to Cove is closed. We take it out, and the last entry goes to its place, so that nothing else has to move. Then we sort and plan again. Now it is twenty-two kilometres.""",
             listing([SORTED[-1]] + SORTED[1:-1], {0: "new"}), "the last entry fills the gap"),
    ]
    if v.generic:
        steps.append(step("Any type of vertex", "Any type of village",
             """The villages can be of any type, because the list only works with their numbers. Here each village has a name and a number of people. """ + generic(v),
             dict(type="graph", unit=120, nodes=[["0", 0, 0, "Ash"], ["1", 2, 0, "Bay"]], edges=[["0", "1", 5]], marks={"0": "ok", "1": "ok"}), "Ash with 300 people, Bay with 120"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? We looked for each of one thousand roads once. That took one look at best, five hundred on average, and a thousand at worst. So finding a road is O of e, where e is the number of roads. Adding one is
             O of one on average. Sorting is O of e times log e. The space is O of n plus e, with just one entry for each road. So this list is good when all roads are needed one after another, and bad when somebody asks about a single one.
             To sum up: the simplest form is often enough, when you go through everything anyway. Thanks for watching.""",
             costs("looks to find one of 1,000 roads", "best 1", "average 500.5", "worst 1,000"), "O(e) to find one, O(e log e) to sort", show=["best 1, average 500.5, worst 1,000|best 1, average 500.5, worst 1000"]))
    return side(land(), listing(SORTED)), steps

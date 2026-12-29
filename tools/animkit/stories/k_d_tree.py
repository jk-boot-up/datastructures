"""The k-d tree: the nearest bus stop."""

from animkit import step
from stories.common import calls, costs, side, tree

TITLE = "K-D Tree"
SUBTITLE = "The nearest bus stop: the map is cut in two again and again, so most of the stops need not be looked at."
STOPS = [["Harbour", 2, 3], ["School", 4, 7], ["Library", 5, 4], ["Station", 7, 2], ["Market", 8, 1], ["Park", 9, 6]]
CUTS = [[7, 0, 7, 11, "hi"], [0, 4, 7, 4, "cold"], [7, 6, 11, 6, "cold"]]


def town(marks=None, lines=(), you=None):
    left = ("Station", "Harbour") if you == (9, 2) else ("Station",)
    points = [[s[1], s[2], s[0]] + (["left"] if s[0] in left else []) for s in STOPS] + ([[you[0], you[1], "you"]] if you else [])
    return dict(type="plane", span=11, size=520, points=points, lines=[list(l) for l in lines], marks=dict(marks or {}, **({"you": "new"} if you else {})))


SHAPE = tree("((Harbour Library School) Station (Market Park -))", dx=92, r=36)


def story(v):
    steps = [
        step("Which bus stop is nearest?", "Which one is nearest?",
             """A town has six bus stops. Each has a place on the map: how far to the right, and how far up. Which one is the nearest to you? With a list, the
             way to every stop must be measured, and a big city has thousands. Sorting them from left to right does not help
             enough. A stop that is close from left to right may still be far away up or down.""",
             town(), "six stops on the map"),
        step("Cut the map in two, again and again", "The first cut",
             """So we cut the map. The Station is the middle one from left to right. A line through it cuts the map in two. Harbour, School and Library are
             on the left, and Market and Park on the right.""",
             town({"Station": "hi"}, CUTS[:1]), "left and right of the Station", ["Station has"]),
        step("Cut the map in two, again and again", "The next cuts go the other way",
             """Each half is cut again, but now in the other direction, into below and above. On the left the cut goes through the Library, and on the
             right through the Park. The next cuts would be left and right again, and so on. K, D stands for k dimensions, which here
             are two.""",
             town({"Station": "hi", "Library": "cold", "Park": "cold"}, CUTS), "below and above, then left and right again", ["the left part"]),
        step("Cut the map in two, again and again", "The cuts make a tree",
             """The cuts form a tree. The Station is at the top. Everything on its left lies to the left on the map, and
             everything on its right lies to the right. One row further down, left means below, and right means above.""",
             dict(SHAPE, marks={"Station": "hi", "Library": "cold", "Park": "cold"}), "each row cuts in the other direction", ["as (left stop right)"]),
        step("Standing at 9,2", "A whole half left out",
             """You stand at nine, two. Go down the tree to your part of the map. The best there is the Market, just around the corner. Could a stop on
             the other side of the Station's line be nearer? The line itself is farther away than the Market. So nothing behind it can win, and the whole left half is
             left out.""",
             town({"Market": "ok", "Station": "hi", "Park": "hi", "Harbour": "dim", "School": "dim", "Library": "dim"}, CUTS[:1], (9, 2)), "the line is farther away than the Market"),
        step("Standing at 2,5", "Looking across a line",
             """Now you stand at two, five. In your part, above the Library's line, the best stop is far away. But the line is only one step from you. Behind it there could be something
             nearer. So the search has to look there too, and finds the Harbour. That is the rule: look across a line only if it is nearer
             than the best stop so far.""",
             town({"Harbour": "ok", "Library": "hi", "School": "hi", "Station": "hi", "Market": "dim", "Park": "dim"}, CUTS[:2], (2, 5)), "the line is near, so look behind it"),
        step("Stops on a part of the map", "A part of the map",
             """The tree can also answer: which stops are in this part of the map? At each line, ask if the part lies on one side only.
             If it does, the other side is left out. Here Station, Library and Market are found.""",
             dict(town({"Station": "ok", "Library": "ok", "Market": "ok"}), rects=[[4, 1, 8, 4, "hi"]]), "three stops in the frame"),
    ]
    if v.recursive:
        steps.append(step("Good days and bad days", "One call for each row",
             """In this project, the search is a function that calls itself for the near side, and then, if needed, for the far side. There is
             one waiting call for each row. In the city that is ten. But if stops are added along a straight road, from end to end, the tree is a line, and one
             thousand calls wait.""",
             calls("Station: go left", "Library: go down", "Harbour: the best"), "one waiting call for each row", ["call stack"]))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? Among one thousand stops all over a city, fifteen are looked at on average, and thirty seven at
             worst. That is O of log n. On one straight road, added from end to end, the tree becomes a line, and the average is half of
             all stops. The worst case is O of n. It also happens when all stops are equally far away, in a circle around you. The space is O of n. To sum up:
             cut the space in two, and skip every part that is too far away. Thanks for watching.""",
             side(costs("stops all over a city", "best 10", "average 15.3", "worst 37"), costs("one straight road, from end to end", "best 2", "average 501.5", "worst 1,000"), vertical=True),
             "O(log n) in a low tree, O(n) at worst", ["all over a city", "straight road", "in a circle", "nearest, in", "insert", "space", "already in"]))
    return town({"Station": "hi", "Library": "cold", "Park": "cold"}, CUTS), steps

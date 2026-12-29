"""The adjacency list: a city's one-way streets."""

from animkit import step
from stories.common import OVERFLOW, calls, costs, generic, side

TITLE = "Adjacency List"
SUBTITLE = "A city of one-way streets: each place keeps a list of the streets that begin there."
SPOT = {"Station": (0, 1), "Market": (1.5, 0), "Museum": (1.5, 2), "Park": (3, 1), "Harbour": (4.5, 1), "Castle": (0, 2.4)}
STREETS = [("Station", "Market"), ("Station", "Museum"), ("Market", "Park"), ("Museum", "Park"), ("Park", "Station"), ("Park", "Harbour"),
           ("Castle", "Station")]


def city(marks=None, streets=STREETS):
    return dict(type="graph", unit=96, directed=True, nodes=[[n, *SPOT[n]] for n in SPOT], edges=[list(s) for s in streets], marks=marks or {})


def lists(marks=None, streets=STREETS):
    names = list(SPOT)
    return dict(type="buckets", buckets=[[b for a, b in streets if a == n] for n in names], marks=marks or {}, names=names)


def story(v):
    CLOSED = [s for s in STREETS if s != ("Market", "Park")]
    steps = [
        step("One-way streets", "One-way streets",
             """This is a small city, and every street is a one-way street. An arrow from the Station to the Market means that you can drive that way, but not back. In a graph, such edges are called
             directed.""",
             city(), "seven streets, all one-way"),
        step("One-way streets", "A list for each place",
             """A table with a row and a column for each place would be mostly empty. So instead, each place gets a list of the streets that begin there. The Station has two, to the Market and to the Museum. The
             Harbour has none. There are seven streets, so there are seven entries, and nothing is stored for a street that does not exist.""",
             lists({"0": "hi", "0:0": "hi", "0:1": "hi"}), "seven streets, seven entries"),
        step("Is there a street", "Is there a street?",
             """Is there a street from the Station to the Museum? We go to the list of the Station and read it from the front. The Market is not it. The Museum is. So yes, after two looks. And back? The
             list of the Museum has only the Park, so no.""",
             lists({"0:0": "hi", "0:1": "ok", "2:0": "bad"}), "yes, after two looks; and back: no"),
        step("Where can I drive", "Where can I drive?",
             """Where can I drive from the Station? We always go straight on to a new place: the Market, the Park, the Harbour. That is a dead end, so we go back until there is another street, and that leads to
             the Museum. The Castle cannot be reached. This is a depth-first search.""",
             city({"Station": "hi", "Market": "ok", "Park": "ok", "Harbour": "ok", "Museum": "ok", "Castle": "bad", "Station-Market": "ok", "Market-Park": "ok",
                   "Park-Harbour": "ok", "Station-Museum": "ok"}), "Station, Market, Park, Harbour, Museum"),
        step("How far is it", "How far is it?",
             """How far is each place from the Station, counted in streets? Now we do not rush ahead. First we take all places that are one street away, the Market and the Museum. Then all that are two away, the Park. Then three, the
             Harbour. This is a breadth-first search, and it finds the way with the fewest streets.""",
             dict(type="graph", unit=96, directed=True, nodes=[[n, *SPOT[n], d] for n, d in zip(SPOT, [0, 1, 1, 2, 3, "?"])], edges=[list(s) for s in STREETS],
                  marks={"Station": "hi", "Market": "ok", "Museum": "ok", "Park": "new", "Harbour": "cold", "Castle": "bad"}), "one street away, then two, then three"),
        step("A street is closed", "A street is closed",
             """The street from the Market to the Park is closed. We take it out of the list of the Market. Now the drive is another one: from the Market we have to go back, and we get to the Park
             through the Museum.""",
             city({"Market": "hi", "Station-Museum": "ok", "Museum-Park": "ok", "Station-Market": "ok", "Park-Harbour": "ok"}, CLOSED), "Station, Market, Museum, Park, Harbour"),
    ]
    if v.recursive:
        steps.append(step("Good days and bad days", "The search calls itself",
             """Here the depth-first search calls itself. To visit a place, we make a note of it, and then visit each new place that a street leads to. The calls that are still open are the way back to the
             Station. """ + OVERFLOW.replace("With a million elements", "On one road through a million crossings"),
             calls("visit Station", "visit Market", "visit Park", "visit Harbour"), "one open call for each place on the way", show=["1,000 deep here"]))
    if v.generic:
        steps.append(step("Any type of vertex", "Any type of place",
             """The places can be of any type. The lists only work with their numbers. Here each place has a name and a number of visitors. """ + generic(v),
             dict(type="graph", unit=120, directed=True, nodes=[["0", 0, 0, "Castle"], ["1", 2, 0, "Harbour"]], edges=[["0", "1"]], marks={"0": "ok"}), "Castle, 900 visitors, to Harbour, 400"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? In a city with one thousand crossings and three streets at each, finding a street takes one look at best, two on average, and three at worst. But if a street begins at one square to every other
             crossing, the last one takes nine hundred and ninety-nine looks. So it is O of d, where d is the number of streets that begin there. A drive through the whole city looks at each street once. That is three thousand looks,
             where a table needs a million. It is O of n plus e, for n places and e streets, and so is the space. To sum up: store only what is there, and most real maps fit easily. Thanks for watching.""",
             costs("looks to find a street, with 3 at each crossing", "best 1", "average 2.0", "worst 3"), "O(n + e) for a whole drive, and for the space", show=["3,000 looks", "999 looks"]))
    return city({"Station": "ok"}), steps

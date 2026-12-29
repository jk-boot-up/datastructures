"""The adjacency matrix: which of five friends know each other."""

from animkit import step
from stories.common import calls, costs, generic, side

TITLE = "Adjacency Matrix"
SUBTITLE = "Five friends in a table: one look tells whether two of them know each other."
NAMES = ["Ann", "Ben", "Cat", "Dan", "Eve"]
PLACE = {"Ann": (0, 0), "Ben": (0, 2), "Cat": (1.6, 1), "Dan": (3.2, 1), "Eve": (4.8, 1)}
FIRST = [("Ann", "Ben"), ("Ann", "Cat"), ("Ben", "Cat"), ("Cat", "Dan")]
ALL = FIRST + [("Dan", "Eve")]


def table(edges, marks=None, title=None):
    both = {(a, b) for a, b in edges} | {(b, a) for a, b in edges}
    p = dict(type="grid", rows=[["x" if (a, b) in both else "" for b in NAMES] for a in NAMES], col_labels=NAMES, row_labels=NAMES,
             marks=marks or {}, cell_w=58, cell_h=40)
    return dict(p, title=title) if title else p


def people(edges, marks=None):
    return dict(type="graph", unit=88, nodes=[[n, *PLACE[n]] for n in NAMES], edges=[list(e) for e in edges], marks=marks or {})


def story(v):
    steps = [
        step("Who knows whom", "Five people and their friends",
             """Here are five people. A line between two of them means that they know each other. Ann, Ben and Cat all know each other, Cat also knows Dan, and Eve knows nobody yet. Such a
             picture of things and connections is called a graph. The things are its vertices, and the connections are its edges.""",
             people(FIRST), "five vertices and four edges"),
        step("Who knows whom", "The same as a table",
             """A computer needs this in another form. So we make a table, with one row and one column for each person. Where two people know each other, we put an X. This table is called an adjacency
             matrix.""",
             side(people(FIRST), table(FIRST), vertical=True), "one row and one column for each"),
        step("One look is enough", "One look is enough",
             """Does Ann know Cat? We go to row Ann, column Cat, and there is an X. Yes. Does Ben know Dan? Row Ben, column Dan. The cell is empty, so no. That is one look each time, and it would be the same with
             a thousand people.""",
             table(FIRST, {"0,2": "ok", "1,3": "bad"}), "Ann and Cat: yes. Ben and Dan: no."),
        step("Every x is there twice", "Every X is there twice",
             """Now Dan meets Eve. If Dan knows Eve, then Eve knows Dan. So we put two X's, one in row Dan, and one in row Eve. One half of the table is the mirror image of the other half.""",
             table(ALL, {"3,4": "new", "4,3": "new"}), "two cells for one edge"),
        step("All friends of one", "All friends of one",
             """Who are all the friends of Cat? For that, we read the whole row. There are Ann, Ben and Dan. It took five looks to find three friends. With a thousand people, it would always be a thousand looks,
             even for somebody with no friends at all.""",
             table(ALL, {"2,0": "ok", "2,1": "ok", "2,2": "hi", "2,3": "ok", "2,4": "hi"}), "five looks for three friends"),
        step("How news travels", "How news travels",
             """Ann hears some news, and everybody tells it on. Who will hear it? We read the row of Ann, and the first one is Ben. We go straight on to Ben, and from Ben to Cat, then to Dan, then to Eve.
             When there is nobody new, we go one step back. This is called depth-first search.""",
             people(ALL, {"Ann": "hi", "Ben": "ok", "Cat": "ok", "Dan": "ok", "Eve": "ok", "Ann-Ben": "ok", "Ben-Cat": "ok", "Cat-Dan": "ok", "Dan-Eve": "ok"}),
             "Ann, Ben, Cat, Dan, Eve"),
        step("How news travels", "Cat and Dan fall out",
             """Then Cat and Dan fall out, and two X's are wiped away. Now the news only gets to Ann, Ben and Cat. Dan and Eve never hear it.""",
             people([e for e in ALL if e != ("Cat", "Dan")], {"Ann": "hi", "Ben": "ok", "Cat": "ok", "Dan": "bad", "Eve": "bad", "Ann-Ben": "ok", "Ben-Cat": "ok"}),
             "only three hear it now"),
    ]
    if v.recursive:
        steps.append(step("Good days and bad days", "The search calls itself",
             """Here the search is written so that it calls itself. To visit somebody, we make a note that they have heard it, and then visit each friend who has not. The calls that are still open are the way back. There can be
             as many open calls as there are people, but a table for very many people would not fit in the memory anyway.""",
             calls("visit Ann", "visit Ben", "visit Cat", "visit Dan", "visit Eve"), "the open calls are the way back", show=["1,000 deep"]))
    else:
        steps.append(step("How news travels", "The way back",
             """To find the way back, we keep a list of the people on the way from Ann to here. For each of them, we also remember which column comes next. When a whole row has been read, that person is taken off the list,
             and we go on with the one before.""",
             side(dict(type="array", index=False, cells=NAMES, marks={"4": "hi"}, title="the way from Ann to here"),
                  dict(type="array", index=False, cells=[2, 3, 4, 5, 5], title="the column that comes next"), vertical=True), "a list instead of open calls"))
    if v.generic:
        steps.append(step("Any type of vertex", "Any type of vertex",
             """The vertices can be of any type. The table only works with their numbers. Here they are people with a name and a town: Ann from Oslo knows Ben from Rome. """ + generic(v),
             dict(type="graph", unit=120, nodes=[["0", 0, 0, "Ann"], ["1", 2, 0, "Ben"]], edges=[["0", "1"]], marks={"0": "ok", "1": "ok"}), "Ann from Oslo knows Ben from Rome"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? Asking about two people, adding an edge and removing one are O of one, always. Finding all friends of one is always O of n. And letting the news travel is O of n squared, since each row is
             read once. The space is O of n squared as well. For one thousand people with ten friends each, that is a million cells, and only ten thousand have an X. So this table is good for a small group where many know each other,
             and bad for a whole country. To sum up: a table answers at once, but it also stores everything that is not there. Thanks for watching.""",
             costs("looks to find all friends of one, of 1,000", "best 1,000", "average 1,000", "worst 1,000"), "one look for two people, a whole row for all friends"))
    return side(people(ALL), table(ALL), vertical=True), steps

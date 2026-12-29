"""The binary heap: an emergency department where the most urgent patient is seen first."""

from animkit import step
from stories.common import calls, costs, generic, rows, side

TITLE = "Binary Heap"
SUBTITLE = "An emergency department: only the most urgent patient has to be found at once, so a little order is enough."


def array(cells, marks=None, title=None):
    return dict(type="array", cells=cells, marks={str(cells.index(k)): m for k, m in (marks or {}).items()}, **(dict(title=title) if title else {}))


def story(v):
    steps = [
        step("Who is seen next?", "Who is seen next?",
             """In an emergency department, every patient gets a number. One is the most urgent, and nine can wait. If people
             were seen in order of arrival, somebody very urgent might sit behind ten others. We could keep a list in perfect order, but then every new patient pushes
             others along. Is so much order really needed?""",
             array([9, 6, 9, 8, 1], {1: "bad"}), "the most urgent one sits at the end"),
        step("Only the front has to be right", "Only the front matters",
             """Nobody asks who is fifth in line. We only have to know who is first. So one simple rule is enough: nobody is more urgent than the one just
             above. Then the most urgent patient must be at the top. Six and five are not in order here, and that does not
             matter. This is a heap.""",
             rows([3, 4, 7, 6, 5, 8], {3: "ok"}), "nobody is more urgent than the one above"),
        step("A tree without pointers", "The rows fit in an array",
             """Every row is full before the next one begins. So there are no gaps, and the rows can be written one after another in a simple array. No
             pointers are needed. Where is the one above? Take the place, subtract one, and divide by two. The five is at place four. That gives
             place one, and there is the four.""",
             side(rows([3, 4, 7, 6, 5, 8], {5: "hi", 4: "ok"}), array([3, 4, 7, 6, 5, 8], {5: "hi", 4: "ok"}), vertical=True), "above place i is place (i - 1) / 2"),
        step("Somebody very urgent", "Climbing up",
             """A patient with a one comes in. The new one always starts at the end, below the seven. One is more urgent than seven, so they change places. It is
             also more urgent than three, and they change places too. After two moves, the one is at the top. A new patient never climbs higher than
             the tree is high.""",
             side(rows([3, 4, 7, 6, 5, 8, 1], {1: "new"}, title="at the end"), rows([1, 4, 3, 6, 5, 8, 7], {1: "new", 3: "hi", 7: "hi"}, title="after two moves")), "two moves to the front"),
        step("The first is called in", "Sinking down",
             """The one is called in, and the top is empty. The last patient, the seven, is put there. That is too high, so it sinks. It changes places with the more urgent of the two
             below, which is the three. Below it now is only the eight, and there it stops. The next one is ready at the
             top.""",
             side(rows([7, 4, 3, 6, 5, 8], {7: "bad"}, title="the last one goes to the top"), rows([3, 4, 7, 6, 5, 8], {3: "ok", 7: "hi"}, title="and sinks")), "the more urgent of the two comes up"),
        step("A whole bus at once", "Many at once",
             """A bus has had an accident, and seven people arrive together. They sit down in any order. The lowest row is left as it is. Then everybody
             above it sinks to the right place, beginning with the last of them. Most people are in the lower rows and hardly move, so
             this is quicker than letting them in one by one.""",
             side(rows([9, 5, 7, 2, 6, 1, 4], title="as they come"), rows([1, 2, 4, 5, 6, 7, 9], {1: "ok"}, title="after sinking")), "from the last to the first, each one sinks"),
    ]
    if v.recursive:
        steps.append(step("Good days and bad days", "One call for each row",
             """In this project, climbing is a function that calls itself. Am I more urgent than the one above? If so, change places, and ask again
             one row higher. One thousand patients make only ten rows, so there are never more than ten calls.""",
             calls("place 6: above is 7", "place 2: above is 3", "place 0: the top"), "one call for each row", ["call stack"]))
    if v.generic:
        steps.append(step("Any element with an order", "Patients with names",
             """A real patient has a name as well. The heap only asks which of two patients comes first, and here this is decided by the
             urgency. """ + generic(v),
             dict(type="array", index=False, cells=["Ben 2", "Cat 4", "Ann 6"], marks={"0": "ok"}), "Ben is first, then Cat, then Ann"))
    steps += [
        step("Good days and bad days", "Coming in, and being called",
             """What does it cost? A new patient climbs little more than one row on average, because most places are at the bottom. At
             worst it is all the rows: O of log n. When somebody is called in, the last one sinks nearly all the way, about seven rows. That is O of
             log n as well. And looking who is first is O of one.""",
             side(costs("moves to put somebody in", "best 0", "average 1.2", "worst 8"), costs("moves to call somebody in", "best 0", "average 7.3", "worst 9"), vertical=True),
             "O(1) and O(log n)", ["each put in", "each called in", "first: O(1)"]),
        step("Good days and bad days", "All at once, and what it cannot do",
             """On a bad day, each patient is more urgent than all before. One by one, that makes nearly eight thousand moves for one thousand people. All at once, it is
             never more than one thousand. So building a heap at once is O of n. But a heap cannot find any other patient quickly, because
             only the front is in order. The space is O of n: one array. To sum up: when only the first one matters, do not sort
             the rest. Thanks for watching.""",
             costs("moves for 1,000 patients", "all at once 994", "one by one 7,987") | dict(marks={"0": "ok", "1": "bad"}), "O(n) all at once", ["one by one", "any other", "space", "already in"]),
    ]
    return rows([1, 4, 3, 6, 5, 8, 7], {1: "ok"}), steps

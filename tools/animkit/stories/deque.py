"""The deque: a waiting room where people come and go at both ends."""

from animkit import step
from stories.common import costs, generic, side

TITLE = "Deque"
SUBTITLE = "A doctor's waiting room where an urgent patient may join at the front: a line with two open ends."
AGE = dict(Ann=34, Ben=61, Cara=8, Dev=70, Eve=45)


def story(v):
    def room(names, places, marks=None, pointers=()):
        names = names.split()
        return dict(type="array", cells=["%s %d" % (n, AGE[n]) if v.generic else n for n in names] + [""] * (places - len(names)),
                    size=len(names), marks=marks or {}, pointers=[list(p) for p in pointers])

    steps = [
        step("Someone urgent arrives", "Someone urgent arrives",
             """Ann, Ben and Cara are waiting for the doctor. Then Dev arrives, and it is urgent. In a normal queue, people
             can only join at the end, so Dev would be seen last. And if they stand in a plain array, putting Dev in
             front means that everybody moves one place.""",
             room("Ann Ben Cara", 4, {"0": "hi", "1": "hi", "2": "hi"}, [(0, "Dev wants to go here")]), "how can somebody join at the front?"),
        step("A line with two open ends", "Round to the last place",
             """This is a deque, a queue with two ends. People can join and leave at both sides. It is an array that is used as
             a ring. The place before the first one is the last one. So Dev is simply written at the end of the array, and
             the front moves there. One write, and nobody moves. Read from the front, round the ring, the order is Dev, Ann, Ben,
             Cara.""",
             room("Ann Ben Cara Dev", 4, {"3": "new"}, [(3, "front")]), "one write, and nobody moves"),
        step("The room is full", "The room is full",
             """Eve comes in, and all four places are taken. So the deque gets a new array, twice as long. The four are copied in their
             proper order, beginning at the front, and Eve is written behind them. This is slow, but because the room doubles each
             time, it happens only rarely.""",
             room("Dev Ann Ben Cara Eve", 8, {"4": "new", **{str(i): "hi" for i in range(4)}}, [(0, "front"), (4, "rear")]), "four copied into an array twice as long"),
        step("Seen, and gone home", "Leaving at both ends",
             """The doctor calls Dev, who leaves at the front. Eve was the last to arrive, does not want to wait, and goes home. Eve leaves at the rear.
             Both are one step. Only one of the two ends moves, and the others stay in their places.""",
             dict(room("Dev Ann Ben Cara Eve", 8, {"0": "dim", "4": "dim"}, [(1, "front"), (3, "rear")])), "one step at either end"),
        step("A stack and a queue in one", "Two in one",
             """A deque can take the place of two other structures. Add and take at the same end, and it is a stack: last in, first
             out. Add at one end and take at the other, and it is a queue: first in, first out.""" +
             (" Here it holds numbers instead of patients. " + generic(v) if v.generic else ""),
             dict(type="array", cells=[1, 2, 3], marks={"0": "ok", "2": "hi"}, pointers=[[0, "as a queue"], [2, "as a stack"]]), "a stack or a queue, as you like"),
        step("Good days and bad days", "What it costs",
             """What does it cost? Taking away is always one step. Adding is one step too, except when the array has to
             grow. The demo adds one thousand and twenty four, at both ends. The worst one takes five hundred and thirteen
             steps, but the average is only two. So adding is O of one, spread over many. The space is O of n, and while it grows, about
             half of the places can be empty. To sum up: a deque is quick at both ends. Thanks for watching.""",
             costs("steps to add one", "best 1", "average 2.0", "worst 513"), "O(1), spread over many"),
    ]
    return room("Ann Ben Cara", 4), steps

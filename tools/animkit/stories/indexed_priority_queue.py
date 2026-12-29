"""The indexed priority queue: an airport board where a delay changes a flight's place."""

from animkit import step
from stories.common import costs, generic, rows, side

TITLE = "Indexed Priority Queue"
SUBTITLE = "An airport board: the next flight is always in front, and a delayed flight is found at once and moved."
TIMES = dict(Oslo="9:30", Rome="9:05", Cairo="9:50", Lima="9:10", Paris="9:40", Delhi="9:20")
START = "Rome Lima Delhi Oslo Paris Cairo"


def story(v):
    def board(names, marks=None, title=None, **now):
        cells = ["%s|%s" % (n, now.get(n, TIMES[n])) for n in names.split()]
        return rows(cells, marks, title, dx=92, r=33, dy=104)

    def places(names, marks=None):
        order = names.split()
        return dict(type="array", index=False, cells=["%s %d" % (n, order.index(n)) if n in order else n for n in TIMES],
                    marks={str(list(TIMES).index(k)): m for k, m in (marks or {}).items()}, title="the place of each flight")

    LATE = "Lima Oslo Delhi Rome Paris Cairo"
    EARLY = "Cairo Oslo Lima Rome Paris Delhi"
    LEFT = "Cairo Delhi Lima Rome Paris"
    steps = [
        step("A board that keeps changing", "Where is the delayed flight?",
             """An airport wants to know which flight leaves next. A heap is good at that, because the earliest one is always in front. But then a
             flight is delayed. Its time has changed, so its place must change too. And here a heap has a problem. It knows who is first, but it
             cannot say where any other flight is. Among one thousand flights, we would look at five hundred on average.""",
             costs("looks to find one of 1,000 flights", "average 500.5", "worst 1,000"), "a heap only knows the first one"),
        step("Every flight knows its place", "Every flight knows its place",
             """So we keep a second array beside the heap. It has one entry for each flight, and says at which place of the heap that flight is now. Rome is at
             place zero, in front. Cairo is at place five, the last one. Whenever a flight moves in the heap, its new place is written down. This is an
             indexed priority queue.""",
             side(board(START, {"Rome": "ok", "Cairo": "hi"}), places(START, {"Rome": "ok", "Cairo": "hi"}), vertical=True), "a heap, and a list of places"),
        step("A flight is delayed", "A flight is delayed",
             """Rome was to leave at five past nine, and now it is a quarter to ten. Where is it? The second array says, at place zero. One look, and no
             search. Rome is later than those below it now, so it sinks, always changing places with the earlier of the two. After two moves, Lima is in
             front.""",
             side(board(LATE, {"Rome": "hi", "Lima": "ok"}, Rome="9:45"), places(LATE, {"Rome": "hi", "Lima": "ok"}), vertical=True), "found in one step, and two moves down"),
        step("A flight is brought forward", "A flight is brought forward",
             """It also works the other way. Cairo will leave earlier, at nine o'clock. It is found at place five, in the lowest row. Now it is earlier than the ones
             above, so it climbs, two rows up to the front.""",
             side(board(EARLY, {"Cairo": "new"}, Rome="9:45", Cairo="9:00"), places(EARLY, {"Cairo": "new"}), vertical=True), "found in one step, and two moves up"),
        step("A flight is cancelled", "A flight is cancelled",
             """Oslo is cancelled. It is at place one, in the middle of the heap. The last flight, Delhi, is put there, as always in a heap. From there it might have to climb, or to
             sink. Here it is right already. So any flight can be taken out, and not only the first.""",
             side(board(LEFT, {"Delhi": "hi"}, Rome="9:45", Cairo="9:00"), places(LEFT, {"Oslo": "bad", "Delhi": "hi"}), vertical=True), "the last one takes the empty place"),
        step("One after another they leave", "One after another they leave",
             """The flights leave, always the earliest one first: Cairo, Lima, Delhi, Paris, and Rome at the end. All changes were
             respected, and nothing had to be sorted again.""",
             dict(type="array", index=False, cells=["Cairo 9:00", "Lima 9:10", "Delhi 9:20", "Paris 9:40", "Rome 9:45"], marks={"0": "ok"}), "in the order of the new times"),
    ]
    if v.generic:
        steps.append(step("Any priority with an order", "Another kind of time",
             """The time can be of any type that has an order. Here it has a day and an hour, and the day counts first. Cairo was to leave first, but is moved to the third
             day, so now Rome is in front. """ + generic(v),
             dict(type="array", index=False, cells=["Rome: day 1", "Oslo: day 2", "Cairo: day 3"], marks={"0": "ok", "2": "hi"}), "first the day, then the hour"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? One thousand flights each got a new time. That took one move on average, and nine at worst. So a change is O of log n, and in a
             plain heap it would be O of n, because of the search. Finding a flight, and seeing who is first, are O of one. The price is space: three arrays instead of
             one, which is still O of n. When a satnav looks for the shortest way, it uses such a queue. Each time it finds a better way to a town, that town
             moves forward. To sum up: write down where things are, and you never have to look for them. Thanks for watching.""",
             costs("moves when a flight gets a new time", "best 0", "average 1.2", "worst 9"), "O(log n) for every change"))
    return board(START, {"Rome": "ok"}), steps

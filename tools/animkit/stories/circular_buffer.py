"""The circular buffer: a dash camera that keeps only the last clips."""

from animkit import step
from stories.common import costs, generic, side

TITLE = "Circular Buffer"
SUBTITLE = "A dash camera keeps only the newest clips: when the memory card is full, the oldest clip is written over."
SPEED = {"8:0%d" % i: 40 + i for i in range(1, 8)}


def story(v):
    def card(clips, marks=None, pointers=()):
        return dict(type="array", cells=["%s@%d" % (c, SPEED[c]) if v.generic else c for c in clips.split()], marks=marks or {},
                    pointers=[list(p) for p in pointers])

    steps = [
        step("A memory card that fills up", "Too many clips",
             """A camera in a car records one short clip after another. Nearly all of them are never watched, but after a
             bump, the last few matter very much. So only the newest clips should be kept. If they stand in an array in
             order, each new clip means moving all the others one place. That is hundreds of thousands of moves in an
             hour, for nothing.""",
             card("8:01 8:02 8:03 8:04 8:05", {str(i): "hi" for i in range(5)}), "every clip would move, every time"),
        step("Joining the end to the beginning", "The end meets the beginning",
             """Here is a better way. The array has five places, and all are taken. Where does the next clip go? Think of the
             array as a ring, where place zero comes after the last place. The computer divides by five and takes the remainder. Zero plus
             five, divided by five, leaves zero. So the next clip goes to place zero, where the oldest clip lies.""",
             card("8:01 8:02 8:03 8:04 8:05", {"0": "hi"}, [(0, "oldest, and next")]), "after the last place comes place 0"),
        step("One more clip than there is room for", "The oldest makes room",
             """Two more clips are recorded. The first one replaces the oldest clip, and the next one replaces the second oldest. Each is
             one write, and nothing moves. In memory, the clips now look mixed up. But the buffer remembers where the
             oldest one is, and from there it reads them in the right order, round the ring.""",
             card("8:06 8:07 8:03 8:04 8:05", {"0": "new", "1": "new", "2": "hi"}, [(2, "oldest")]), "one write, and nothing moves"),
        step("A bump in the road", "What happened just before?",
             """There was a bump. What happened just before it? We want the newest clip. In time order that is number four.
             The oldest is at place two. Two plus four is six, and divided by five that leaves one. At place one lies the clip of seven minutes past eight.
             One small calculation, and no search.""",
             card("8:06 8:07 8:03 8:04 8:05", {"1": "ok"}, [(1, "(2 + 4) % 5")]), "any clip is found by calculation"),
        step("Saving the clips", "Saving the clips",
             """At home the clips are saved, the oldest first. Each read takes one clip and moves the start one place on, past
             the end and round to the beginning again. After five, the buffer is empty, and one more read is refused.""",
             card("8:06 8:07 8:03 8:04 8:05", {str(i): "ok" for i in range(5)}, [(2, "first"), (1, "last")]), "read from the oldest to the newest"),
    ]
    if v.generic:
        steps.append(step("One buffer, any type", "Clips, speeds, anything",
                          """The ring does not care what lies in it. The same buffer can keep the last three speeds of the
                          car, which are plain numbers. """ + generic(v), dict(type="array", cells=[50, 51, 52]), "the last three speeds"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? Writing, reading and looking at any clip take one step, in the best, the average and
             the worst case: O of one. And the space never grows, however long the camera runs. It is only the places it
             began with. To sum up: a circular buffer keeps the newest things and forgets the oldest, without moving
             anything. Sound cards, cameras and log files all use it. Thanks for watching.""",
             costs("write, read and get", "best 1", "average 1", "worst 1"), "O(1), and the space never grows"))
    return card("8:01 8:02 8:03 8:04 8:05"), steps

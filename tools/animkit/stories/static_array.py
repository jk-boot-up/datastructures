"""The static array: a week of temperatures."""

from animkit import step
from stories.common import OVERFLOW, calls, costs, generic, side

TITLE = "Static Array"
SUBTITLE = "A week of temperatures in one block of memory: any day is reached in one step, but the block never grows."
# This page belongs to a finished project with its own, longer story.
KEEP = ("dsa-gradle-java/arrays/01-static-array-v1",)

WEEK = [21, 23, 19, 25, 24, 22, 20]
DAYS = ["Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"]


def arr(cells, marks=None, pointers=(), size=None, **more):
    n = len(cells)
    return dict(type="array", cells=cells + [""] * (10 - n), size=n if size is None else size, marks=marks or {},
                pointers=[list(p) for p in pointers], **more)


def dim(*keep, **marks):
    return {str(i): "dim" for i in range(7) if i not in keep} | {k[1:]: m for k, m in marks.items()}


def story(v):
    steps = []
    if v.generic:
        head = "One array of whole readings"
        readings = ["%s %d" % (d, t) for d, t in zip(DAYS, WEEK)]
        steps += [
            step("Numbers that have lost their days", "Two arrays that must agree",
                 """An array keeps many values side by side, in one block of memory. A weather station has a week of
                 temperatures in one array, and the names of the days in another. That works, until somebody sorts
                 one array and forgets the other. Then every day has the wrong temperature, and nothing warns us.""",
                 side(dict(type="array", cells=WEEK, title="temperatures"), dict(type="array", cells=DAYS, title="days"), vertical=True),
                 "two arrays, and only our memory keeps them together"),
            step(head, "One array of whole readings",
                 """It is better to keep the day and the temperature together, as one reading. For that, the array must
                 be able to hold any type, not only numbers. """ + generic(v) + """ Everything else about the array
                 stays the same.""",
                 dict(type="array", cells=readings, marks={"3": "ok"}, pointers=[[3, "one step"]]),
                 "day and temperature are one element"),
        ]
        first = readings
    elif v.recursive:
        head = "The total, one day at a time"
        steps += [
            step(head, "A week in one array",
                 """An array keeps many values side by side, in one block of memory. This one holds a week of
                 temperatures, from Monday to Sunday. It has ten places, and seven are in use. Any of them can be
                 reached in a single step, because the computer calculates where it is.""",
                 arr(WEEK), "seven readings, ten places"),
            step(head, "The total, one day at a time",
                 """How can we add up the week without a loop? The total from Monday is Monday's temperature, plus the
                 total from Tuesday. The total from Tuesday is Tuesday's temperature, plus the total from Wednesday.
                 The function calls itself for a shorter and shorter week, until no days are left. This is called
                 recursion. Each call waits for the answer of the next one.""",
                 calls("21 + the rest", "23 + the rest", "19 + the rest", "25 + the rest", "24 + the rest", "22 + the rest", "20 + the rest"),
                 "seven days, seven calls that wait", ["154"]),
        ]
        first = WEEK
    else:
        head = "The same week in one array"
        steps += [
            step("A week in seven variables", "Seven separate variables",
                 """A weather station writes down one temperature a day. At first, each day has a variable of its own.
                 To find the hottest day, six comparisons must be written out by hand. For a month, there would be
                 thirty one variables. That cannot be the way.""",
                 dict(type="group", gap=18, items=[dict(type="array", index=False, cells=[t], title=d) for d, t in zip(DAYS, WEEK)]),
                 "one variable for each day"),
            step(head, "One block of memory",
                 """An array keeps all of them side by side, in one block of memory, under one name. This one has ten
                 places, and seven are in use. The places are counted from zero, so Monday is number zero, and
                 Thursday is number three.""", arr(WEEK), "seven readings, ten places"),
            step(head, "Straight to Thursday",
                 """How does the computer find Thursday? It does not search. All places have the same size, four bytes.
                 So it takes the start of the block, and goes three times four bytes further. That is one small
                 calculation, for the third place or for the millionth. This is the great strength of an array.""",
                 arr(WEEK, {"3": "hi"}, [(3, "start + 3 x 4")]), "any place in one step"),
        ]
        first = WEEK
    steps += [
        step("Which day was the hottest?", "The hottest day",
             """Which day was the hottest? Nobody knows in advance, so every reading is looked at once, and the hottest
             so far is remembered. That takes six comparisons for seven days, and the answer is Thursday.""" +
             (" Only the way of comparing two readings belongs to the reading; the search is the same for every type." if v.generic else ""),
             dict(arr(WEEK, {"3": "ok"}, [(3, "25, the hottest")])), "six comparisons for seven days"),
        step("Which day was 24 degrees?", "One after another",
             """Now we look for a day with twenty four degrees. In a week that is in no special order, there is only
             one way: look at Monday, then Tuesday, and go on until it is found. Here it takes five comparisons. This
             is called linear search.""",
             arr(WEEK, dim(4, _4="ok"), [(4, "found")]), "linear search: five comparisons", ["linear search"]),
        step("Which day was 24 degrees?", "Half of it at a time",
             """If the readings are sorted from cold to hot, there is a faster way. Begin in the middle. Twenty two is
             too cold, so everything to the left is too cold as well, and half of the array is ruled out at once. The
             middle of the rest is twenty four, and we have it, after two comparisons. This is binary search. For a
             million readings, it needs only about twenty.""",
             dict(type="array", cells=sorted(WEEK), marks=dim(3, 5, _3="hi", _5="ok"), pointers=[[3, "too cold"], [5, "found"]]),
             "binary search: two comparisons", ["binary search"]),
        step("A reading left out, and a reading that was wrong", "Making room",
             """A reading was forgotten, and it belongs at place number two. But the readings stand shoulder to
             shoulder. So the last one moves one place to the right, then the one before it, and so on, until the
             place is free. Five readings move, for one that is added.""",
             arr([21, 23, 18, 19, 25, 24, 22, 20], {"2": "new", **{str(i): "hi" for i in range(3, 8)}}, [(2, "18 comes in")]),
             "five readings move to the right"),
        step("A reading left out, and a reading that was wrong", "Closing a gap",
             """The first reading was wrong, and is taken out. An array has no holes, so all seven readings behind it
             move one place to the left. The nearer to the front we add or take out, the more has to move.""",
             arr([23, 18, 19, 25, 24, 22, 20], {str(i): "hi" for i in range(7)}), "seven readings move to the left"),
        step("No room left", "No room left",
             """Three more days come in, and all ten places are taken. The next reading has nowhere to go. The size of
             this array was chosen at the beginning, and it never changes. That is why it is called a static array.
             The program must say no, and it must not write past the end.""",
             dict(type="array", cells=[20, 22, 24, 25, 19, 18, 23, "...", "...", "..."], size=10, marks={"9": "bad"}, pointers=[[9, "full"]]),
             "the capacity never changes"),
    ]
    if v.recursive:
        steps.append(step("A million readings", "A million readings",
                          """Every loop can be written as a function that calls itself. But is it wise? """ + OVERFLOW +
                          """Binary search is different. A million can be halved only about twenty times, so only
                          twenty calls wait. Recursion is fine when the calls are few, and long arrays are walked with
                          loops.""",
                          side(dict(calls("1,000,000", "500,000", "250,000", "..."), title="binary search: 20 calls"),
                               dict(calls("reading 0", "reading 1", "reading 2", "..."), title="linear search: too many")),
                          "halving keeps the stack of calls small"))
    space = ("each comparison or shift needs one waiting call, so walking along the array costs memory too"
             if v.recursive else "the array itself is all it needs, and the work on it takes only a few variables more")
    steps += [
        step("Good days and bad days", "Reading and searching",
             """Let us collect what everything costs. Reading or changing one place is one step, always. Linear search
             finds the first reading in one comparison, needs four on average, and seven at worst, one for each
             reading. So it grows with the array, and we write O of n. Binary search needs three at worst, and grows only with
             the logarithm, O of log n. But the array must be sorted.""",
             side(costs("linear search", "best 1", "average 4.0", "worst 7"), costs("binary search", "best 1", "average 2.4", "worst 3"), vertical=True),
             "O(n) against O(log n)", ["linear search:", "binary search:", "get and update"]),
        step("Good days and bad days", "Adding, taking out, and space",
             """Adding at the end moves nothing, and adding at the front moves everything. On average, half of the
             readings move, so both adding and taking out are O of n. As for space, """ + space + """. To sum up: an
             array reaches any place in one step, because its elements stand side by side. The price is that they
             have to move together, and that the block never grows. Thanks for watching.""",
             side(costs("adding: readings that move", "best 0", "average 3.5", "worst 7"),
                  costs("taking out: readings that move", "best 0", "average 3.0", "worst 6"), vertical=True),
             "O(1) at the end, O(n) at the front", ["insert:", "delete:", "extra space", "already in"]),
    ]
    return arr(WEEK), steps

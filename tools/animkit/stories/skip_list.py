"""The skip list: a railway line with express trains."""

from animkit import step
from stories.common import OVERFLOW, calls, costs, generic, side

TITLE = "Skip List"
SUBTITLE = "A railway line with express trains above it: ride the fastest one as far as you can, then change to a slower one."

NAMES = "Ashford Bexley Carlton Denby Elstow Farley Garston Hailey Ickford Jarrow Kelby Lydd Marden Norley Oakley Pinner".split()
HEIGHTS = [1, 2, 1, 3, 1, 2, 1, 4, 1, 2, 1, 3, 1, 2, 1, 4]


def line(first=0, last=16, levels=4, path=(), marks=None, extra=()):
    names, heights = NAMES[first:last], HEIGHTS[first:last]
    for at, name, h in extra:
        names, heights = names[:at] + [name] + names[at:], heights[:at] + [h] + heights[at:]
    return dict(type="skiplist", stations=names, heights=[min(h, levels) for h in heights], path=[list(p) for p in path], marks=marks or {}, initials=True)


def story(v):
    slow = [[1, a, b] for a, b in zip(["head"] + NAMES, NAMES[:13])]
    steps = [
        step("A train that stops everywhere", "A train that stops everywhere",
             """Here is a railway line with sixteen stations, in the order of their kilometres. The
             picture shows only the first letter of each name, from A for Ashford to P for Pinner. They are kept in a sorted
             linked list. To find the station at kilometre fifty seven, the train starts at the beginning and stops
             everywhere. It takes thirteen steps to reach Marden. A sorted array could be searched by halves, but a
             list has no middle to jump to.""",
             line(levels=1, path=slow, marks={"Marden": "ok"}), "thirteen steps to Marden"),
        step("Express lines above it", "Express lines above it",
             """So we build express lines above it. The slow line, level one, stops everywhere. On level two, a train stops at about
             half of the stations. On level three at about a quarter, and on level four at even fewer. This is a skip
             list. Each station has one pointer for each level that it stands on.""",
             line(), "each level skips about half of the one below", ["level 4", "level 3", "level 2"]),
        step("Express lines above it", "A coin decides",
             """Who decides which stations get an express? A coin. Each new station is on the lowest line. Then a coin
             is tossed: heads, and it is on the next line as well; tails, and it is not. No planning is needed. With
             many stations, chance makes each level about half as long as the one below. Sixteen stations need only
             thirty pointers.""",
             costs("chance to stand on a level", "level 1: always", "level 2: 1/2", "level 3: 1/4", "level 4: 1/8"), "about two pointers for each station", ["30 forward"]),
        step("Ride the express, then change", "Ride the express, then change",
             """Now we look for kilometre fifty seven again. Take the top line, and ride as long as the next stop is not
             too far. Hailey is fine, but Pinner is past it. So change to the line below, and ride to Lydd. Go down again,
             and the next stop is Marden. Three steps instead of thirteen.""",
             line(path=[[4, "head", "Hailey"], [3, "Hailey", "Lydd"], [1, "Lydd", "Marden"]], marks={"Hailey": "hi", "Lydd": "hi", "Marden": "ok"}),
             "Hailey, Lydd, Marden: three steps", ["km 57"]),
        step("Ride the express, then change", "A station that is not there",
             """And kilometre sixty? The way is the same, and it goes on from Marden to the next stop. That is Norley,
             at kilometre sixty two, which is already too far. On the lowest line nothing lies in between, so there is
             no such station. Four steps are enough to be sure.""",
             line(path=[[4, "head", "Hailey"], [3, "Hailey", "Lydd"], [1, "Lydd", "Marden"], [1, "Marden", "Norley"]], marks={"Marden": "hi", "Norley": "bad"}),
             "Norley is too far, so there is none", ["km 60"]),
        step("A station opens, and one closes", "A station opens",
             """A new station opens at kilometre fifty. On the way to its place, we remember where we changed lines. The
             coin puts Quarry on the lowest line only, so two pointers are set. No other station moves, and no other
             station changes its lines.""",
             line(extra=[(11, "Quarry", 1)], marks={"Quarry": "new"}), "two pointers set, and nothing moves", ["insert Quarry", "nothing is shifted"]),
        step("A station opens, and one closes", "A station closes",
             """Hailey is closed, although it stands on all four lines. On each line, the station before it now points
             past it. That is four pointers. A tree would have to be put back in balance now, but a skip list leaves
             everything to chance, and needs no repair.""",
             dict(type="skiplist", stations=[n for n in NAMES if n != "Hailey"], heights=[h for n, h in zip(NAMES, HEIGHTS) if n != "Hailey"], marks={}, initials=True),
             "one pointer on each of its four lines", ["Hailey, which"]),
        step("An unlucky coin", "An unlucky coin",
             """What if the coin always shows tails? Then there is only the slow line, and it takes thirteen steps to
             Marden again. This can happen, but with many stations it hardly ever does. And it depends only on the
             coin. No unlucky order of the stations can cause it.""",
             line(levels=1, path=slow, marks={"Marden": "ok"}), "one line, and no express", ["every toss", "the shape"]),
    ]
    if v.recursive:
        steps.append(step("Ride the express, then change", "Each move is a call",
                          """Here the ride is written with a function that calls itself. Each move is one call: either one
                          station further, or one line down. To Marden, that is six calls. With normal luck, the calls
                          stay few. Only with the unlucky coin, and a million stations, there would be one call for each
                          station, and the memory for waiting calls would run out.""",
                          calls("ride to Hailey", "down", "ride to Lydd", "down", "down", "ride to Marden"), "six moves, six calls", ["6 calls deep"]))
    if v.generic:
        steps.append(step("Any key that has an order", "Any key that has an order",
                          """The stations are found by their kilometre, but any key will do that can be put in order. Here is
                          the same structure from the name of a station to its kilometre. """ + generic(v),
                          dict(type="skiplist", stations=["Ashford", "Denby", "Hailey", "Marden"], heights=[1, 3, 2, 1], marks={"Marden": "ok"}), "now sorted by name"))
    steps += [
        step("Good days and bad days", "What a search costs",
             """The demo looks for each of one thousand stations. It takes one step at best, about ten on average, and
             twenty four at worst. The plain list needs five hundred on average. So finding, adding and taking out are
             O of log n on average. The worst case is O of n, when the coin always shows tails.""",
             side(costs("skip list, 1,000 stations", "best 1", "average 9.7", "worst 24"),
                  costs("plain linked list", "best 1", "average 500.5", "worst 1,000"), vertical=True),
             "O(log n) on average", ["find among", "one sorted linked list", "find, insert"]),
        step("Good days and bad days", "The memory it needs",
             """And the memory? One thousand stations have about two thousand pointers, two for each: O of n. """ +
             ("The recursive search also keeps one waiting call for each move, thirty four at most here. " if v.recursive else "") +
             """To sum up: a skip list is a sorted linked list with express lines, and a coin decides who gets one. It is
             as fast as a balanced tree, and much easier to write. Thanks for watching.""",
             line(4, 12), "about two pointers for each station", ["forward pointers for 1,000", "already in"]),
    ]
    return line(4, 12), steps

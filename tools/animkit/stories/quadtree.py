"""The quadtree: a visitor in a park looks for trees on the map of a phone."""

from animkit import step

TITLE = "Quadtree"
SUBTITLE = ("A map that is cut into smaller squares only where there is much to see, "
            "so a phone finds the trees on its screen without looking at all of them.")

TREES = [["Oak", 2, 3], ["Ash", 12, 4], ["Elm", 5, 13], ["Fir", 10, 11], ["Yew", 3, 1],
         ["Lime", 1, 2, "left"], ["Pine", 6, 2], ["Birch", 2, 1, "left"], ["Maple", 13, 14], ["Beech", 5, 6]]
QUARTERS = [[8, 0, 8, 16, "cold"], [0, 8, 16, 8, "cold"]]
CORNER = [[4, 0, 4, 8, "cold"], [0, 4, 8, 4, "cold"]]


def park(names, lines=(), marks=None, rects=(), title=None):
    """The map with some of the trees. A tree stands in the middle of its place."""
    points = [[t[1] + .5, t[2] + .5, t[0]] + t[3:] for t in TREES if t[0] in names.split()]
    p = dict(type="plane", span=16, size=520, points=points, lines=list(lines), marks=marks or {}, rects=list(rects))
    return dict(p, title=title) if title else p


FIVE = "Oak Ash Elm Fir Yew"
ALL = " ".join(t[0] for t in TREES)
LEFT = " ".join(t[0] for t in TREES if t[0] not in ("Pine", "Lime"))


def story(v):
    steps = [
        step("Which trees are on the screen?", "A map of a park",
             """A quadtree is a way to store things that have a place on a map, so that everything near one spot can
             be found quickly. Quad means four, and you will soon see why. Here is a park with ten trees. Each tree
             has a name, and two numbers: how far it is to the right, and how far it is up.""",
             park(ALL), "ten trees, each with its place", ["ten trees"]),
        step("Which trees are on the screen?", "The phone shows only a part",
             """A visitor opens the map on a phone. The screen shows only a part of the park, and the phone must find
             the trees on that part. It could go through a list of all trees, and check each one. With ten trees
             that is fine. But a big park has thousands, and the list would be checked again each time the visitor
             moves the map.""",
             park(ALL, rects=[[4, 0, 12, 8, "hi"]], marks={"Pine": "ok", "Beech": "ok"}),
             "only Pine and Beech are on the screen", ["the screen of a phone", "a list would"]),
        step("One square, until it is full", "One big square",
             """So let us sort the trees by where they stand. We begin with one square, which is the whole park. A
             square has room for four trees. Oak, Ash, Elm and Fir fit in, and nothing else is needed yet.""",
             park("Oak Ash Elm Fir", marks=dict.fromkeys(["Oak", "Ash", "Elm", "Fir"], "ok")),
             "four trees fit in one square", ["room for four"]),
        step("One square, until it is full", "The fifth tree",
             """Now Yew is planted, and the square is full. So the square is split into four quarters, and each tree
             moves to the quarter where it stands. That is the four in the name. Oak and Yew stand close together,
             so they share the quarter at the bottom left, the south-west.""",
             park(FIVE, QUARTERS, {"Yew": "new"}), "one full square becomes four quarters",
             ["Yew is the fifth", "as (south-west"]),
        step("Small squares only where it is crowded", "The crowded corner",
             """Five more trees come. Most quarters still have room. But the south-west gets its fifth tree, so it is
             split in the same way, into four smaller quarters. The rest of the map stays as it is. Small squares
             appear only where many trees stand together, and an empty meadow stays one big square.""",
             park(ALL, QUARTERS + CORNER, dict.fromkeys(["Oak", "Yew", "Lime", "Birch"], "hi")),
             "only the crowded quarter is split again"),
        step("Small squares only where it is crowded", "The same map as a tree",
             """This is how the computer keeps it. The whole park is at the top. Below it are its four quarters, and
             below the crowded quarter are four more. Each square also keeps a number: how many trees it has in
             total. The squares form a tree, and that is why this is called a quadtree.""",
             dict(type="tree", dx=74, dy=110, r=31, marks={"10": "hi", "6": "hi"},
                  tree=["10", ["6", "4", "1", "0", "1 "], "1  ", "1   ", "2"],
                  note="in each row: south-west, south-east, north-west, north-east"),
             "each square knows how many trees it has", ["with all ten trees"]),
        step("Zooming in", "Zoomed out",
             """When the visitor zooms out, the names would not fit on the screen. So the phone shows one number for
             each quarter: six, one, one and two. The squares already know these numbers, so the phone does not
             look at a single tree.""",
             dict(type="grid", cell_w=150, cell_h=110, rows=[["1 tree", "2 trees"], ["6 trees", "1 tree"]],
                  marks={"1,0": "hi"}, title="one number for each quarter"),
             "no tree had to be looked at", ["one number for each quarter", "no tree had"]),
        step("Zooming in", "Zoomed in",
             """Now the visitor zooms in, on the part in amber. The phone starts with the whole park, and opens only
             squares that touch the screen. The two quarters at the top do not touch it, so they are left out at
             once. The small crowded corner does not touch it either, so its four trees are never looked at. Five
             squares are opened, and Pine and Beech are found.""",
             park(ALL, QUARTERS + CORNER, {"Pine": "ok", "Beech": "ok", "Ash": "bad", "Oak": "dim", "Yew": "dim", "Lime": "dim",
                                          "Birch": "dim", "Elm": "dim", "Fir": "dim", "Maple": "dim"},
                  [[4, 0, 12, 8, "hi"]]),
             "Ash was looked at, but it is not on the screen", ["zoomed in on", "the crowded corner"]),
    ]
    if v.recursive:
        steps.append(step("Zooming in", "A square asks its quarters",
             """How is this written? A function looks at one square. If the square does not touch the screen, it
             stops at once. If the square is split, the function calls itself for each of the four quarters. If it is
             not split, it checks the few trees inside. Each call waits until the smaller one below it is done, so
             there is never more than one waiting call for each row of squares.""",
             dict(type="stack", width=300, cells=["the whole park", "the south-west", "its small quarter"], top_label="now",
                  marks={"2": "hi"}), "one call for each row of squares", ["zoomed in on"]))
    else:
        steps.append(step("Zooming in", "The squares that wait",
             """How is this written? With a loop, and a pile of squares that still have to be opened. The loop takes
             the top square from the pile. If it does not touch the screen, it is thrown away. If it is split, its
             four quarters go on the pile. If it is not split, its few trees are checked. When the pile is empty, the
             search is done.""",
             dict(type="stack", width=260, cells=["north-east", "north-west", "south-east", "south-west"], top_label="next",
                  marks={"3": "hi"}), "the four quarters wait on a pile", ["zoomed in on"]))
    steps += [
        step("Two trees are cut down", "Two trees are cut down",
             """Pine and Lime are cut down. Now the south-west has only four trees left, and four fit in one square.
             So the small quarters are taken away, and their trees move back together. The map is always as simple as
             the trees allow.""",
             park(LEFT, QUARTERS, dict.fromkeys(["Oak", "Yew", "Birch", "Beech"], "ok")),
             "four trees fit in one square again"),
        step("Good days and bad days", "A good day",
             """How fast is it? The demo plants one thousand trees all over a big map. To find one of them by its
             place, only five or six squares are opened, and never more than seven. Each step down leaves three
             quarters of the map behind. So the average time grows with the logarithm of the number of trees: four
             times as many trees need only about one more step. In the best case, a tree stands almost alone in a
             big square, and the time does not grow at all.""",
             dict(type="array", index=False, cells=["best 5", "average 5.6", "worst 7"], marks={"0": "ok", "1": "ok", "2": "hi"},
                  title="squares opened to find one of 1,000 trees"),
             "average O(log n), best O(1)", ["1,000 trees all over", "finding one of them"]),
        step("Good days and bad days", "The trees on one screen",
             """To find all trees on a small screen, about twenty squares are opened, out of more than seven hundred.
             If only their number is wanted, it is a little less, because a square that is wholly on the screen
             answers without being opened. In the worst case the screen shows the whole park, and then of course every
             tree must be listed.""",
             dict(type="array", index=False, cells=["best 8", "average 19.9", "worst 32"], marks={"0": "ok", "1": "ok", "2": "hi"},
                  title="squares opened for one screen, of 713 squares"),
             "only the squares that the screen touches", ["all trees on a screen", "only the number", "trees on a screen"]),
        step("Good days and bad days", "A bad day",
             """The bad day comes when trees stand very close together on a very large map. Here are five trees side
             by side in one corner. The map is halved, and all five are still in the same quarter. It is halved again,
             and again. It takes nineteen squares to reach a tree, although there are only five trees. So the worst
             time does not depend on the number of trees, but on how often the side of the map can be halved.""",
             dict(type="plane", span=16, size=520, points=[[.25 + i * .37, .35, ""] for i in range(5)], lines=[
                 [8, 0, 8, 16, "bad"], [0, 8, 16, 8, "bad"], [4, 0, 4, 8, "bad"], [0, 4, 8, 4, "bad"],
                 [2, 0, 2, 4, "bad"], [0, 2, 4, 2, "bad"]]),
             "worst O(log s), for a map with a side of s", ["five trees side by side", "they stay together", "find, insert"]),
        step("Good days and bad days", "The memory it needs",
             """And the memory? With trees all over the map, the number of squares grows with the number of trees. When
             trees stand in tight groups, there are more rows of squares, and so more memory. """ + (
             """Each row also needs one waiting call while a function runs, but there are never more than thirty
             rows.""" if v.recursive else
             """The pile of waiting squares is small, because there are never more than thirty rows.""") +
             """ To sum up: a quadtree cuts a map into quarters, but only where it is crowded, and a search leaves out
             every square that it does not touch. Maps, games and drawing programs all use this idea. Thanks for
             watching.""",
             park(ALL, QUARTERS + CORNER), "small squares only where it is crowded",
             ["space:"] + (["call stack"] if v.recursive else []) + ["already in " + v.language]),
    ]
    return park("Oak Ash Elm Fir"), steps

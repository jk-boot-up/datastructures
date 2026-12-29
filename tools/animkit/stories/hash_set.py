"""The hash set: a guest list."""

from animkit import step
from stories.common import calls, costs, generic, side

TITLE = "Hash Set"
SUBTITLE = "A guest list that answers one question at once, is this name in, and never holds a name twice."


def names(*cells, marks=None, title=None):
    return dict(type="array", index=False, cells=list(cells), marks=marks or {}, **(dict(title=title) if title else {}))


def story(v):
    steps = [
        step("A queue at the door", "A queue at the door",
             """There is a party with one thousand guests, and somebody stands at the door with a list on paper. For each guest,
             the list is read from the top, five hundred names on average. For someone who is not invited, all one
             thousand are read. Outside, the queue is getting longer.""",
             costs("names read, among 1,000", "average 500.5", "worst 1,000"), "one name after another"),
        step("Is this name in?", "The name leads to its place",
             """A set does this better. The letters of a name are turned into a number, the hash, and the number leads to a
             small box. Only that box is looked into. Cat is found with one comparison. Zoe leads to an empty box, so the
             answer is no, without a single comparison. A set keeps no order, and no second piece of information. It
             only knows what is in it.""",
             side(names("Dan", "Ann", "Ben", "Cat", marks={"3": "ok"}, title="the family's list"), names("Zoe?", marks={"0": "bad"}, title="not in")), "in, or not in"),
        step("Never in twice", "Never in twice",
             """Ann is added again, but Ann is in already, and the set stays as it is. It tells us so, which is useful: adding
             is also a question. Eve is new, and goes in. Dan is taken out. A second try to take Dan out finds nothing.""",
             names("Ann", "Ben", "Cat", "Eve", marks={"0": "hi", "3": "new"}), "each name at most once"),
        step("Two lists, one party", "Everybody on either list",
             """Now there are two lists, the family's and the friends'. Whom do we invite? Everybody on either list, but nobody
             twice, although Eve and Cat are on both. This is called the union. Put the first list in a new set, then the second, and the set
             leaves out the doubles by itself.""",
             side(names("Ann", "Ben", "Eve", "Cat", marks={"2": "hi", "3": "hi"}, title="family"), names("Eve", "Gus", "Fay", "Cat", marks={"0": "hi", "3": "hi"}, title="friends"),
                  names("Ann", "Ben", "Eve", "Gus", "Fay", "Cat", marks={str(i): "ok" for i in range(6)}, title="union: on either list"), vertical=True), "the union: nobody is invited twice", ["family", "friends", "union"]),
        step("Two lists, one party", "On both lists",
             """And who is on both lists? Go through one list, and ask the other set about each name. This is called the
             intersection. Here it is Eve and Cat. Each question is quick, so the whole answer is quick too.""",
             side(names("Ann", "Ben", "Eve", "Cat", marks={"2": "ok", "3": "ok"}, title="family"), names("Eve", "Cat", marks={"0": "ok", "1": "ok"}, title="intersection: on both"), vertical=True),
             "the intersection: Eve and Cat", ["intersection"]),
    ]
    if v.generic:
        steps.append(step("Any element with a hash|Any element with a hashCode", "Two guests called Ann",
                          """There are two guests called Ann, from different streets. So a guest is now a name and a street
                          together, and the set takes both. The hash and the comparison must use the same parts, or a guest would be
                          in the set and not be found. """ + generic(v),
                          names("Ann, Mill Lane", "Ann, another street", marks={"0": "ok", "1": "ok"}), "a name and a street together"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? Among one thousand guests, about one comparison, whether the name is in or not. That is O of
             one on average. At worst, all names have the same hash and stand in one long chain, which is O of n. """ +
             ("Here each step along a chain is a function call that waits, so then the calls would pile up too. " if v.recursive else "") +
             """Union and intersection go once through the lists. The space is one node for each name. To sum up: when the
             only question is whether something is in, and never how often or where, a set is the right
             structure. Thanks for watching.""",
             side(costs("a guest who is in", "best 1", "average 1.4", "worst 3"), costs("a guest who is not", "best 0", "average 1.2", "worst 3"),
                  costs("all names with one hash", "best 1", "average 512.5", "worst 1,024"), vertical=True), "O(1) on average, O(n) at worst"))
    return names("Dan", "Ann", "Ben", "Cat", title="the family's list"), steps

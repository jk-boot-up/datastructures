"""The cuckoo hash table: a cloakroom where every coat has exactly two possible lockers."""

from animkit import step
from stories.common import costs, generic, side

TITLE = "Cuckoo Hash Table"
SUBTITLE = "A cloakroom where each coat can only be in one of two lockers, so two looks always settle it."


def rows(a, b, marks=None):
    def row(d):
        return [d.get(i, "") for i in range(8)]
    return dict(type="grid", cell_w=70, cell_h=60, text=22, rows=[row(a), row(b)], row_labels=["row A", "row B"], col_labels=list(range(8)), marks=marks or {}, sparse=True)


def story(v):
    steps = [
        step("A quick table with slow days", "A promise",
             """An ordinary hash table is quick on most days. But unlucky keys pile up, and then one search may walk past all
             of them. This cloakroom makes a promise. Each coat is in one of two lockers. If it is in neither, it is not
             here. So two looks always settle it, even on the worst day.""",
             costs("looks to find a coat", "best 1", "worst 2"), "never more than two looks"),
        step("Two lockers for every guest", "Two lockers for every guest",
             """There are two rows of lockers, A and B. The name of the guest is turned into two numbers, one for each row. Ann
             may use locker one in row A, or locker two in row B. Cat may use locker six in row A, or two in row B. Both
             lockers in row A are free, so the coats go in there.""",
             rows({1: "Ann", 6: "Cat"}, {}, {"0,1": "new", "0,6": "new"}), "one possible locker in each row"),
        step("Pushed out, like an egg from a nest", "Pushed out",
             """Dan may use locker one in row A, but Ann's coat is in it. Dan's coat goes in anyway, and Ann's is pushed out.
             It has a second locker, two in row B, and moves there. The cuckoo does the same: it lays its egg in another bird's nest,
             and the other egg is pushed out. That is where the name comes from.""",
             rows({1: "Dan", 6: "Cat"}, {2: "Ann"}, {"0,1": "new", "1,2": "hi"}), "Ann's coat moves to its other locker", ["Dan has", "Dan's coat"]),
        step("Pushed out, like an egg from a nest", "One pushes the next",
             """Then Leo comes, and locker six is taken by Cat. Leo's coat goes in. Cat's coat moves to row B and pushes out Ann's. Ann's
             goes back to row A and pushes out Dan's. And Dan's finds a free locker in row B. Three moves, and everybody is
             in one of their own two lockers again.""",
             rows({1: "Ann", 6: "Leo"}, {0: "Dan", 2: "Cat"}, {"0,6": "new", "0,1": "hi", "1,0": "hi", "1,2": "hi"}), "three moves, and all coats hang", ["Leo has", "3 moves"]),
        step("Pushed out, like an egg from a nest", "Two looks",
             """Now somebody asks for Dan's coat. Look in locker one of row A. It is not there. Look in locker zero of row
             B, and there it is. All the pushing happens when a coat comes in. When it is collected, it is always
             quick.""",
             rows({1: "Ann", 6: "Leo"}, {0: "Dan", 2: "Cat"}, {"0,1": "bad", "1,0": "ok"}), "two looks, and never more", ["2 looks"]),
        step("Three coats, two lockers", "Round and round",
             """Ida may use six in row A, or two in row B. But so may Leo and Cat. Three coats, and only two lockers: they
             would push each other round for ever. So after a number of moves the cloakroom gives up, and doubles its rows. With more lockers the three get
             different ones. Only if three names had exactly the same hash, no size would help, and the third
             is refused.""",
             rows({6: "Leo"}, {2: "Cat"}, {"0,6": "bad", "1,2": "bad"}), "Ida, Leo and Cat want the same two", ["Ida has", "for ever", "gives up", "no number"]),
    ]
    if v.generic:
        steps.append(step("Any key with a hash|Any key with a hashCode", "Any key with a hash",
                          """The key can also be the number on a ticket. Both lockers are worked out from one hash, so a new
                          kind of key needs nothing extra. """ + generic(v),
                          dict(type="array", index=False, cells=["ticket 107", "hash", "row A or row B"], marks={"0": "hi", "2": "ok"}), "one hash gives two lockers"))
    steps += [
        step("Good days and bad days", "Finding a coat",
             """How fast is it? Finding a coat takes one look at best, one point three on average, and two at worst. That is O of one, even
             in the worst case, and this is the promise that other hash tables cannot make. Taking a coat away is just as
             quick.""",
             costs("looks among 1,000 coats", "best 1", "average 1.3", "worst 2"), "O(1), even at worst", ["get among", "even in the worst case"]),
        step("Good days and bad days", "Hanging one up",
             """Hanging up a new coat is less than two moves on average. But when the rows have to grow, all coats are placed again,
             which is O of n. And there is a price in space. More than half of the lockers must stay empty, or the pushing
             never ends. To sum up: a cuckoo hash table works harder when something is put in, so that finding it is
             always quick. Thanks for watching.""",
             costs("moves to hang up a coat", "best 0", "average below 2", "worst O(n)"), "O(1) on average, and half the lockers empty", ["put, 1,000", "even in the worst case", "space", "already in"]),
    ]
    return rows({1: "Ann", 6: "Cat"}, {}), steps

"""The consistent hash ring: library branches that open and close."""

from animkit import step
from stories.common import calls, costs, generic, side

TITLE = "Consistent Hash Ring"
SUBTITLE = "Books are shared among library branches on a circle, so when a branch opens, only its own share of books moves."

BRANCHES = [[105, "West"], [234, "East"], [285, "North"]]
BOOKS = [[153, "Emma"], [21, "Persuasion"], [302, "Dubliners"]]


def ring(books=True, marks=None, way=()):
    return dict(type="ring", points=BRANCHES + (BOOKS if books else []), nodes=["West", "East", "North"], marks=marks or {}, way=[list(w) for w in way])


def shares(title, *cells, **marks):
    return dict(type="array", index=False, cells=list(cells), title=title, marks={k[1:]: m for k, m in marks.items()})


def story(v):
    steps = [
        step("One branch more, and every book moves", "One branch more",
             """One thousand books are shared among three branches of a library. The title of a book is turned into a number,
             it is divided by three, and the remainder names the branch. That is simple. But then a fourth branch opens. Now
             the number is divided by four, nearly every remainder changes, and seven hundred and fifty two books have to move. For one
             new branch!""",
             side(shares("divided by 3", "0", "1", "2"), shares("divided by 4", "0", "1", "2", "3", _3="new")), "752 of 1,000 books must move"),
        step("Branches and books on one circle", "A circle",
             """So let us forget the remainder, and draw a circle. The name of each branch is turned into a number too, and the number is a
             place on the circle. West is at one hundred and five degrees, East at two hundred and thirty four, and North at two hundred and eighty five.""",
             ring(False), "each branch has a place on the circle", ["degrees"]),
        step("Branches and books on one circle", "Go on to the next branch",
             """Each book gets a place on the same circle. From there, go round clockwise, until you meet a branch. Emma is at one hundred and fifty
             three, and the next branch is East. Dubliners is behind the last branch, so it goes past the top, and
             on to West. This is a consistent hash ring.""",
             ring(True, {"Emma": "hi", "Dubliners": "hi", "East": "ok", "West": "ok"}, [(153, 234), (302, 105)]), "clockwise to the next branch", ["Emma", "Dubliners", "Persuasion"]),
        step("Fair shares", "Fair shares",
             """But the branches do not stand evenly on the circle. The gap before West is large, so West gets five hundred and
             fourteen books, and North only one hundred and thirty six. The remedy is simple. Each branch gets not one place on the circle, but one hundred.
             Large and small gaps even out, and the shares become nearly equal.""",
             side(shares("1 point each", "North 136", "East 350", "West 514", _0="bad", _2="bad"), shares("100 points each", "North 337", "East 281", "West 382", _0="ok", _1="ok", _2="ok"), vertical=True),
             "many places make fair shares"),
        step("The fourth branch opens", "The fourth branch opens",
             """Now the fourth branch opens, and is called South. Its one hundred points go on the circle. Each of them takes
             over only the books just before it. Two hundred and forty one books move, and all of them move to South. Every other
             book stays where it was. Before, it was seven hundred and fifty two.""",
             shares("books in each branch", "North 293", "East 225", "West 241", "South 241", _3="new"), "only 241 books move, all to South"),
        step("A branch closes", "A branch closes",
             """And when a branch closes? East goes, and its points leave the circle. Its two hundred and twenty five books each go on to
             the next branch. The books of the other branches do not move at all.""",
             shares("books in each branch", "North 391", "West 314", "South 295", _0="hi", _1="hi", _2="hi"), "exactly the books that East had"),
    ]
    if v.generic:
        steps.append(step("Any node, any key", "Customers and machines",
                          """The ring is not only for books. In a data centre, the numbers of customers are shared among machines in the
                          same way. """ + generic(v),
                          shares("a customer's number leads to a machine", "customer 5001", "machine 2", _0="hi", _1="ok"), "from a customer to a machine"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? The points are kept in a sorted array, and the next one is found by halving. Among three
             hundred points, that takes eight or nine comparisons, in the best, the average and the worst case. That is O
             of log p, for p points. """ +
             ("Each halving is a function call here, so only a handful of calls ever wait. " if v.recursive else "") +
             """Opening or closing one of n branches moves about one book in n. The space is one place for each point.
             To sum up: when the number of places changes, a ring moves only what has to move. Large websites and databases share
             their data like this. Thanks for watching.""",
             costs("comparisons among 300 points", "best 8", "average 8.3", "worst 9"), "O(log p) for p points"))
    return ring(False), steps

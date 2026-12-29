"""The treap: tickets that draw a number out of a hat."""

from animkit import step
from stories.common import costs, generic, side, tree

TITLE = "Treap"
SUBTITLE = "Tickets come in order, which is bad for a search tree, so each ticket draws a random number that decides its height."


def tickets(t, marks=None, title=None):
    return tree(t, marks, title, r=26, dx=72)


FINAL = "(1:40 2:90 ((3:10 4:70 6:60) 7:80 -))"


def story(v):
    steps = [
        step("Tickets come in order", "Tickets come in order",
             """A ticket office gives out ticket one, then two, then three, and it must find any of them quickly. For a plain
             search tree this is the worst possible order. Each ticket goes to the right of the last, and the tree becomes one long line. If only the
             tickets came in a mixed order! But nobody can choose that.""",
             tree("(- 1 (- 2 (- 3 (- 4 5))))", {"5": "bad"}, dy=70), "in order, they make a line"),
        step("A number out of a hat", "A number out of a hat",
             """So chance has to help. Every ticket draws a number out of a hat. In the picture, it is the small number at its side. The rule: whoever has drawn the higher number
             stands above. Ticket one has drawn forty, two has ninety, and three has ten. So two is at the top. From left to right, the
             tickets are in order. From top to bottom, the draws go down. It is a search tree and a heap in one, and the name treap is
             made of both words.""",
             tickets("(1:40 2:90 3:10)", {"2": "hi"}), "the higher draw stands above"),
        step("A new ticket", "A new ticket",
             """Ticket four comes, and draws seventy. First it takes its place as in any search tree, at the right of three. But seventy is
             more than three's ten. So the tree turns there, four comes up, and three goes down. Above it is ninety, and there it
             stops.""",
             tickets("(1:40 2:90 (3:10 4:70 -))", {"4": "new"}), "70 is above 10, but below 90"),
        step("A lucky draw", "A lucky draw",
             """Ticket five draws ninety five, the highest number so far. It climbs all the way to the top, and all smaller tickets are on its left. Then come six
             and seven, with sixty and eighty.""",
             tickets("((1:40 2:90 (3:10 4:70 -)) 5:95 (6:60 7:80 -))", {"5": "new"}), "95 goes to the very top"),
        step("A ticket is finished", "Two parts are merged",
             """Ticket five is finished and leaves. What remains is two trees, the smaller tickets and the larger ones. They are
             merged from the top. Compare the two at the top, and the higher draw goes above. Do the same again below it, until one side is
             empty.""",
             tickets(FINAL, {"2": "hi", "7": "hi", "4": "hi", "6": "hi"}), "the higher draw always goes above"),
        step("The order they came in does not matter", "Always the same tree",
             """Now give out the same tickets, with the same draws, in another order. The tree is exactly the same. Only the draws decide
             who stands above whom, never the order of arrival. So it is always as if the tickets had come in a mixed order.""",
             tickets(FINAL), "the same draws give the same tree"),
    ]
    if v.generic:
        steps.append(step("Any key with an order", "Tickets with names",
             """A ticket may also carry a name. The key is then a number with a name, ordered by the number. """ + generic(v),
             dict(type="array", index=False, cells=["10 Ben", "11 Cat", "12 Ann"]), "ordered by the ticket's number"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? One thousand tickets that arrive in order need eleven comparisons on average, and twenty at
             worst. Only if the draws themselves happened to be in order would the tree be a line. With one thousand random draws, that is
             next to impossible. So searching, putting in and taking out are O of log n on average, and O of n at worst. """ +
             ("The recursive form makes one call for each row, so it needs only a few. " if v.recursive else "") +
             """The space is O of n. To sum up: a treap has very simple rules, and lets chance keep the tree low. Thanks
             for watching.""",
             side(costs("tickets that arrived in order", "best 1", "average 11.3", "worst 20"), costs("if the draws were in order too", "best 1", "average 500.5", "worst 1,000"), vertical=True),
             "O(log n) on average"))
    return tickets(FINAL), steps

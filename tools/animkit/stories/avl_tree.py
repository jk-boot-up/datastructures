"""The AVL tree: a fair game of higher or lower."""

from animkit import step
from stories.common import costs, generic, side, tree

TITLE = "AVL Tree"
SUBTITLE = "A search tree that turns a little whenever one side gets too deep, so it never becomes a long line."
LINE = "(- 1 (- 2 (- 3 (- 4 (- 5 (- 6 7))))))"


def story(v):
    steps = [
        step("An unfair game", "One long line",
             """In a search tree, lower numbers go left and higher ones go right. That is quick when the tree is low. But let the
             numbers one to seven arrive in that order. Each is higher than the last, so each hangs to its right. Finding seven now
             takes seven questions. This is no better than a list.""",
             tree(LINE, {"7": "bad"}, dy=58), "seven questions to find 7"),
        step("A rule that keeps it fair", "One simple rule",
             """The A V L tree has one more rule. At every number, the left side and the right side may differ by one row at
             most. With one and two, there is nothing on the left of one, and one row on the right. That is still
             allowed.""",
             tree("(- 1 2)", {"1": "ok"}), "a difference of one row is allowed"),
        step("One turn", "One turn",
             """Then three arrives. Now one has nothing on its left, and two rows on its right. That is too much. So the tree
             turns at this place. Two comes up, and one goes down on its left. From left to right it is still one, two,
             three. Only the first question has changed. Such a turn is called a rotation.""",
             side(tree("(- 1 (- 2 3))", {"1": "bad"}, title="too deep on the right"), tree("(1 2 3)", {"2": "ok"}, title="after one turn")), "2 comes up, and 1 goes down"),
        step("The other numbers arrive", "It stays low",
             """The other numbers come: four, five, six, and seven. Whenever one side gets too deep, the tree turns. At the end there are seven
             numbers in three full rows. Finding seven takes three questions, not seven.""",
             tree("((1 2 3) 4 (5 6 7))", {"4": "hi", "6": "hi", "7": "ok"}), "three questions to find 7"),
        step("Two turns", "Two turns",
             """Sometimes one turn is not enough. Ten and thirty are there, and then twenty comes. It lies between the two, so the extra row
             is on the inside. The first turn puts twenty above thirty. The second puts it above ten. And the tree is
             even again.""",
             side(tree("(- 10 (20 30 -))", {"10": "bad"}, title="the inside is too deep"), tree("(- 10 (- 20 30))", {"20": "hi"}, title="after one turn"), tree("(10 20 30)", {"20": "ok"}, title="after two")), "the inside needs two turns"),
        step("Numbers taken out", "Taking numbers out",
             """Taking a number out can break the rule as well. When one, three and two are gone, the left of four is empty, and its right
             side has two rows. So the tree turns, six comes up, and all is well again. The check always goes from the changed place back up to
             the top.""",
             side(tree("(- 4 (5 6 7))", {"4": "bad"}, title="without 1, 3 and 2"), tree("((- 4 5) 6 7)", {"6": "ok"}, title="after one turn")), "the rule is checked on the way back up"),
    ]
    if v.generic:
        steps.append(step("Any key with an order", "Any key with an order",
             """The keys can be anything with an order. Here three players of a game are kept by name. They arrive in order of
             their names, and still Ben, the middle one, ends at the top. """ + generic(v),
             tree("(Ann:31 Ben:9 Cat:54)", {"Ben": "hi"}, r=30), "ordered by name, with the points beside it"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? One thousand numbers that arrive sorted now need ten comparisons at worst. In a plain search
             tree it would be one thousand. The price is small: a turn changes only a few pointers. So searching, putting in
             and taking out are O of log n, on average and even at worst. A million numbers never need more than twenty eight rows. """ +
             ("That is why the recursive form is safe: the calls are never deeper than the tree. " if v.recursive else "") +
             """The space is O of n. To sum up: check the two sides after every change, and turn when they differ too much. Thanks for
             watching.""",
             side(costs("comparisons, mixed order", "best 1", "average 9.2", "worst 12"), costs("comparisons, sorted order", "best 1", "average 9.0", "worst 10"), vertical=True),
             "O(log n), even at worst"))
    return tree("((1 2 3) 4 (5 6 7))"), steps

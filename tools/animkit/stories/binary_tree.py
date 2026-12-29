"""The binary tree: a family tree with two parents for everyone."""

from animkit import step
from stories.common import OVERFLOW, calls, costs, generic, side, tree

TITLE = "Binary Tree"
SUBTITLE = "A family tree where everyone has two places above them, and four ways to walk through it."
YEAR = dict(Ida=2001, Ruth=1972, Omar=1970, Nell=1945, Karl=1941, Vera=1938)


def story(v):
    def family(marks=None, order=None):
        t = "((Nell Ruth Karl) Ida (Vera Omar -))"
        for n in YEAR:
            if order:
                t = t.replace(n, "%s:%d" % (n, order.split().index(n) + 1))
            elif v.generic:
                t = t.replace(n, "%s:%d" % (n, YEAR[n]))
        return tree(t, marks, dx=84, r=32)

    steps = [
        step("Everyone has two parents", "Two places for everyone",
             """Here is the family of Ida. Ida's parents are Ruth and Omar. Ruth's parents are Nell and Karl, and of Omar's
             parents only Vera is known. A list cannot show this. After Ruth, who comes next, Omar or Nell? So each person gets two
             places, one on the left and one on the right. This is a binary tree. Ida, where it begins, is called the
             root.""",
             family({"Ida": "hi"}), "each node has a left and a right side"),
        step("Reading it generation by generation", "Row by row",
             """How do we read all names? One way is row by row. First Ida, then Ruth and Omar, then the three grandparents. This is called
             level order. The people who still have to be visited wait in a queue: first in, first out.""",
             family(order="Ida Ruth Omar Nell Karl Vera"), "level order: a queue does the waiting"),
        step("Following one side to the end", "Down one side first",
             """Another way is to go up the left side as far as possible, and only then to the right. There are three such
             walks, and they all take the same path. They differ only in when a name is written down. In pre-order, a
             person comes before the parents. So Ida is first, then Ruth and Ruth's parents, and then
             Omar's side.""",
             family(order="Ida Ruth Nell Karl Omar Vera"), "pre-order: a person before the parents", ["pre-order"]),
        step("Following one side to the end", "Between and after",
             """In in-order, a person is written down between the two parents, so the names come from left to right, as in the
             picture. In post-order, a person comes after both parents, and Ida is the very last. That is useful when the parts
             must be finished before the whole.""",
             side(dict(type="array", index=False, cells="Nell Ruth Karl Ida Omar Vera".split(), title="in-order", marks={"3": "hi"}),
                  dict(type="array", index=False, cells="Nell Karl Ruth Vera Omar Ida".split(), title="post-order", marks={"5": "hi"}), vertical=True), "in-order, and post-order", ["in-order", "post-order"]),
    ]
    if v.recursive:
        steps.append(step("The way back", "The way back",
             """After Nell, the walk must go back to Ruth. But Nell knows nothing about Ruth. Here the function calls itself: for
             Ida it calls itself for Ruth, and for Ruth it calls itself for Nell. Each call waits until the one it made is
             finished. So the way back is remembered by the calls themselves.""",
             calls("Ida waits", "Ruth waits", "Nell waits", "nobody: go back"), "one waiting call for each generation"))
    else:
        steps.append(step("The way back", "The way back",
             """After Nell, the walk must go back to Ruth. But Nell knows nothing about Ruth. So the walk keeps a stack. On the way
             up it puts Ida and Ruth on the stack, and later it takes them off again, the last one first. There are never more people
             waiting than there are generations.""",
             side(family({"Nell": "ok", "Ida": "hi", "Ruth": "hi"}), dict(type="stack", width=110, cells=["Ida", "Ruth", "Nell"], marks={"2": "ok"})), "the stack remembers the way back"))
    steps.append(step("Is Karl in the family?", "Is Karl in the family?",
             """Is Karl in the family? The search walks through the tree and finds Karl as the fourth. Zoe is not here, and that is known only after
             all six, because nothing in the tree says on which side to look. A tree with an order can do that better, and it is called a
             binary search tree.""",
             family({"Ida": "dim", "Ruth": "dim", "Nell": "dim", "Karl": "ok"}), "found as the fourth"))
    if v.generic:
        steps.append(step("One tree, any type", "A sum as a tree",
             """A tree can hold other things too. Here is a sum: two plus three, times four. The numbers are at the ends, and
             the signs join them. In post-order we get two, three, plus, four, times. A calculator works just like that: first
             both numbers, and then what to do with them. """ + generic(v),
             tree("((2 + 3) x 4)", {"+": "hi", "x": "hi"}), "two plus three, times four"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? A walk visits every node once, so it takes O of n in the best, the average and the worst case. The
             difference is in the space for the way back, which depends on the height. One thousand and twenty three people can stand in ten full rows. But if of each person only
             one parent is known, they make a line of one thousand and twenty three rows. """ +
             (OVERFLOW + "A chain that long is dangerous here, while a full tree is only a few calls deep. " if v.recursive else "The waiting nodes lie on a stack of our own, so even a very long line is no problem. ") +
             """To sum up: a binary tree gives each thing two places below it, and most trees in this course are built on that. Thanks
             for watching.""",
             costs("height with 1,023 people", "best 10", "worst 1,023"), "O(n) time, O(height) space"))
    return family(), steps

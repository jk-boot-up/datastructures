"""The binary search tree: the game of higher or lower."""

from animkit import step
from stories.common import calls, costs, generic, side, tree

TITLE = "Binary Search Tree"
SUBTITLE = "The game of higher or lower as a tree: each question throws away half of the numbers."


def story(v):
    steps = [
        step("Higher or lower", "Higher or lower",
             """You know this game. I think of a number between one and one hundred. Is it fifty? Higher. Is it seventy five? Lower.
             Is it sixty two? Yes! Each answer throws away half of what is left, so seven questions are always enough. A sorted array can be searched
             like that too. But putting a new number in means pushing the others along.""",
             dict(type="array", index=False, cells=["50?", "75?", "62?"], marks={"0": "hi", "1": "hi", "2": "ok"}, pointers=[[0, "higher"], [1, "lower"], [2, "yes"]]), "each answer throws away half"),
        step("Questions in a tree", "The questions make a tree",
             """So let us keep the questions in a tree. Fifty is asked first, so it is at the top. Twenty five is lower and
             goes to the left. Seventy five is higher and goes to the right. The rule is the same at every number:
             everything on its left is lower, and everything on its right is higher.""",
             tree("((12 25 37) 50 (62 75 87))", {"50": "hi"}), "lower to the left, higher to the right"),
        step("Playing the game", "Looking for a number",
             """Is thirty seven in the tree? It is lower than fifty, so go left. It is higher than twenty five, so go right. There
             it is, after three questions. The whole right side was never looked at.""",
             tree("((12 25 37) 50 (62 75 87))", {"50": "hi", "25": "hi", "37": "ok"}), "three questions", ["contains(37)|contains 37"]),
        step("Playing the game", "A new number",
             """And forty? It is higher than thirty seven, and nothing is there. So forty is not in the tree. But that empty place is
             exactly where it belongs. To put it in, hang it there. No other number has to move.""",
             tree("((12 25 (- 37 40)) 50 (62 75 87))", {"50": "hi", "25": "hi", "37": "hi", "40": "new"}), "the empty place is where 40 belongs", ["contains(40)|contains 40", "empty place"]),
        step("All in order", "All in order",
             """Read the left side, then the number, then the right side, at every place. The numbers come out sorted, without any
             sorting. The smallest is as far left as possible, and the largest as far right.""",
             tree("((12 25 (- 37 40)) 50 (62 75 87))", {"12": "ok", "87": "ok"}), "from left to right, they are sorted"),
        step("Numbers taken out", "One neighbour, or none",
             """Taking a number out has three cases. Twelve has nothing below it, so it simply goes. Thirty seven has only one side,
             with forty in it, and forty takes its place.""",
             tree("((- 25 40) 50 (62 75 87))", {"40": "hi"}), "12 goes, and 40 moves up", ["12 has", "37 has"]),
        step("Numbers taken out", "Two sides",
             """Fifty is harder, because it has two sides. Which number could stand in its place? The next larger one, which is sixty two. It
             is higher than everything on the left, and lower than everything else on the right. So it moves up, and the rule
             still holds everywhere.""",
             tree("((- 25 40) 62 (- 75 87))", {"62": "new"}), "the next larger number takes its place", ["50 has"]),
    ]
    if v.generic:
        steps.append(step("Any key with an order", "Any key with an order",
             """The keys need not be numbers. Here they are guesses, each with a number and a name, and the tree
             orders them by the number. All it needs to know is which of two keys comes first. """ + generic(v),
             tree("(18 41 73)".replace("18", "18:Cat").replace("41", "41:Ann").replace("73", "73:Ben")), "ordered by the number"))
    steps.append(step("Good days and bad days", "Low trees and long lines",
             """How fast is it? One thousand numbers in a mixed order need about twelve comparisons on average, and twenty three at worst.
             But when the numbers arrive sorted, each one is higher than the last and goes to its right. The tree becomes one long
             line, and the worst search takes one thousand comparisons. """ +
             ("Each comparison is a function call here, so in the line, one thousand calls wait. " if v.recursive else "") +
             """So searching, putting in and taking out are O of log n on average, and O of n at worst. The space is O of
             n. To sum up: it is a good idea with one weak point, the order of arrival. The next trees in this course repair exactly that. Thanks
             for watching.""",
             side(costs("numbers in a mixed order", "best 1", "average 11.6", "worst 23"), costs("numbers that arrived sorted", "best 1", "average 500.5", "worst 1,000"), vertical=True),
             "O(log n) on average, O(n) at worst"))
    return tree("((12 25 37) 50 (62 75 87))"), steps

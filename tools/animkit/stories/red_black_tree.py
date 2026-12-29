"""The red-black tree: a dictionary typed in from A to Z."""

from animkit import step
from stories.common import costs, generic, side, tree

TITLE = "Red-Black Tree"
SUBTITLE = "A dictionary typed in from A to Z: two colours and two rules keep the tree from becoming a long line."


def words(t, marks=None, title=None, **more):
    return tree(t, marks, title, r=28, dx=70, **more)


def story(v):
    steps = [
        step("A dictionary typed in from A to Z", "Typed in from A to Z",
             """Somebody types in a dictionary, from A to Z. In a plain search tree, each word comes after the last one, so
             it hangs to its right. The tree becomes one long line, and to find the last word, all the others are looked at. We need a tree
             that keeps itself low.""",
             words("(- ant (- bee (- cat (- dog eel))))", {"eel": "bad"}, dy=70), "a sorted list makes a long line"),
        step("Two colours, two rules", "Two colours, two rules",
             """Now every word gets a colour, red or black. And there are two rules. First: a red word never has a red word directly
             below it. Second: every way down from the top passes the same number of black words. What does that give us? One way may be black, black. Another may
             be black, red, black, red. So one way can be at most twice as long as another, and the tree stays low.""",
             words("((ant bee* cat) dog (eel fox* gnu))"), "no two reds in a row, equal blacks on every way"),
        step("New words come in red", "New words come in red",
             """The first word, ant, is black. Bee comes to its right, and it is red. A new word is always red, because then the number of
             black words does not change, and only the first rule can break. Here it does not, since ant is
             black.""",
             words("(- ant bee*)"), "a new word is red"),
        step("Two reds in a row: turn", "Two reds in a row",
             """Cat comes below bee. Both are red, and that is not allowed. On the other side of ant there is nothing. So the tree
             turns. Bee comes up and becomes black, and ant goes down and becomes red.""",
             side(words("(- ant (- bee* cat*))", {"cat": "new"}, title="two reds in a row"), words("(ant* bee cat*)", title="after the turn")), "bee comes up and turns black"),
        step("Reds on both sides: change colours", "Red on both sides",
             """Dog comes below cat, and again there are two reds in a row. But this time the word on the other side, ant, is red as well. Then
             nothing has to move. Ant and cat both turn black, and both rules hold again. Changing a colour is even
             cheaper than a turn.""",
             side(words("(ant* bee (- cat* dog*))", {"dog": "new"}, title="two reds in a row"), words("(ant bee (- cat dog*))", title="new colours")), "ant and cat turn black, and nothing moves"),
        step("The next words", "Eight words from A to Z",
             """Eel, fox, gnu and hen are typed in. Each time, the tree changes some colours or turns. Now dog is at the top, and
             eight words stand in four rows. Every way down passes two black words. Hen, the last word, is found after looking at
             four.""",
             words("((ant bee* cat) dog (eel fox* (- gnu hen*)))", {"hen": "ok"}), "eight words in four rows"),
        step("Words taken out", "Taking words out",
             """Hen is red, so it simply goes. No way loses a black word. Ant is black, and that is harder: the ways through it now have one
             black word too few. So the colours around it are changed, and bee turns black. Sometimes a turn is needed as
             well, but never more than a few.""",
             words("((- bee cat*) dog (eel fox* gnu))", {"bee": "hi"}), "bee turns black in place of ant"),
    ]
    if v.generic:
        steps.append(step("Any key with an order", "Words with a meaning",
             """In a real dictionary each word has a meaning. Here the keys are entries, a word together with its meaning,
             ordered by the word. """ + generic(v),
             tree("(elm ivy* oak)".replace("ivy*", "ivy"), {"ivy": "hi"}, r=28), "ordered by the word"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? One thousand words from A to Z need nine comparisons on average, and seventeen at worst. In
             a plain search tree it would be one thousand. So searching, putting in and taking out are O of log n, even at
             worst. A million words never make more than thirty nine rows. """ +
             ("So the calls of the recursive form stay few, and cannot fill the call stack. " if v.recursive else "") +
             """An A V L tree is a little lower, but this one needs less repair when it changes. That is why the sorted maps and sets of
             many languages are red-black trees. The space is O of n: two pointers and a colour for each word. Thanks
             for watching.""",
             side(costs("comparisons, mixed order", "best 1", "average 9.2", "worst 12"), costs("comparisons, from A to Z", "best 1", "average 9.4", "worst 17"), vertical=True),
             "O(log n), even at worst"))
    return words("((ant bee* cat) dog (eel fox* gnu))"), steps

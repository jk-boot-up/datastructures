"""The persistent list: every earlier state of a document, kept for free."""

from animkit import step
from stories.common import OVERFLOW, calls, costs, generic, side

TITLE = "Persistent List"
SUBTITLE = "A list that never changes: each edit gives a new one, and nearly everything is shared."
FIRST = ["Dear Ben,", "how are you?", "Yours, Ann"]


def story(v):
    def letter(title, lines, new=(), shared=()):
        """One letter: nodes made for it, and nodes that it shares with the one before."""
        marks = {str(i): "new" for i in new}
        marks.update({str(i): "ok" for i in shared})
        return dict(type="linked", nodes=list(lines), marks=marks, title=title)

    second = ["Monday"] + FIRST
    third = ["Monday", "Dear Ben,", "come to tea!", "Yours, Ann"]
    fourth = third[1:]
    fifth = ["Dear Ben,", "come to tea!", "Bring Cat!", "Yours, Ann"]

    steps = [
        step("Going back to yesterday", "Going back to yesterday",
             """Ann writes a letter to Ben, and changes it again and again. Sometimes she wants to go back to an earlier state. We could make a full copy of the letter before each change. But with a thousand lines and a thousand changes, that is a
             million lines. Is there a better way?""",
             letter("a letter with three lines", FIRST), "how can we keep every earlier state?"),
        step("A list that never changes", "A list that never changes",
             """Here is the idea: we never change a list. Each change makes a new list, and the old one stays as it was. That sounds like a lot of work. But when nothing ever changes, two lists can safely share their nodes. So the new list only
             needs a few nodes of its own.""",
             letter("first", FIRST), "nobody will ever change these nodes"),
        step("One more line at the front", "One more line at the front",
             """Ann puts the day at the front: Monday. We make one new node, and it leads to the old first one. That is the whole new letter. The green nodes are shared, they are there only once. And the first letter does not even know that there is one more
             node in front of it.""",
             side(letter("second", second, [0], [1, 2, 3]), letter("first", FIRST, (), [0, 1, 2]), vertical=True), "one node made, three shared", show=["1 made, 3 shared"]),
        step("Changing a line", "Changing a line",
             """Now she changes a line in the middle. How are you becomes come to tea. The new line gets a new node. But the node before it still leads to the old line, and we must not change it. So we make this one again too. And then the one before that,
             up to the front. Three nodes are made. The one behind the change is shared. """
             + ("""Each call makes one node, and the next call takes care of the rest of the list.""" if v.recursive else ""),
             side(letter("third", third, [0, 1, 2], [3]), letter("second", second, (), [3]), vertical=True), "all in front of the change is made again", show=["3 made, 1 shared, the one behind the change"]),
        step("Taking a line out, and putting one in", "Out, and in",
             """Monday is taken out again. For that, nothing has to be made at all. The new letter just begins at the second node. Then one more line goes in: Bring Cat! Again, the nodes in front of it are made again, and the ones behind it are
             shared.""",
             side(letter("fourth", fourth, (), [0, 1, 2]), letter("fifth", fifth, [0, 1, 2], [3]), vertical=True), "nothing made, and then three", show=["the first line is taken out: 0 made"]),
        step("Everything is still there", "Everything is still there",
             """All earlier letters are still there, exactly as they were. To undo a change, Ann just takes the letter before it. That takes no time at all. """
             + ("""When no list needs a node any more, Java removes it on its own.""" if v.lang == "java" else """Each node counts how many lead to it. When nobody does any more, it is removed."""),
             side(letter("first", FIRST), letter("second", second), letter("third", third), vertical=True), "undo is just taking the old one"),
    ]
    if v.generic:
        steps.append(step("Any type of value", "Any type of value",
                          """The list can hold other things too, for example lines that also know who has written them. """ + generic(v),
                          side(letter("before", ["Hello! (Ben)", "Yours (Ann)"], (), [1]), letter("after", ["Hello you! (Cat)", "Yours (Ann)"], [0], [1]), vertical=True), "a line and its author",
                          show=["Hello! by Ben, then Hello you! by Cat"]))
    if v.recursive:
        steps.append(step("How deep the calls go", "How deep the calls go",
                          """But there is a danger. To change the last line, each call waits for the next one, all the way to the end. """ + OVERFLOW
                          + """A loop has no such limit. So long lists are changed with loops.""",
                          calls("with: line 0", "with: line 1", "with: line 2", "and so on"), "one waiting call for each node"))
    steps.append(
        step("Good days and bad days", "What it costs",
             """What does it cost? A change at the front makes one node, or none. That is the best case, O of one. In a list of a thousand lines, a change makes five hundred nodes on average, and a thousand at worst, at the very end. So that is O of N.
             A full copy would always make a thousand. The space is O of N for the first list, and then only the new nodes for each change. """
             + ("""And while a node at the end is changed, the waiting calls need O of N on the call stack. """ if v.recursive else "")
             + """To sum up: what never changes can be shared by everybody. Thanks for watching.""",
             costs("nodes made to change one line of 1,000", "best 1", "average 500.5", "worst 1,000"), "O(1) at the front, O(n) at the end", show=["best 1, average 500.5"]))
    return side(letter("second", second, [0], [1, 2, 3]), letter("first", FIRST, (), [0, 1, 2]), vertical=True), steps

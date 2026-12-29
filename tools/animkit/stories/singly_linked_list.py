"""The singly linked list: a treasure hunt, where each clue says where the next one is."""

from animkit import step
from stories.common import OVERFLOW, calls, costs, generic, side

TITLE = "Singly Linked List"
SUBTITLE = "A treasure hunt in which every clue only knows the next one, so a new clue needs two changes and nothing else moves."
FAR = dict(oak="40m", bridge="120m", barn="75m", gate="10m", well="60m")


def story(v):
    def hunt(names, marks=None, pointers=((0, "head"),), **more):
        names = names.split()
        return dict(type="linked", nodes=[n + " " + FAR[n] if v.generic else n for n in names],
                    marks={str(names.index(k)): m for k, m in (marks or {}).items()}, pointers=[list(p) for p in pointers], **more)

    steps = [
        step("A route that keeps changing", "A treasure hunt",
             """Somebody prepares a treasure hunt. The clues are hidden at the oak, at the bridge and in the barn. The
             route is written down in an array, and then a new first clue is wanted. All three clues have to move one
             place. With a thousand clues, all one thousand would move, for a single new one.""",
             dict(type="array", cells=["new", "oak", "bridge", "barn"], marks={"0": "new", "1": "hi", "2": "hi", "3": "hi"}),
             "in an array, every clue moves"),
        step("Each clue points at the next", "Each clue points at the next",
             """In a real treasure hunt it is much easier. Each clue only says where the next one is. A linked list
             works in the same way. Each element is a node, which holds a value and a pointer to the next node. The last
             one points at nothing, which is called null. The list itself only remembers the first node, the head.""" +
             (" Here each clue also holds how far it is to walk." if v.generic else ""),
             hunt("oak bridge barn"), "the nodes may lie anywhere in memory"),
        step("Each clue points at the next", "Walking along the list",
             ("""How many clues are there? This is written with a function that calls itself. The number of clues from
              here is one, plus the number of clues from the next node on. When there is no next node, the answer is
              zero, and the waiting calls add up their ones.""" if v.recursive else
              """How many clues are there? The only way to know is to walk. Start at the head, follow the pointer to
              the next node, and count, until the pointer is null. There is no way to jump into the middle."""),
             calls("oak: 1 + the rest", "bridge: 1 + the rest", "barn: 1 + the rest", "null: 0") if v.recursive else
             hunt("oak bridge barn", {"barn": "hi"}, ((0, "1"), (1, "2"), (2, "3"))), "count = 3", ["count"]),
        step("A new place to start", "A new first clue",
             """Now the gate becomes the first clue. The gate points at the oak, and the head points at the gate. Two
             pointers are set, and nothing moves. It would be just as quick in a list of a million clues.""",
             hunt("gate oak bridge barn", {"gate": "new"}), "two pointers, and nothing moves", ["the gate|insertAtBeginning"]),
        step("A new place to start", "A clue in between",
             """The well goes in between the oak and the bridge. First we walk to the oak. Then the well points at the
             bridge, and the oak points at the well. The change itself is quick again. What takes time is the walk to
             the right place.""",
             hunt("gate oak well bridge barn", {"well": "new", "oak": "hi"}), "walk there, then set two pointers", ["the well|insertAtPosition"]),
        step("Where is the barn?", "Where is the barn?",
             """To find the barn, we start at the head and look at one node after another. It is the fifth. If a place
             is not in the list at all, we only know it after every node has been looked at.""",
             hunt("gate oak well bridge barn", {"gate": "dim", "oak": "dim", "well": "dim", "bridge": "dim", "barn": "ok"}), "five nodes looked at"),
        step("Clues taken away", "A clue is taken away",
             """The bridge is closed, so its clue must go. The well simply points past it, at the barn. The bridge is
             not on the route any more, and its memory is given back. To take the first clue away, the head moves on.
             The last one is harder: we must walk to the node before it, because a node does not know who points at it.""",
             hunt("gate oak well barn", {"well": "hi"}), "the well points past the bridge"),
        step("The hunt in reverse", "The hunt in reverse",
             """Next year the hunt runs the other way. No node moves. We walk along the list once, and turn each
             pointer round, so that it points at the node before. At the end, the old last node is the new head.""",
             hunt("oak well barn", {"barn": "hi"}, ((2, "head"),), back=[0, 1], null_end=False), "every pointer is turned round", ["every pointer"]),
    ]
    if v.recursive:
        steps.append(step("How deep the calls go", "How deep the calls go",
                          """A function that calls itself for each node is short and easy to read. """ + OVERFLOW +
                          """A loop needs one pointer, however long the list is. So real programs walk long lists with
                          loops.""", calls("node 1", "node 2", "node 3", "..."), "one waiting call for each node"))
    if v.generic:
        steps.append(step("One list, any type", "One list, any type",
                          """The list never looks into the values, except to compare them. So the same list can hold
                          clues with a name and a distance, or plain numbers. """ + generic(v),
                          dict(type="linked", nodes=[10, 60, 75]), "the same list, now with numbers"))
    steps += [
        step("Good days and bad days", "Fast at the front",
             """What does it all cost? Adding or taking away at the front is one step, in the best, the average and the
             worst case. That is O of one. At the end, the whole list must be walked every time, which is O of n.""",
             side(costs("at the front", "best 1", "average 1", "worst 1"), costs("at the end", "always the whole walk"), vertical=True),
             "O(1) at the front, O(n) at the end", ["at the beginning", "at the end"]),
        step("Good days and bad days", "Slow to search",
             """Searching among one thousand nodes takes one step at best, about five hundred on average, and a
             thousand at worst: O of n. For space, each element needs one more pointer. """ +
             ("The functions that call themselves also need one waiting call for each node. " if v.recursive else "") +
             """To sum up: a linked list is quick to change, and slow to look things up in. An array is the other way
             round. Thanks for watching.""",
             costs("nodes looked at, among 1,000", "best 1", "average 500.5", "worst 1,000"), "O(n) to search", ["search among", "space:", "already in"]),
    ]
    return hunt("oak bridge barn"), steps
